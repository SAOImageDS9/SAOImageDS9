# Performance benchmarks

This directory holds programs that time the library.
They are built with the tests, so that they keep compiling, but a benchmark is not a test and none of them is run by `ctest` except as a smoke test of the smallest point counts.

| Program | What it times |
| --- | --- |
| `bench_transform` | A few classes of Mapping in detail, over a sweep of point counts |
| `bench_survey` | Nearly every class of Mapping, every projection, and some operations on Regions and images |
| `bench_frameset` | The transformations of whole FITS headers and FrameSets, and reading them |
| `bench_lock` | Locking a FrameSet |

`compare_versions.py` uses the first three to compare the speed and the accuracy of two versions of the library.
`docs/reports/performance-9.7.0.md` reports what it found for AST 9.7.0, compared with 9.6.0.

## Comparing two versions

`compare_versions.py` takes two revisions from the git repository, builds them in the same way, and links each with the programs in this directory.
It needs Python 3.6 or later, CMake and a C compiler, and writes only to its working directory.

```shell
python3 perf/compare_versions.py --old v9.6.0 --new HEAD --work ../ast-compare
```

This builds both versions, times them, writes the coordinates that each gives, and prints the results as Markdown tables.
The steps can be given by name to do only some of them: `build`, `link` (compile the programs again after a change to them), `time`, `values`, `accuracy` and `report`.

- The two versions are run alternately, and the order is reversed in every other round, so that whatever else the computer is doing affects both.
  Each round takes two or three minutes, and `--rounds` says how many there are.
  The ratio given is the median of those from the rounds, with its range.
- `values` also writes a digest of the coordinates from each transform to `digests.json`, which shows if two computers give the same bits.
- `accuracy` compares the coordinates with values calculated to 60 digits, and needs the `mpmath` package.
  It also finds the largest difference between the two versions for each FrameSet.
  Both versions are given the same dump of the FrameSet, so that a change in how a header is read is not mistaken for a change in the arithmetic.
- `--only` selects the benchmarks to time and to report.
  One of them, `scale`, is not run unless it is named.
  It transforms the pixels of an image from one of the 189 detectors of LSSTCam (`lsst2.ast`) and one from the Roman WFI (`roman_wfi01_l2.ast`) in calls of between 1 and 16.8 million points.
  Each round takes two to four minutes, most of it with the old version.

  ```shell
  python3 perf/compare_versions.py --work ../ast-compare --only scale --rounds 3 link time report
  ```

- `--cmake-arg` passes an option to CMake, such as `--cmake-arg=-DCMAKE_C_COMPILER=gcc`, for both versions.

## bench_transform

`bench_transform` times `astTranP` over a sweep of point counts from 1 to 4088 x 4088, the Roman WFI science area, for the transforms that dominate a Roman WCS: SphMap both ways, two-dimensional PolyMaps of degree 2, 1 and 5, the iterative inverse of the degree-2 PolyMap, a degree-3 ChebyMap and its iterative inverse, a cubic SplineMap and its iterative inverse (with positions in pixel order and in random order), a diagonal and a full 2x2 MatrixMap, and a full 3x3 MatrixMap.
It also times a series CmpMap of the full 2x2 MatrixMap, the degree-5 PolyMap and the full 2x2 MatrixMap, not simplified, because a series CmpMap passes its points to its components in batches of at most 8,192, so in a WCS pipeline no component sees more than that many points in one call.

Each measurement times a calibrated batch of repeated calls: the batch grows until it runs for at least 20 ms, and the amortised per-call time is recorded.
At small point counts a single call is dominated by call overhead and clock resolution, so batching is what makes those rows meaningful.
The inputs stay hot across a batch, so small and medium point counts measure compute-bound throughput and the largest counts, which exceed the last-level cache, measure bandwidth-bound throughput.
The figure reported for each point count is the median over the reps (`-r`, default 5).

```
bench_transform [-o output.csv] [-r nreps] [-N maxpoints]
                [-t name[,name...]] [-v default|scalar|simd]
                [--baseline baseline.csv] [--markdown] [--values file]
```

- `-o` writes every measurement as a CSV row `transform,n_points,rep,time_s`.
- `-N` stops the sweep at the largest point count not above `maxpoints`; `-t` runs only the named transforms.
  Together they make a focused run take seconds rather than minutes.
- `-v` selects a code path through the `UseSIMD` attribute in a library that has one, and is refused otherwise.
- `--markdown` prints the summary as a Markdown table, ready for a pull request.

### Comparing with a baseline

Speed-ups and regressions are measured against a baseline: the CSV of an earlier run, on the same machine, of a build of the commit being compared against.
Build that commit in a separate worktree so the two builds can be run back to back, with the same compiler and options:

```shell
git worktree add --detach ../ast-base master
cmake -S ../ast-base -B ../ast-base/build -DCMAKE_BUILD_TYPE=Release -DAST_C_STANDARD=11
cmake --build ../ast-base/build --target bench_transform
../ast-base/build/perf/bench_transform -o base.csv

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DAST_C_STANDARD=11
cmake --build build --target bench_transform
build/perf/bench_transform -o new.csv --baseline base.csv --markdown
```

The summary then shows, for every transform and point count the two runs share, the baseline throughput, the new throughput and their ratio.
A ratio above 1 is a speed-up.

Some care is needed for the numbers to mean anything:

- Build both trees the same way.
  Compiler flags inherited from the environment (a conda environment sets `CFLAGS` and `LDFLAGS`, for instance) apply to both builds only if both are configured in the same shell.
- Run on an otherwise idle machine, and run the two benchmarks one after the other rather than at the same time, since the largest point counts are limited by memory bandwidth.
- Expect a few per cent of noise between runs.
  Re-run before believing a small difference, and read a change in a transform the commit did not touch as noise or as a change in code placement.
- Results are specific to one machine and compiler, so a baseline is not committed to the repository.
  Record the numbers that justify a change in its pull request, with the machine, compiler and build options.

- `--values file` times nothing, and writes the parameters, inputs and outputs of each transform in hexadecimal, for `compare_versions.py`.

## bench_survey

`bench_survey` times one example of nearly every class of Mapping in both directions, for one point and for 65536 points in random order.
It is for finding the classes whose speed has changed, including any that have become slower.
It also times each projection, conversions between common celestial, spectral and time systems, `astAddRegion` for a Moc, `astMask`, and the Mapping between two images that have the same projection.

```
bench_survey [-r nreps] [-N points] [-o output.csv] [-t text]
```

`-t` runs only the benchmarks whose names contain the text.

## bench_frameset

`bench_frameset` times what a real image needs: reading its header, and transforming a grid of 256 x 256 pixels that covers it to world coordinates and back.

```
bench_frameset [-n side1,side2,...] [-r nreps] [-o output.csv]
               [--values file] [--save dir] file[@size1,size2,...] ...
```

Each file is a FITS header with a card on each line, such as those in `ast_tester/fixtures/wcsconv/inputs`, or the dump of a FrameSet.
The size of the image comes from the header, or from the numbers after the `@`.
`-n` gives the number of points along each side of the grid, or a list of them to time several sizes of call.

## `bench_lock.c`: object locking

Measures the cost of an `astUnlock`/`astLock` pair on a FITS-WCS FrameSet
(a TAN projection read through a FitsChan). Locking a FrameSet also locks
every Object it contains, so each `astLock` runs the Object class's lock
management, including `ChangeThreadVtab`, once per component Object.

Before timing, the program creates one object of each of about 25 classes,
so that the calling thread's list of known vtabs is about as long as in a
real application. `ChangeThreadVtab` searches that list.

### Building

Time it in an optimised build without sanitizers, with thread support
(the default when pthreads are available):

```sh
cmake -B build-rel -DCMAKE_BUILD_TYPE=Release
cmake --build build-rel --target bench_lock
```

With autotools, `make check` builds `perf/bench_lock`.

### Running

```sh
build-rel/perf/bench_lock [N]      # N unlock/lock pairs, default 200000
```

It prints the mean time per unlock/lock pair.

To see where the time goes, `perf` is the lighter option where it is
permitted. Otherwise use callgrind with a smaller N:

```sh
valgrind --tool=callgrind --callgrind-out-file=cg.out ./bench_lock 20000
callgrind_annotate --inclusive=yes cg.out
```

### Results

Measured 2026-09-29 on Linux x86-64, GCC, Release build, five runs each.
They record the effect of changing how `ChangeThreadVtab` (`src/object.c`)
finds the calling thread's vtab for an Object's class:

| `ChangeThreadVtab` lookup | ns per unlock/lock pair |
|---|---|
| `strcmp` of class names over the thread's known vtabs | 2350-2550 |
| Comparison of class identifiers (`vtab->top_id->check`) | 1470-1590 |
| Class identifiers, plus an early return when the Object already uses one of the calling thread's vtabs | 990-1060 |

With class-name comparison, callgrind showed about 300 `strcmp` calls per
`astLock` of this FrameSet, and `ChangeThreadVtab` accounted for about 52%
of all instructions executed.

The benchmark measures only the case where the Object already uses the
calling thread's vtabs, which is what the early return skips. The middle
row was measured with the early return disabled. It slightly overstates
the cost of the identifier comparison, since without the early return an
Object that already uses the right vtab also takes and releases a
reference on the calling thread's global data.
