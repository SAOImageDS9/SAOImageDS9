#!/usr/bin/env python3
"""Cross-validate AST's FITS-WCS interpretation against wcslib.

AST's side of the comparison is the transform oracle, ``headers.oracle``:
for every FITS header fixture with a transform it records what this
library's pixel-to-world and world-to-pixel transforms produce at a fixed
set of sample points, together with a ``# axes:`` line naming the kind and
unit of each world axis.  This script re-reads each header with astropy's
wcslib wrapper, transforms the same inputs, puts wcslib's values into AST's
units and compares: world coordinates for forward sections, pixels for
inverse sections, and the validity masks of both.  Each header gets one
class, from ``AGREE`` through ``DIFF`` and ``MASK`` to the rejects.

A header may have a file beside it with the same name but the type ``.tab``,
which holds the look-up tables that its ``-TAB`` axes refer to.

Dependencies: Python 3.11, numpy, astropy.  Commands::

    wcsdiff.py [--root DIR] [--oracle FILE] [--details DIR]
    wcsdiff.py --write-expected FILE     record every header's class
    wcsdiff.py --check FILE              fail when a class has changed
    wcsdiff.py --require-agreement       fail when any header is not AGREE

The expectations file lives next to the oracle as
``oracle/wcsdiff-expected.txt``; its note column is written by a person after
triage and is never overwritten.
"""

from __future__ import annotations

import argparse
import math
import re
import sys
import warnings
from dataclasses import dataclass, field
from pathlib import Path

import astropy.units as u
import numpy as np
from astropy.io import fits
from astropy.wcs import WCS, NoConvergence

BAD = "BAD"

# Thresholds for a difference to count as a divergence.
SKY_ARCSEC = 1e-6
OTHER_REL = 1e-9
INV_PX = 1e-3

# The CSC projection is defined by polynomials that wcslib, and so AST,
# evaluates in single precision.  The result depends on whether the compiler
# uses fused multiply-adds: wcslib then differs from itself by up to 0.016
# arcseconds when it transforms pixels to the sky.
CSC_ARCSEC = 0.02

# Classes in order of precedence: the first that applies is the header's.
CLASSES = (
    "MISSING",
    "NOMETA",
    "NATIVE",
    "WCSLIB_REJECT",
    "AXES",
    "UNITS",
    "OFFSET",
    "DIFF",
    "MASK",
    "AGREE",
)

_HEADER = re.compile(r"^\[(\S+)\s+nin=(\d+)\s+nout=(\d+)\s+dir=(forward|inverse)\]")


@dataclass
class Section:
    """One direction of one fixture: inputs and recorded outputs, BAD as NaN."""

    nin: int
    nout: int
    inputs: np.ndarray
    outputs: np.ndarray


@dataclass
class Fixture:
    """A header fixture's forward and inverse sections and its axis metadata."""

    relpath: str
    forward: Section | None = None
    inverse: Section | None = None
    axes: list[tuple[str, str]] | None = None


@dataclass
class Result:
    """The outcome of comparing one header."""

    relpath: str
    cls: str = "AGREE"
    sky_arcsec: float = 0.0
    other_rel: float = 0.0
    inv_px: float = 0.0
    mask_diff: int = 0
    sky_limit: float = SKY_ARCSEC
    note: str = ""
    worst: list[str] = field(default_factory=list)
    warnings: list[str] = field(default_factory=list)


def _rows_to_section(nin: int, nout: int, rows: list[list[float]]) -> Section:
    data = np.array(rows, dtype=float).reshape(len(rows), nin + nout)
    return Section(nin, nout, data[:, :nin], data[:, nin:])


def parse_oracle(text: str) -> dict[str, Fixture]:
    """Parse an oracle file into Fixtures keyed by relpath, ``.head`` ones only.

    A ``# axes:`` line directly after a forward header is the fixture's axis
    metadata; every other line starting with ``#`` is a comment.
    """
    fixtures: dict[str, Fixture] = {}
    current: tuple[str, int, int, str] | None = None
    rows: list[list[float]] = []
    expect_axes = False

    def close() -> None:
        if current is None:
            return
        relpath, nin, nout, direction = current
        if not relpath.endswith(".head"):
            return
        fx = fixtures.setdefault(relpath, Fixture(relpath))
        section = _rows_to_section(nin, nout, rows)
        if direction == "forward":
            fx.forward = section
        else:
            fx.inverse = section

    for line in text.splitlines():
        m = _HEADER.match(line)
        if m:
            close()
            current = (m.group(1), int(m.group(2)), int(m.group(3)), m.group(4))
            rows = []
            expect_axes = current[3] == "forward"
            continue
        if line.startswith("# axes:") and expect_axes and current is not None:
            entries = line[len("# axes:"):].split()
            pairs = [tuple(e.split("|", 1)) for e in entries]
            if current[0].endswith(".head"):
                fixtures.setdefault(current[0], Fixture(current[0])).axes = [
                    (k, u) for k, u in pairs
                ]
            expect_axes = False
            continue
        expect_axes = False
        if not line.strip() or line.startswith("#") or current is None:
            continue
        tokens = line.split()
        if len(tokens) != current[1] + current[2]:
            raise ValueError(
                f"malformed row in section [{current[0]} dir={current[3]}]: "
                f"{len(tokens)} values, expected {current[1] + current[2]}"
            )
        rows.append([np.nan if tok == BAD else float(tok) for tok in tokens])
    close()
    return fixtures


def read_cards(path: Path) -> list[str]:
    """Read a header fixture as 80-character cards, as wcsconverter does.

    Lines longer than 80 characters are truncated, blank lines skipped, and
    every card padded to 80 characters.
    """
    cards = []
    for line in path.read_text(errors="replace").splitlines():
        if not line.strip():
            continue
        cards.append(line[:80].ljust(80))
    return cards


def read_tables(path: Path) -> fits.BinTableHDU:
    """Read the look-up tables of a header as a binary table extension.

    The first line of the file is the name of the extension.  Two lines follow
    for each column: its name and the dimensions of the array that it holds,
    the one that varies fastest first, and then the values in the array.
    """
    name, *lines = path.read_text().splitlines()
    columns = []
    for column, values in zip(lines[::2], lines[1::2], strict=True):
        label, *dims = column.split()
        data = np.array(values.split(), dtype=float)
        shape = [int(d) for d in reversed(dims)]
        columns.append(
            fits.Column(name=label, format=f"{data.size}D", dim=f"({','.join(dims)})", array=data.reshape(1, *shape))
        )
    table = fits.BinTableHDU.from_columns(columns)
    table.name = name
    table.ver = 1
    return table


def is_native(cards: list[str]) -> bool:
    """Is this an AST native dump wrapped in FITS cards rather than a WCS?"""
    return any(card.startswith("BEGAST") for card in cards)


def classify(r: Result, flags: set[str], other_rel: float = OTHER_REL) -> str:
    """The highest-precedence class that applies to a result.

    ``flags`` holds the non-metric classes already established while
    comparing; the metric classes follow from the thresholds, of which the
    one for axes that are not celestial is ``other_rel`` and the one for the
    sky is held by the result.
    """
    for cls in CLASSES:
        if cls in flags:
            return cls
    if r.sky_arcsec > r.sky_limit or r.other_rel > other_rel or r.inv_px > INV_PX:
        return "DIFF"
    if r.mask_diff > 0:
        return "MASK"
    return "AGREE"


def sky_limit(ctypes: list[str]) -> float:
    """The largest separation, in arcseconds, that is agreement on the sky.

    ``ctypes`` holds the CTYPE values of the header's axes.
    """
    return CSC_ARCSEC if any(ctype[4:8] == "-CSC" for ctype in ctypes) else SKY_ARCSEC


SKY_KINDS = ("lon", "lat")
OFFSET_KINDS = ("lonoff", "latoff")
WORST_LINES = 5


_LOCATION_LINE = re.compile(r"^ERROR \d+ in \w+\(\) at line \d+ of file .*:$")


def error_text(exc: BaseException) -> str:
    """The informative part of an exception's message, on one line.

    wcslib errors arrive through astropy as several lines, the first of
    which names only the function and source line that failed; the cause
    follows.  Those location lines are dropped and the rest joined with
    " / ".  An empty message gives the exception's type name.
    """
    lines = [ln.strip() for ln in str(exc).splitlines() if ln.strip()]
    kept = [ln for ln in lines if not _LOCATION_LINE.match(ln)]
    return " / ".join(kept) if kept else type(exc).__name__


def load_wcs(cards: list[str], tables: fits.BinTableHDU | None = None) -> tuple[WCS | None, str, list[str]]:
    """Build an astropy WCS from the cards and any look-up tables.

    Returns the WCS (None when wcslib rejects the header), the first line of
    the rejection message, and the texts of any warnings astropy raised while
    fixing the header.
    """
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        try:
            header = fits.Header.fromstring("".join(cards))
            hdus = None if tables is None else fits.HDUList([fits.PrimaryHDU(), tables])
            wcs = WCS(header, hdus, relax=True)
        except Exception as exc:  # noqa: BLE001 - any failure is a reject
            return None, error_text(exc), [str(w.message).splitlines()[0] for w in caught]
    return wcs, "", [str(w.message).splitlines()[0] for w in caught]


def _parse_unit(text: str) -> u.UnitBase | None:
    """An astropy unit for an AST or wcslib unit string; None for no unit.

    AST writes spaces as ``_`` in the oracle and ``-`` for an empty unit.
    Raises ValueError when the string is not a unit either library knows.
    """
    text = text.replace("_", " ").strip()
    if text in ("", "-"):
        return None
    for fmt in (None, "fits"):
        try:
            return u.Unit(text) if fmt is None else u.Unit(text, format=fmt)
        except Exception:  # noqa: BLE001 - try the next format
            continue
    raise ValueError(text)


def to_oracle_units(values: np.ndarray, cunit: str, unit: str) -> np.ndarray | None:
    """Convert wcslib values in ``cunit`` into AST's ``unit``.

    Returns None when either string cannot be parsed or the units are not
    convertible; both empty is the identity.
    """
    try:
        src = _parse_unit(cunit)
        dst = _parse_unit(unit)
    except ValueError:
        return None
    if src is None and dst is None:
        return np.asarray(values, dtype=float)
    if src is None or dst is None:
        return None
    try:
        return (np.asarray(values, dtype=float) * src).to_value(dst)
    except u.UnitConversionError:
        return None


def sky_sep_arcsec(lon1, lat1, lon2, lat2) -> np.ndarray:
    """Great-circle separation of two sets of radian positions, in arcseconds."""
    dlon = np.asarray(lon2) - np.asarray(lon1)
    s1, c1 = np.sin(lat1), np.cos(lat1)
    s2, c2 = np.sin(lat2), np.cos(lat2)
    num = np.hypot(c2 * np.sin(dlon), c1 * s2 - s1 * c2 * np.cos(dlon))
    den = s1 * s2 + c1 * c2 * np.cos(dlon)
    return np.degrees(np.arctan2(num, den)) * 3600.0


def inverse_pixels(wcs, world_deg: np.ndarray) -> tuple[np.ndarray, str]:
    """wcslib's world-to-pixel for the given rows, or NaN rows and a note."""
    try:
        return np.asarray(wcs.all_world2pix(world_deg, 1), dtype=float), ""
    except NoConvergence:
        return np.full(world_deg.shape, np.nan), "wcslib inverse did not converge"
    except Exception as exc:  # noqa: BLE001 - report, do not stop the run
        return np.full(world_deg.shape, np.nan), error_text(exc)


def _sky_indices(fixture: Fixture) -> tuple[int | None, int | None]:
    lon = lat = None
    for i, (kind, _unit) in enumerate(fixture.axes or []):
        if kind in ("lon", "lonoff"):
            lon = i
        elif kind in ("lat", "latoff"):
            lat = i
    return lon, lat


def celestial_axes(ctypes: list[str], lng: int, lat: int) -> tuple[int, int]:
    """The indices of the longitude and latitude axes, or -1 for none.

    ``lng`` and ``lat`` are the ones that wcslib gives.  It does not count an
    axis that is described by a look-up table, so look for that in the CTYPE
    values.
    """
    for i, ctype in enumerate(ctypes):
        if ctype.endswith("-TAB"):
            name = ctype[:4].rstrip("-")
            if name == "RA" or name.endswith("LON"):
                lng = i
            elif name == "DEC" or name.endswith("LAT"):
                lat = i
    return lng, lat


def axes_flag(fixture: Fixture, naxis: int, lng: int, lat: int) -> str | None:
    """``"AXES"`` when wcslib's world axes do not line up with the oracle's."""
    axes = fixture.axes or []
    if naxis != len(axes):
        return "AXES"
    olon, olat = _sky_indices(fixture)
    if (lng if lng >= 0 else None) != olon or (lat if lat >= 0 else None) != olat:
        return "AXES"
    return None


def convert_other_axes(r: Result, fixture: Fixture, cunits: list[str], wcs_out: np.ndarray) -> str | None:
    """Rewrite the non-sky columns of ``wcs_out`` in AST's units, in place.

    Returns ``"UNITS"`` after noting every axis whose units could not be
    reconciled, else None.
    """
    flag = None
    for i, (kind, unit) in enumerate(fixture.axes or []):
        if kind in SKY_KINDS or kind in OFFSET_KINDS:
            continue
        converted = to_oracle_units(wcs_out[:, i], cunits[i], unit)
        if converted is None:
            shown = unit.replace("_", " ")
            r.note = (r.note + "; " if r.note else "") + (
                f"axis {i + 1}: wcslib unit '{cunits[i]}' cannot be converted to AST unit '{shown}'"
            )
            flag = "UNITS"
            continue
        wcs_out[:, i] = converted
        if kind == "dsb" and "DSB" not in r.note:
            r.note = (r.note + "; " if r.note else "") + "AST DSB axis compared as its observed sideband"
    return flag


def _fmt(values) -> str:
    return "(" + ", ".join("BAD" if math.isnan(v) else f"{v:.10g}" for v in values) + ")"


def compare_forward(r: Result, fixture: Fixture, ast_out: np.ndarray, wcs_out: np.ndarray) -> None:
    """Fill the forward metrics from unit-aligned outputs (sky in radians)."""
    ast_valid = ~np.isnan(ast_out).any(axis=1)
    wcs_valid = ~np.isnan(wcs_out).any(axis=1)
    mismatch = ast_valid != wcs_valid
    r.mask_diff += int(mismatch.sum())
    both = ast_valid & wcs_valid
    npoint = ast_out.shape[0]
    score = np.zeros(npoint)
    sep = np.zeros(npoint)
    rel = np.zeros(npoint)
    lon, lat = _sky_indices(fixture)
    if both.any():
        if lon is not None and lat is not None:
            sep[both] = sky_sep_arcsec(ast_out[both, lon], ast_out[both, lat], wcs_out[both, lon], wcs_out[both, lat])
            r.sky_arcsec = max(r.sky_arcsec, float(np.max(sep[both])))
        for i, (kind, _unit) in enumerate(fixture.axes or []):
            if kind in SKY_KINDS or kind in OFFSET_KINDS:
                continue
            a = ast_out[both, i]
            w = wcs_out[both, i]
            # Relative to the axis's magnitude over the section, so a value
            # that is exactly zero on one side (a reference pixel with
            # CRVAL = 0) is judged against the axis, not against zero.
            scale = max(float(np.max(np.abs(w))), float(np.max(np.abs(a))), 1e-300)
            axis_rel = np.abs(a - w) / scale
            rel[both] = np.maximum(rel[both], axis_rel)
            r.other_rel = max(r.other_rel, float(np.max(axis_rel)))
        score = sep / SKY_ARCSEC + rel / OTHER_REL
    inputs = fixture.forward.inputs if fixture.forward is not None else np.zeros((npoint, 0))
    listed: set[tuple[float, ...]] = set()
    for p in np.argsort(-score, kind="stable"):
        pixel = tuple(float(v) for v in inputs[p])
        if score[p] <= 0 or pixel in listed or len(listed) >= WORST_LINES:
            continue
        listed.add(pixel)
        r.worst.append(
            f"pixel {_fmt(inputs[p])}: ast={_fmt(ast_out[p])} wcslib={_fmt(wcs_out[p])}"
            f" sep={sep[p]:.3g} arcsec rel={rel[p]:.3g}"
        )
    shown = 0
    for p in np.flatnonzero(mismatch):
        pixel = tuple(float(v) for v in inputs[p])
        if pixel in listed or shown >= WORST_LINES:
            continue
        listed.add(pixel)
        shown += 1
        side = "AST BAD, wcslib valid" if wcs_valid[p] else "AST valid, wcslib NaN"
        r.worst.append(f"pixel {_fmt(inputs[p])}: {side}")


def _inverse_inputs_for_wcslib(fixture: Fixture, cunits: list[str]) -> np.ndarray:
    """The inverse section's inputs (AST units, sky in radians) in wcslib's units."""
    world = np.array(fixture.inverse.inputs, dtype=float)
    for i, (kind, unit) in enumerate(fixture.axes or []):
        if kind in SKY_KINDS:
            world[:, i] = np.degrees(world[:, i])
        else:
            # convert_other_axes has already converted this axis the other
            # way, so the units are known to be compatible here; None is
            # unreachable and the AST values are kept only for safety.
            converted = to_oracle_units(world[:, i], unit, cunits[i])
            if converted is not None:
                world[:, i] = converted
    return world


def compare_inverse(r: Result, fixture: Fixture, wcs, cunits: list[str]) -> None:
    """Fill ``inv_px`` and the inverse masks from wcslib's world-to-pixel."""
    world = _inverse_inputs_for_wcslib(fixture, cunits)
    ast_pix = fixture.inverse.outputs
    valid_in = ~np.isnan(world).any(axis=1)
    if not valid_in.any():
        return
    pix, note = inverse_pixels(wcs, world[valid_in])
    if note:
        r.note = (r.note + "; " if r.note else "") + note
        r.inv_px = math.inf
        return
    ast_sel = ast_pix[valid_in]
    ast_valid = ~np.isnan(ast_sel).any(axis=1)
    wcs_valid = ~np.isnan(pix).any(axis=1)
    r.mask_diff += int((ast_valid != wcs_valid).sum())
    both = ast_valid & wcs_valid
    if both.any():
        diff = np.abs(pix[both] - ast_sel[both])
        r.inv_px = max(r.inv_px, float(np.max(diff)))
        worst = np.argsort(-diff.max(axis=1))[:WORST_LINES]
        rows = np.flatnonzero(valid_in)[np.flatnonzero(both)[worst]]
        for k, row in zip(worst, rows, strict=True):
            if diff[k].max() > INV_PX:
                r.worst.append(
                    f"world {_fmt(fixture.inverse.inputs[row])}: ast pixel={_fmt(ast_pix[row])}"
                    f" wcslib pixel={_fmt(pix[both][k])} diff={diff[k].max():.3g} px"
                )


def compare_fixture(fixture: Fixture, root: Path, other_rel: float = OTHER_REL) -> Result:
    """Compare one header fixture with wcslib and classify it.

    ``other_rel`` is the threshold for axes that are not celestial.
    """
    r = Result(fixture.relpath)
    path = root / fixture.relpath
    if not path.is_file():
        r.note = f"{fixture.relpath} not found under {root}"
        r.cls = classify(r, {"MISSING"})
        return r
    cards = read_cards(path)
    if fixture.axes is None or fixture.forward is None:
        r.note = "oracle has no '# axes:' line for the forward section"
        r.cls = classify(r, {"NOMETA"})
        return r
    if fixture.forward.inputs.shape[0] == 0:
        r.note = "oracle forward section has no rows"
        r.cls = classify(r, {"NOMETA"})
        return r
    if is_native(cards):
        r.note = "AST native dump in FITS cards, not a FITS-WCS header"
        r.cls = classify(r, {"NATIVE"})
        return r
    tables = path.with_suffix(".tab")
    wcs, error, r.warnings = load_wcs(cards, read_tables(tables) if tables.is_file() else None)
    if wcs is None:
        r.note = error
        r.cls = classify(r, {"WCSLIB_REJECT"})
        return r
    lng, lat = celestial_axes(list(wcs.wcs.ctype), wcs.wcs.lng, wcs.wcs.lat)
    flag = axes_flag(fixture, wcs.naxis, lng, lat)
    if flag or fixture.forward.inputs.shape[1] != wcs.naxis:
        kinds = " ".join(kind for kind, _unit in fixture.axes)
        r.note = f"wcslib has {wcs.naxis} world axes, celestial at ({lng}, {lat}); oracle axes: {kinds}"
        r.cls = classify(r, {"AXES"})
        return r
    if any(kind in OFFSET_KINDS for kind, _unit in fixture.axes):
        r.note = "AST reports offsets from the SkyRef position; wcslib reports absolute coordinates"
        r.cls = classify(r, {"OFFSET"})
        return r
    try:
        wcs_out = np.asarray(wcs.all_pix2world(fixture.forward.inputs, 1), dtype=float)
    except Exception as exc:  # noqa: BLE001 - wcslib may refuse at transform time
        r.note = error_text(exc)
        r.cls = classify(r, {"WCSLIB_REJECT"})
        return r
    for i, (kind, _unit) in enumerate(fixture.axes):
        if kind in SKY_KINDS:
            wcs_out[:, i] = np.radians(wcs_out[:, i])
    with warnings.catch_warnings():
        # astropy warns about a unit that wcslib accepts but its own FITS
        # parser does not, such as "1/m".
        warnings.simplefilter("ignore")
        cunits = [str(cu) for cu in wcs.wcs.cunit]
    flags: set[str] = set()
    if convert_other_axes(r, fixture, cunits, wcs_out) == "UNITS":
        flags.add("UNITS")
    else:
        compare_forward(r, fixture, fixture.forward.outputs, wcs_out)
        if fixture.inverse is not None:
            compare_inverse(r, fixture, wcs, cunits)
    r.sky_limit = sky_limit(list(wcs.wcs.ctype))
    r.cls = classify(r, flags, other_rel)
    return r


def _metric(v: float) -> str:
    return "inf" if math.isinf(v) else f"{v:.3g}"


def format_row(r: Result) -> str:
    """One table row: relpath | class | sky_arcsec | other_rel | inv_px | mask_diff."""
    return (
        f"{r.relpath} | {r.cls} | {_metric(r.sky_arcsec)} | {_metric(r.other_rel)}"
        f" | {_metric(r.inv_px)} | {r.mask_diff}"
    )


def load_expected_rows(path: Path) -> dict[str, list[str]]:
    """The expectations file as relpath -> stripped fields, note last."""
    rows: dict[str, list[str]] = {}
    if not path.is_file():
        return rows
    for line in path.read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        fields = [f.strip() for f in line.split("|")]
        if len(fields) < 2:
            continue
        note = " | ".join(fields[6:]) if len(fields) > 6 else ""
        rows[fields[0]] = fields[:6] + [note]
    return rows


def load_expected(path: Path) -> dict[str, tuple[str, str]]:
    """The expectations file as relpath -> (class, note)."""
    return {k: (v[1], v[-1]) for k, v in load_expected_rows(path).items()}


EXPECTED_HEADER = """# Classification of every FITS header fixture in headers.oracle by wcsdiff.py,
# the comparison of AST's recorded transforms with wcslib's through astropy.
# Fields: relpath | class | sky_arcsec | other_rel | inv_px | mask_diff | note
# Classes, in precedence order: {classes}.
# The note is written by a person after triage and names the cause of any
# divergence; "wcsdiff.py --write-expected" keeps a non-empty note as it is.
"""


def write_expected(results: list[Result], path: Path) -> None:
    """Write every result's class and metrics, keeping any existing notes."""
    notes = {k: v[1] for k, v in load_expected(path).items()}
    lines = [EXPECTED_HEADER.format(classes=", ".join(CLASSES))]
    for r in sorted(results, key=lambda x: x.relpath):
        lines.append(f"{format_row(r)} | {notes.get(r.relpath, '')}".rstrip() + "\n")
    path.write_text("".join(lines))


def check_expected(results: list[Result], expected: dict[str, tuple[str, str]]) -> list[str]:
    """Problems: a changed class, a result without a row, a row without a result."""
    problems = []
    seen = set()
    for r in results:
        seen.add(r.relpath)
        if r.relpath not in expected:
            problems.append(f"{r.relpath}: no row in the expectations file (class {r.cls})")
        elif expected[r.relpath][0] != r.cls:
            problems.append(f"{r.relpath}: class changed from {expected[r.relpath][0]} to {r.cls}")
    for relpath in sorted(set(expected) - seen):
        problems.append(f"{relpath}: row in the expectations file but no section in the oracle")
    return problems


def metric_moved(old: str, new: str, threshold: float) -> bool:
    """Has a metric moved enough to mention in check mode?

    Noise in the last digits, and anything near zero, is not worth a line:
    a move counts when the two values sit on different sides of half the
    threshold, or when both are non-zero and differ by a factor of ten.
    """
    a, b = float(old), float(new)
    if a == b:
        return False
    half = threshold / 2.0
    if (a >= half) != (b >= half):
        return True
    lo, hi = min(a, b), max(a, b)
    if lo == 0.0:
        return False
    return hi / lo >= 10.0


def write_details(results: list[Result], directory: Path) -> None:
    """One text file per header that is not in AGREE."""
    directory.mkdir(parents=True, exist_ok=True)
    for r in results:
        if r.cls == "AGREE":
            continue
        lines = [format_row(r), f"note: {r.note}" if r.note else "note:"]
        lines += [f"warning: {w}" for w in r.warnings]
        lines += r.worst
        (directory / (r.relpath.replace("/", "_") + ".txt")).write_text("\n".join(lines) + "\n")


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    default_root = Path(__file__).resolve().parent / "fixtures"
    parser.add_argument("--root", type=Path, default=default_root, help="fixture root")
    parser.add_argument("--oracle", type=Path, help="headers.oracle (default: <root>/oracle/headers.oracle)")
    parser.add_argument("--details", type=Path, help="write a file per non-AGREE header here")
    parser.add_argument("--write-expected", type=Path, help="write the expectations file")
    parser.add_argument("--check", type=Path, help="fail when a class differs from this expectations file")
    parser.add_argument("--require-agreement", action="store_true", help="fail when any header is not in AGREE")
    parser.add_argument(
        "--other-rel",
        type=float,
        default=OTHER_REL,
        help="largest relative difference that is agreement on an axis that is not celestial (default: %(default)g)",
    )
    args = parser.parse_args(argv)
    oracle = args.oracle or args.root / "oracle" / "headers.oracle"

    fixtures = parse_oracle(oracle.read_text())
    results = [compare_fixture(fixtures[k], args.root, args.other_rel) for k in sorted(fixtures)]
    for r in results:
        print(format_row(r))
    counts = {cls: sum(1 for r in results if r.cls == cls) for cls in CLASSES}
    print("summary: " + ", ".join(f"{cls} {n}" for cls, n in counts.items() if n))

    if args.details:
        write_details(results, args.details)
    if args.write_expected:
        write_expected(results, args.write_expected)
    status = 0
    if any(r.cls in ("MISSING", "NOMETA") for r in results):
        status = 1
    if args.require_agreement and (not results or any(r.cls != "AGREE" for r in results)):
        status = 1
    if args.check:
        rows = load_expected_rows(args.check)
        problems = check_expected(results, {k: (v[1], v[-1]) for k, v in rows.items()})
        # A metric that moved while the class stayed is information, not a
        # failure: wcslib versions differ in their last digits.
        for r in results:
            row = rows.get(r.relpath)
            if row and row[1] == r.cls:
                thresholds = (r.sky_limit, args.other_rel, INV_PX)
                stored = row[2:6]
                current = format_row(r).split(" | ")[2:6]
                moved = any(metric_moved(o, n, t) for o, n, t in zip(stored[:3], current[:3], thresholds, strict=True))
                if moved or stored[3] != current[3]:
                    print(f"info: {r.relpath}: metrics were {' | '.join(stored)}, now {' | '.join(current)}")
        for problem in problems:
            print("problem: " + problem)
        if problems:
            status = 1
    return status


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
