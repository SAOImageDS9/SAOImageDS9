#!/usr/bin/env python3
# Copyright (C) 2026 Association of Universities for Research in Astronomy,
# Inc. (AURA)
#
# This file is distributed under the same licence as the AST library.
"""Compare the speed and accuracy of two versions of AST.

Each version is taken from the git repository, built with the same compiler
and options, and linked with the benchmark programs in this directory.

- ``time`` runs the two versions alternately, so that anything else that the
  computer is doing affects both, and records the median time of each.
- ``values`` writes the coordinates that each version gives, and a digest of
  them that can be compared with that from another computer.
- ``accuracy`` compares the coordinates with values calculated to 60 digits,
  which needs the ``mpmath`` package.
- ``report`` prints the results as Markdown.

See ``perf/README.md`` for examples.
"""

import argparse
import hashlib
import json
import math
import multiprocessing
import os
import platform
import statistics
import struct
import subprocess
import sys
from collections import OrderedDict, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
PROGRAMS = ("bench_transform", "bench_frameset", "bench_survey")
VERSIONS = ("old", "new")

# The libraries that hold the functions which libast needs but does not define.
SATELLITES = ("ast_err", "ast_grf_2.0", "ast_grf_3.2", "ast_grf_5.6", "ast_grf3d")

# FrameSets that are not described by a header, with the size of the image.
DUMP_SIZES = {"lsst": "4072,4000", "lsst2": "4072,4000"}

# The "scale" benchmark: images from LSSTCam and the Roman WFI, and
# the sides of the grids, from one point to about one for each pixel.
SCALE_FILES = ("wcsconv/inputs/lsst2.ast@4072,4000", "programs/testyamlchan/roman_wfi01_l2.ast@4088,4088")
SCALE_SIDES = [2**i for i in range(13)]


def run(cmd, **kwargs):
    """Run a command, and stop with its output if it fails."""
    proc = subprocess.run(
        [str(c) for c in cmd], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, universal_newlines=True, **kwargs
    )
    if proc.returncode:
        sys.exit("{}\nfailed:\n{}".format(" ".join(map(str, cmd)), proc.stdout[-3000:]))
    return proc.stdout


# Building -------------------------------------------------------------------


def build(args):
    """Build both versions, and the benchmark programs for each."""
    repo = run(["git", "-C", HERE, "rev-parse", "--show-toplevel"]).strip()
    info = {"flags": args.cmake_arg}
    for version, ref in (("old", args.old), ("new", args.new)):
        src = args.work / (version + "-src")
        bld = args.work / version
        src.mkdir(parents=True, exist_ok=True)
        archive = subprocess.Popen(["git", "-C", repo, "archive", ref], stdout=subprocess.PIPE)
        subprocess.check_call(["tar", "-xf", "-", "-C", str(src)], stdin=archive.stdout)
        if archive.wait():
            sys.exit("cannot read " + ref)
        info[version] = run(["git", "-C", repo, "describe", "--tags", "--always", ref]).strip()
        run(
            ["cmake", "-S", src, "-B", bld, "-DCMAKE_BUILD_TYPE=Release", "-DAST_C_STANDARD=11"]
            + args.cmake_arg
        )
        targets = ["ast"] + [n + "-static" for n in SATELLITES]
        run(["cmake", "--build", bld, "-j", args.jobs, "--target"] + targets)
        info["compiler"] = compiler(bld)
    info["host"] = host()
    (args.work / "info.json").write_text(json.dumps(info, indent=1))
    link(args)


def cache(bld, name):
    """Return an entry of a CMake cache."""
    for line in (bld / "CMakeCache.txt").read_text().splitlines():
        if line.startswith(name + ":"):
            return line.split("=", 1)[1]
    return ""


def compiler(bld):
    return run([cache(bld, "CMAKE_C_COMPILER"), "--version"]).splitlines()[0]


def link(args):
    """Compile the benchmark programs of this directory for each version."""
    for version in VERSIONS:
        bld = args.work / version
        libs = [bld / ("lib" + n + ".a") for n in SATELLITES]
        if platform.system() == "Darwin":
            whole = ["-Wl,-all_load"] + libs
        else:
            whole = ["-Wl,--whole-archive"] + libs + ["-Wl,--no-whole-archive"]
        for prog in PROGRAMS:
            run(
                [cache(bld, "CMAKE_C_COMPILER"), "-O2", "-std=gnu11", "-I", bld, HERE / (prog + ".c")]
                + ["-o", bld / prog, "-L", bld]
                + whole
                + ["-last", "-Wl,-rpath," + str(bld), "-lm"]
            )


def host():
    """Describe the processor."""
    if platform.system() == "Darwin":
        name = run(["sysctl", "-n", "machdep.cpu.brand_string"]).strip()
    else:
        name = platform.machine()
        for line in Path("/proc/cpuinfo").read_text().splitlines():
            if line.lower().startswith("model name"):
                name = line.split(":", 1)[1].strip()
                break
    return "{}, {} {}".format(name, platform.system(), platform.release())


# Timing ---------------------------------------------------------------------


def frameset_files(args):
    """Return the arguments that select the files for bench_frameset."""
    if args.files:
        return args.files
    inputs = args.work / "new-src" / "ast_tester" / "fixtures" / "wcsconv" / "inputs"
    files = []
    for path in sorted(inputs.iterdir()):
        if path.suffix in (".head", ".ast"):
            size = DUMP_SIZES.get(path.stem) if path.suffix == ".ast" else None
            files.append(str(path) + ("@" + size if size else ""))
    return files


def commands(args):
    """Return the benchmark commands, by the name of the output file."""
    cmds = OrderedDict()
    cmds["transform"] = ["bench_transform", "-r", "1", "-N", str(args.maxpoints)]
    cmds["survey"] = ["bench_survey", "-r", "1"]
    cmds["frameset"] = ["bench_frameset", "-r", "1"] + frameset_files(args)
    fixtures = HERE.parent / "ast_tester" / "fixtures"
    cmds["scale"] = ["bench_frameset", "-r", "1", "-n", ",".join(map(str, SCALE_SIDES))]
    cmds["scale"] += args.files or [str(fixtures / name) for name in SCALE_FILES]
    return OrderedDict((k, v) for k, v in cmds.items() if k in args.only.split(","))


def time_versions(args):
    """Run the benchmarks, alternating between the versions."""
    out = args.work / "csv"
    out.mkdir(exist_ok=True)
    # The builds may have been made on another computer, or copied from one.
    info = json.loads((args.work / "info.json").read_text())
    before, info["host"] = info["host"], host()
    if any(out.glob("*.csv")) and before.split(",")[0] != info["host"].split(",")[0]:
        sys.exit("{} has times for {}, and this is {}: delete it, or use another --work directory".format(
            out, before.split(",")[0], info["host"].split(",")[0]))
    (args.work / "info.json").write_text(json.dumps(info, indent=1))
    first = 1 + max([int(p.stem.split("-")[-1]) for p in out.glob("*.csv")] or [0])
    for rnd in range(first, first + args.rounds):
        for name, cmd in commands(args).items():
            for version in VERSIONS if rnd % 2 else VERSIONS[::-1]:
                path = out / "{}-{}-{}.csv".format(name, version, rnd)
                full = [str(args.work / version / cmd[0]), "-o", str(path)] + cmd[1:]
                proc = subprocess.run(full, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
                if proc.returncode:
                    sys.exit(proc.stderr.decode()[-2000:])
        print("round {} done".format(rnd), flush=True)


def load_times(work, name):
    """Return {(transform, points): {version: [median of each run]}}."""
    times = defaultdict(lambda: {"old": [], "new": []})
    for version in VERSIONS:
        for path in sorted((work / "csv").glob("{}-{}-*.csv".format(name, version))):
            reps = defaultdict(list)
            for line in path.read_text().splitlines()[1:]:
                label, npoint, _, seconds = line.split(",")
                reps[label, int(npoint)].append(float(seconds))
            for key, values in reps.items():
                times[key][version].append(statistics.median(values))
    return times


def summarise(entry, npoint):
    """Return the old and new time per point in ns, their ratio, and the
    range of the ratio over the rounds."""
    old, new = entry["old"], entry["new"]
    if not old or not new:
        return None
    ratios = [a / b for a, b in zip(old, new)]
    a, b = statistics.median(old), statistics.median(new)
    return 1e9 * a / npoint, 1e9 * b / npoint, statistics.median(ratios), min(ratios), max(ratios)


# Values ---------------------------------------------------------------------


def write_values(args):
    """Write the coordinates from each version."""
    saved = args.work / "saved"
    saved.mkdir(exist_ok=True)
    listing = subprocess.run(
        [str(args.work / "old" / "bench_frameset"), "--save", str(saved)] + frameset_files(args),
        stdout=subprocess.PIPE,
        stderr=subprocess.DEVNULL,
        universal_newlines=True,
    ).stdout.split()
    procs = []
    for version in VERSIONS:
        bld = args.work / version
        procs.append([str(bld / "bench_transform"), "--values", str(args.work / ("transform-%s.val" % version))])
        procs.append(
            [str(bld / "bench_frameset"), "-n", "64", "--values", str(args.work / ("frameset-%s.val" % version))]
            + listing
        )
    running = [subprocess.Popen(p, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL) for p in procs]
    for proc in running:
        proc.wait()
    digests = {}
    for version in VERSIONS:
        for t in read_values(args.work / ("transform-%s.val" % version)):
            digests.setdefault(t["name"], {})[version] = digest(t)
    (args.work / "digests.json").write_text(json.dumps(digests, indent=1, sort_keys=True))


def read_values(path):
    """Yield each transform in a file of values."""
    params = {}
    with open(str(path)) as fp:
        for line in fp:
            words = line.split()
            if words[0] == "param":
                if words[1] in ("poly", "cheby", "knots", "matrix"):
                    params = {}
                params = dict(params)
                params[words[1]] = [float.fromhex(w) for w in words[3:]]
            else:
                name, nin, nout, npoint = words[1], int(words[2]), int(words[3]), int(words[4])
                rows = [[float.fromhex(w) for w in fp.readline().split()] for _ in range(npoint)]
                yield {
                    "name": name,
                    "params": params,
                    "in": [r[:nin] for r in rows],
                    "out": [r[nin:] for r in rows],
                }


def digest(t):
    """Return a digest of the bits of the inputs and outputs."""
    h = hashlib.sha256()
    for a, b in zip(t["in"], t["out"]):
        h.update(struct.pack("<%dd" % (len(a) + len(b)), *(a + b)))
    return h.hexdigest()[:16]


# Accuracy -------------------------------------------------------------------


def exact_function(t, mp):
    """Return a function that gives the exact forward transformation."""
    name, params = t["name"], t["params"]
    if name.startswith("poly"):
        c = params["poly"]
        terms = [(mp.mpf(c[i]), int(c[i + 1]) - 1, int(c[i + 2]), int(c[i + 3])) for i in range(0, len(c), 4)]

        def func(p):
            out = [mp.mpf(0), mp.mpf(0)]
            for coeff, iout, i, j in terms:
                out[iout] += coeff * p[0] ** i * p[1] ** j
            return out

    elif name.startswith("cheby"):
        c = params["cheby"]
        terms = [(mp.mpf(c[i]), int(c[i + 1]) - 1, int(c[i + 2]), int(c[i + 3])) for i in range(0, len(c), 4)]
        lo, hi = [mp.mpf(v) for v in params["lbnd"]], [mp.mpf(v) for v in params["ubnd"]]

        def func(p):
            rows = []
            for k in range(2):
                x = (2 * p[k] - hi[k] - lo[k]) / (hi[k] - lo[k])
                row = [mp.mpf(1), x]
                while len(row) < 4:
                    row.append(2 * x * row[-1] - row[-2])
                rows.append(row)
            out = [mp.mpf(0), mp.mpf(0)]
            for coeff, iout, i, j in terms:
                out[iout] += coeff * rows[0][i] * rows[1][j]
            return out

    elif name.startswith("spline"):
        knots = [mp.mpf(v) for v in params["knots"]]
        coeffs = [[mp.mpf(v) for v in params[k]] for k in ("cu", "cv")]
        order = 4
        n = len(knots) - order

        def basis(x):
            i = order - 1
            while i < n - 1 and x >= knots[i + 1]:
                i += 1
            b = [mp.mpf(1)]
            for k in range(1, order):
                new = [mp.mpf(0)] * (k + 1)
                for m in range(k):
                    left, right = knots[i - k + 1 + m], knots[i + 1 + m]
                    w = b[m] / (right - left)
                    new[m] += (right - x) * w
                    new[m + 1] += (x - left) * w
                b = new
            return i - order + 1, b

        def func(p):
            ix, bx = basis(p[0])
            iy, by = basis(p[1])
            return [
                mp.fsum(c[(ix + a) * n + iy + b] * bx[a] * by[b] for a in range(order) for b in range(order))
                for c in coeffs
            ]

    elif name.startswith("mat"):
        m = [mp.mpf(v) for v in params["matrix"]]
        n = {2: 2, 4: 2, 9: 3}[len(m)]
        if len(m) == 2:
            m = [m[0], mp.mpf(0), mp.mpf(0), m[1]]

        def func(p):
            return [mp.fsum(m[i * n + j] * p[j] for j in range(n)) for i in range(n)]

    else:
        func = None
    return func


def exact(t, mp):
    """Yield the exact outputs for each position."""
    name = t["name"]
    if name == "sphmap_fwd":
        for x, y, z in t["in"]:
            x, y, z = mp.mpf(x), mp.mpf(y), mp.mpf(z)
            yield [mp.atan2(y, x), mp.atan2(z, mp.sqrt(x * x + y * y))]
    elif name == "sphmap_inv":
        for lon, lat in t["in"]:
            clon, slon = mp.cos_sin(mp.mpf(lon))
            clat, slat = mp.cos_sin(mp.mpf(lat))
            yield [clon * clat, slon * clat, slat]
    elif name.endswith("_fwd"):
        func = exact_function(t, mp)
        for p in t["in"]:
            yield func([mp.mpf(v) for v in p])
    else:
        # Newton's method in extended precision, starting at the value given
        # by the library.
        func = exact_function(t, mp)
        h = mp.mpf(10) ** -25
        for target, start in zip(t["in"], t["out"]):
            q = [mp.mpf(v) for v in start]
            for _ in range(5):
                f = func(q)
                fx, fy = func([q[0] + h, q[1]]), func([q[0], q[1] + h])
                a, c = [(fx[i] - f[i]) / h for i in range(2)]
                b, d = [(fy[i] - f[i]) / h for i in range(2)]
                r = [target[i] - f[i] for i in range(2)]
                det = a * d - b * c
                step = [(d * r[0] - b * r[1]) / det, (a * r[1] - c * r[0]) / det]
                q = [q[0] + step[0], q[1] + step[1]]
                if max(abs(s) for s in step) < mp.mpf(10) ** -22:
                    break
            yield q


def ulp(x):
    """Return the spacing of the numbers near x."""
    if x == 0.0:
        return 5e-324
    return math.ldexp(1.0, math.frexp(x)[1] - 53)


def errors(job):
    """Find the errors of one transform in one version."""
    version, t = job
    import mpmath

    mp = mpmath.mp.clone()
    mp.dps = 60
    absolute, units = [], []
    for got, want in zip(t["out"], exact(t, mp)):
        for g, w in zip(got, want):
            err = abs(float(mp.mpf(g) - w))
            absolute.append(err)
            units.append(err / ulp(float(w)))
    return (
        t["name"],
        version,
        {
            "max": max(absolute),
            "rms": math.sqrt(sum(e * e for e in absolute) / len(absolute)),
            "max_ulp": max(units),
            "mean_ulp": sum(units) / len(units),
            "values": len(absolute),
        },
    )


def accuracy(args):
    """Compare the transformations with exact values, and FrameSets with each
    other."""
    jobs = []
    same = {}
    both = {v: {t["name"]: t for t in read_values(args.work / ("transform-%s.val" % v))} for v in VERSIONS}
    for name, new in both["new"].items():
        old = both["old"].get(name)
        if old and old["in"] == new["in"]:
            pairs = [(a, b) for p, q in zip(old["out"], new["out"]) for a, b in zip(p, q)]
            same[name] = sum(1 for a, b in pairs if a == b) / len(pairs)
        if name != "pipe_fwd":
            jobs += [(v, both[v][name]) for v in VERSIONS if name in both[v]]
    with multiprocessing.Pool(args.jobs) as pool:
        results = pool.map(errors, jobs, chunksize=1)
    table = OrderedDict((name, {"same": same.get(name)}) for name in both["new"] if name != "pipe_fwd")
    for name, version, result in results:
        table[name][version] = result
    (args.work / "accuracy.json").write_text(json.dumps(table, indent=1))
    (args.work / "framesets.json").write_text(json.dumps(compare_framesets(args.work), indent=1))


def compare_framesets(work):
    """Find the largest difference between the versions for each FrameSet, as
    a fraction of the distance between neighbouring positions of the grid for
    world coordinates, and in pixels for pixel coordinates."""
    both = {v: {t["name"]: t for t in read_values(work / ("frameset-%s.val" % v))} for v in VERSIONS}
    table = OrderedDict()
    for name, new in both["new"].items():
        old = both["old"].get(name)
        if not old or old["in"] != new["in"]:
            table[name] = None
            continue
        worst, nbad = 0.0, 0
        for axis in range(len(new["out"][0])):
            a = [r[axis] for r in old["out"]]
            b = [r[axis] for r in new["out"]]
            good = [(p, q) for p, q in zip(a, b) if abs(p) < 1e300 and abs(q) < 1e300]
            nbad += sum(1 for p, q in zip(a, b) if (abs(p) < 1e300) != (abs(q) < 1e300))
            if not good:
                continue
            diff = [abs(p - q) for p, q in good]
            diff = [min(d, abs(d - 2 * math.pi)) if d > 3 else d for d in diff]
            if name.endswith("_fwd"):
                # The change from one position to the next is the unit, unless
                # the axis does not vary over the image.
                values = [q for _, q in good]
                largest = max(abs(v) for v in values)
                unit = (max(values) - min(values)) / 64
                if unit < 1e-9 * largest:
                    unit = largest
                diff = [d / unit if d else 0.0 for d in diff]
            worst = max(worst, max(diff))
        table[name] = {"max": worst, "bad": nbad}
    return table


# Reporting ------------------------------------------------------------------


def report(args):
    """Print the results as Markdown."""
    info = json.loads((args.work / "info.json").read_text())
    print("{}, {}, {} and {}\n".format(info["host"], info["compiler"], info["old"], info["new"]))
    for name in args.only.split(","):
        times = load_times(args.work, name)
        if not times:
            continue
        print("| {} | Points | Old (ns) | New (ns) | Ratio | Range |".format(name))
        print("| --- | ---: | ---: | ---: | ---: | --- |")
        for (label, npoint), entry in times.items():
            s = summarise(entry, npoint)
            if s:
                print("| {} | {} | {:.3g} | {:.3g} | {:.2f} | {:.2f}-{:.2f} |".format(label, npoint, *s))
            else:
                only = "new" if entry["new"] else "old"
                print("| {} | {} | only in the {} version | {:.3g} | | |".format(
                    label, npoint, only, 1e9 * statistics.median(entry[only]) / npoint))
        print()
    path = args.work / "accuracy.json"
    if path.exists():
        print("| Transform | Same bits | Max error, old | new | RMS, old | new | Max ULP, old | new |")
        print("| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |")
        for name, row in json.loads(path.read_text(), object_pairs_hook=OrderedDict).items():
            cells = [name, "-" if row["same"] is None else "{:.1%}".format(row["same"])]
            for key in ("max", "rms", "max_ulp"):
                for version in VERSIONS:
                    cells.append("{:.2g}".format(row[version][key]) if version in row else "-")
            print("| " + " | ".join(cells) + " |")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("steps", nargs="*", default=["build", "time", "values", "report"],
                        help="any of build, link, time, values, accuracy and report (default: all but link and accuracy)")
    parser.add_argument("--old", default="v9.6.0", help="git revision of the old version")
    parser.add_argument("--new", default="HEAD", help="git revision of the new version")
    parser.add_argument("--work", type=Path, default=Path("compare-versions"), help="directory for all of the output")
    parser.add_argument("--rounds", type=int, default=5, help="number of times to run each benchmark")
    parser.add_argument("--maxpoints", type=int, default=65536, help="largest number of points for bench_transform")
    parser.add_argument("--only", default="transform,survey,frameset",
                        help="benchmarks to time and report, from transform, survey, frameset and scale (default: all but scale)")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2), help="processes for building")
    parser.add_argument("--cmake-arg", action="append", default=[], help="argument for cmake, such as -DCMAKE_C_COMPILER=gcc")
    parser.add_argument("--files", nargs="+", help="headers or dumps for bench_frameset, in place of the test fixtures")
    args = parser.parse_args()
    args.work = args.work.resolve()
    steps = {"build": build, "link": link, "time": time_versions, "values": write_values,
             "accuracy": accuracy, "report": report}
    for step in args.steps:
        if step not in steps:
            parser.error("unknown step " + step)
        steps[step](args)


if __name__ == "__main__":
    main()
