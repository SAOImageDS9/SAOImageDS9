# TODO: WCS mosaics from ASDF, XISF and AVM-tagged bitmap images

**Goal.** Let `mosaic wcs` (multi-file, one tile per file) take ASDF, XISF and
photo/TIFF images that carry AVM WCS tags, as well as FITS. The case that
matters most is a Roman WFI exposure: 18 detector `*_cal.asdf` files, each with
a GWCS that includes a strongly non-linear polynomial distortion.

Written 2026-12-18 against `master` @ `b1e45c258`. The working docs from the
ASDF/XISF branches (`TODO_ASDF.md`, `TODO_XISF.md`, `WCS_TEST_PLAN.md`,
`ASDF_NATIVE_SUPPORT_DESIGN.md`) were removed in `38ccf9618`. Get them back with
`git show 38ccf9618^:TODO_ASDF.md` and so on. `PHASE3_WCS_HANDOFF.md`, still at the
repo root, explains the *old* route, ASDF's WCS going in through `wcs replace
<which> <tempfile>`; since T-A (§1.6) the WCS is built in C++ instead.

**Status 2026-12-19 — every item in §5 is done and committed** on branch
`mosaic_asdf_xisf_avm` (cut from `master` @ `b1e45c258`). Pushed up to
`409716248` as PR SAOImageDS9/SAOImageDS9#508, whose six CI builds (Ubuntu,
Windows, four macOS) passed on the first push, through `7893ad62a` (later
pushes not yet reported); the TODO-only `d1436f690` is not pushed.

| Commit | What |
|---|---|
| `5150463f3` | T-B deferred alignment (§1.5), `mosaic wcs` for XISF/AVM/ASDF (§3.5), §2.4 and §3.1 fixes, `parseWCS` fix |
| `cb31c7fc6` | D-2 mesh warp prototype (§2.5) |
| `614582843` | warp cache; fill loops, region stats, `data`, crop, centroid, contours warp-aware |
| `44316d770` | D-2a TAN reference grid (§2.6) |
| `9497b08b1` | TAN-mode fixes: masks, RGB channels, off-tile round trip (§2.6) |
| `881abe37e` | per-tile header and backup bookkeeping (§3.6) |
| `2ec04a8c5` | block-stored GWCS values written as YAML 1.1 floats (§4.2) |
| `53379a6af` | `DS9_MOSAIC_*` env knobs retired, tolerance fixed at 0.1 px (§2.7) |
| `09933aff8` | T-A: ASDF GWCS built in C++ as the array loads (§1.6) |
| `fa02b34f9` | docs: `file.html` mosaic section, command/xpa/samp/framecmd, release notes |
| `27a787709` | coordinate grid drawn through the TAN grid (§2.9) |
| `9e6e768e6` | TAN grid with square, orthogonal pixels (§2.10) |
| `409716248` | image-coordinate region lengths and angles per tile (§2.10) |

Plus TODO-only commits; the panner needed no change (§2.8). In the separate
`Tests/` repo: `6631401`, `2df25d1`, `e430c49`, `c105044` (`mosaicwcs.sh`
and fixtures, §4.2, §2.10; 32 checks). Still uncommitted there, mixed with the user's own edits: the
`mosaicwcs.sh` line in `all.sh`, and the `,1` probe updates in `asdf.sh` and
`xisf.sh` (§3.6).

**Open (none blocking):**
- AVM WCS still arrives after the load (Tcl), so an AVM tile is briefly
  pending and the view is not re-centred after it aligns (§1.5).
- A user `wcs replace` on a tile is dropped by `block` (pre-existing; in a
  WCS mosaic that tile goes back to pending) (§1.5).
- XISF distortion (`DistortionModel:*`) not applied (§3.2); GWCS
  `bounding_box` dropped by `yamlchan.c` (§3.3).
- Not automated in `Tests/`: RGB channel alignment, SIP mask placement,
  panner, frame lock, Roman data (§4.2, §2.8).
- Frame lock off-centre disagrees by up to ~4″ for frames of different pixel
  scale — `wcs align` limitation, not mosaic-specific (§2.6).
- `fitsy asdf coefficients` (tclfitsy) has no callers since T-A (§1.6).
- Coordinate grid on a TAN mosaic (fixed, §2.9): not automated in
  `Tests/`; 3-D frames' grid not addressed.
- Image-coordinate regions on a tile flipped against tile 1, or without a
  celestial WCS, still use the old `refToImage` path (§2.10).
- `xpaset ds9 catalog symbol units arcsec` fails to parse; not investigated
  (§2.10).
- Code review (§2.11): cube warps built at slice 1 only (coupled WCS not
  handled); no `Context`-owned reference projection; gap sky extrapolated
  from the nearest tile; AST identity-MatrixMap bug not reported upstream.
- Paths from this machine in this file and `utils/mosaic_align_probe/`
  (`/Users/...`, the scratchpad) — tidy before merging.

---

## 0. What was believed vs. what the code says

| Belief | Verdict | Evidence |
|---|---|---|
| Non-FITS formats get their WCS attached too late for mosaics | **True for ASDF and AVM. False for XISF.** | §1 |
| Roman ASDF uses distortion coefficients | **True.** The GWCS carries polynomial distortion as coefficient ndarrays (6×6 `float64`, per old `WCS_TEST_PLAN.md` J-2). DS9 reads them *exactly* through `AstYamlChan`, not as a SIP approximation | `fitsimage.C:3966` `yaml2ast()` |
| Distortion coefficients are handled badly even for FITS | **True for alignment and mosaics; false for single images.** AST reads SIP/TPV/-TAB exactly (`fits2ast()`, `fitsimage.C:3862`, `SipReplace=0`, `TabOK=1`), so readouts, grids, regions and catalogs in one image are exact. Placement between images is where it breaks: each tile is reduced to a single affine matrix fitted at its centre | §2 |

---

## 1. The timing problem

### 1.1 How a WCS mosaic is assembled

1. Each `mosaic wcs` load adds a `FitsImage` to the chain
   (`Context::loadMosaic`, `context.C:1433`), then `loadFinish()` → `block()`.
2. `Context::block()` ends with `processMosaicKeywords(fits)` for
   `WCSMOSAIC` (`context.C:607`).
3. `processMosaicKeywords` (`context.C:2087`) walks **every** tile:
   `if (!sptr->hasWCS(mosaicSystem)) return 0;`, then
   `setwcsToRef(calcAlignWCS(fits, sptr, ...))`.
4. If it returns 0, `block()` fails, `loadFinish()` fails, and
   `loadMosaic` calls `unload()`. **Every tile is lost, not just the new one.**

So each tile **must already have its WCS inside the C++ load call.**

### 1.2 When each format's WCS shows up

| Format | Where the WCS comes from | When | Mosaic-ready? |
|---|---|---|---|
| FITS | header cards → `initWCS()` | during load | yes |
| **XISF** | `fitsy/xisf.C` writes FITS cards into the synthetic `FitsHead` (`xisf.C:~1507`) | during load | **yes, timing is fine.** Only the plumbing is missing (§3.2) |
| **ASDF (GWCS)** | `AsdfLoadArray` (Tcl) → `AsdfExtractWcsText` → temp file → `$frame wcs replace 1 $tmp` (`asdf.tcl:1070`) | **after** `ProcessLoad` returns | **no** |
| **ASDF (L3 `fitswcs_imaging`)** | Tcl turns the node into cards → `wcs replace 1` with the `#ASDF-FITS-WCS` sentinel (`asdf.tcl:1029`) | after `ProcessLoad` | **no** |
| **Photo/TIFF + AVM** | `AVMLoadPhoto` (Tcl) → `wcs replace text 1 {{cards}}` (`avm.tcl:44`) | after `ProcessLoad` | **no** |

### 1.3 Other problems on the post-load route

These will show up as soon as the timing is fixed:

- **FIXED (T-B).** **`which` is hard-coded to `1`** in `asdf.tcl:1029`, `asdf.tcl:1070` and
  `avm.tcl:44`. `findAllFits(which)` indexes **mosaic tiles**, so in a mosaic
  every later tile's WCS would **overwrite tile 1's**. It has to be the index of
  the tile just loaded (the mosaic count after the load).
- **FIXED (T-B).** **`wcs replace` never re-runs alignment.** `Base::wcsReplaceCmd`
  (`basecommand.C:4427`) and `wcsReplaceTxtCmd` (`:4451`) call
  `replaceWCS()` per slice and stop there. `wcsToRef_` stays at whatever
  `processMosaicKeywords` last computed.
- **FIXED (T-B).** **The AVM WCS does not survive a `block`.** It goes in as a user override
  (`wcsAltHeader_`). `FitsImage::block()` → `resetWCS()` (`fitsblock.C:75,142`;
  `fitsimage.C:1312`) throws that away and re-reads the photo's own header, which
  has no WCS. ASDF solved this for itself with `wcsYaml_` / `wcsCards_`; AVM
  has no equivalent. In a mosaic, `processMosaicKeywords` runs inside that same
  `block()`, so a block-factor change would drop the whole AVM mosaic. *(Inferred
  from the code; confirm with one AVM photo plus `block to 2`, then
  `has wcs wcs`.)*
- **FIXED (T-B).** **Slices share one `istream`** in the `wcsReplaceCmd` loop. The YAML and
  `#ASDF-FITS-WCS` branches drain it with `ss << str.rdbuf()`, so slice 2 onwards
  of a cube probably gets an empty stream and no WCS. Doesn't matter for 2-D
  Roman tiles, but check it before cubes are allowed in mosaics.

### 1.4 Ways to fix the timing

**T-A: put the WCS on the image before `loadFinish()` (recommended for ASDF).**
`FitsImageAsdf` already has the container open through `fitsy/asdf.C`. Move
GWCS-subtree extraction into C++ next to it (the Tcl to port is
`AsdfExtractKeySubtree`, `AsdfIsBareTransform`/`AsdfWrapBareTransform`,
`AsdfResolveNdarrays`, `AsdfFitsWcsImagingCards`, and the
`AsdfWcsGridShape`/`AsdfSameGrid` guard). Then set `wcsYaml_`/`wcsCards_` before
`initWCS()` runs. This matches the "one implementation per format" principle
from the C++ port. It also removes the temp file, the hard-coded `which`, and the
"attach after load" class of bugs the old TODO kept finding (mask-layer attach,
wrong-grid attach). Cost: the largest change here, and the Tcl versions are
well tested (keep the fixtures).

**T-B: defer alignment, no grammar change (fits AVM, and works as a stopgap for ASDF).**
1. `processMosaicKeywords`: a tile with no WCS **yet** should be left pending
   (identity `wcsToRef_`, flagged) instead of failing the whole load.
2. `Base::wcsReplaceCmd`/`wcsReplaceTxtCmd`/`wcsResetCmd`: after the loop, if
   `currentContext->mosaicType == WCSMOSAIC`, re-run
   `processMosaicKeywords(fits)` and `update(MATRIX)`. Only `basecommand.C`
   and `context.{h,C}` change. No `parser.Y`/`lex.L` edits.
3. Tcl: pass the correct tile index, not `1`. At the end of the load,
   `Warning` if any tile is still pending. Tcl currently can't see which tile
   is pending, so add a getter (needs grammar) or accept the warning-only
   behaviour.
4. AVM: add a "file's own WCS" store like `wcsCards_` (e.g. reuse
   `replaceWCSCards` with a neutral sentinel such as `#FILE-FITS-WCS`). Then the
   cards survive `resetWCS()` and therefore `block`.

Risk with T-B: the mosaic shows briefly with unaligned tiles, and code that
assumes every WCSMOSAIC tile has a WCS (`hasWCS` checks in coordinate
readout, crop, regions) has to tolerate pending tiles. Audit with
`grep -n 'WCSMOSAIC\|isMosaic()' tksao/frame/*.C`.

**Recommendation:** T-B first, because it unblocks all three formats with no
bison/flex work. Do T-A for ASDF afterwards as cleanup.

### 1.6 T-A design (started 2026-12-18)

Hook: `FitsImageAsdf::FitsImageAsdf` sets `wcsYaml_` or `wcsCards_` **before**
`process()`. `process()` → `load()` → `block()` → `resetWCS()` already rebuilds
from those members, so the WCS exists from the first build, survives `block`,
and needs no Tcl attach, temp file or tile index (`LoadedTileWhich`).

Port to a new `fitsy/asdfwcs.C` (text-based, same semantics as the Tcl):
`AsdfExtractKeySubtree` (keys wcs/wcs_l2/wcs_l1 at indent "  " then "",
then `wcs` at "    "), `AsdfIsBareTransform`/`AsdfWrapBareTransform`,
the 4-line header (`#ASDF 1.0.0`, `%YAML 1.1`, `%TAG ! tag:stsci.edu:asdf/`,
`--- !core/asdf-1.1.0`), `AsdfResolveNdarrays` (reuse `asdfYaml`/`asdfArray`
and `FitsAsdfFile::block`; numbers as YAML 1.1 floats, cf. `AsdfYamlNum`),
`AsdfFitsWcsImagingCards` (+Body, InlineNdarray, CelestialRadesys, FitsCard;
`%.17g`), and the grid guard (`AsdfWcsGridShape` = node resolved from `data`
like `AsdfResolvePath`: has `/` → as is; `roman/data`; unique tail match;
`AsdfSameGrid` = last two dims equal).

Outcomes → a note for Tcl in global `asdf(wcsnote)` (Tcl_SetVar, no grammar):
none found = silent; extraction error = "unable to extract WCS"; unknown grid
= "cannot tell which array the WCS describes"; grid mismatch = silent;
built but `!hasWCS` after process = "AST could not read this WCS".
Masks get their own WCS in C++ (harmless now: it is the mask's FitsImage,
not `$current(frame) wcs replace` on the image, that the old bug hit).
Tcl `AsdfLoadArray`: drop the attach block, Warning the note, keep
`MosaicWCSCheckPending`. Then delete the dead Tcl procs.

**Done 2026-12-18.** As designed above, with these details:
- `asdfWcs()` and its helpers are appended to `fitsy/asdf.C` (no new source
  file, so no autoconf change); `ASDF_WCS_*` codes in `fitsy/asdf.h`.
- `FitsImageAsdfNext` now takes the previous plane's `FitsImage*` and copies
  its `wcsYaml_`/`wcsCards_`, so every cube plane has the WCS (new public
  getters `wcsYaml()`/`wcsCards()`).
- C++ reports through two Tcl globals: `asdf(wcsnote)` (a message, or "") and
  `asdf(wcskind)` (1 if a WCS was produced). "AST could not read this WCS"
  stays in Tcl (`has wcs wcs` after the load, non-mosaic only): in the
  constructor the WCS isn't built yet, so checking there warned on every file.
- Rank check only for block-stored arrays: inline arrays may omit `shape:`
  (rank 0), and rejecting them dropped 30 fixtures' WCS on the first try.
- 20 Tcl procs deleted from `ds9/library/asdf.tcl` (~530 lines:
  `AsdfExtractWcsText`, `AsdfAttachWcs*`, `AsdfResolveNdarrays`, `AsdfNest`,
  `AsdfYamlNum`, `AsdfFitsWcsImaging*`, the grid guard, ...). Gotcha when
  doing that by script: `AsdfWrapBareTransform`'s braced YAML template ends
  with `}` in column 0, which looks like the end of the proc.
- `fitsy asdf coefficients` (tclfitsy) has no callers now; left in place.
- Masks now get their own WCS on their own image (FITS masks always did).

Results: `asdf.sh` 193/0 (+4/0, 3/0) with every warning/error message
identical to the pre-T-A run; `mosaicwcs.sh` 24/24; `backup.sh mosaic`
passes; a Roman L3 coadd (cards path) matches pure TAN to ~1e-7° and keeps
its WCS through `block to 2` and back.

### 1.5 T-B as implemented (2026-12-18)

- `Context::processMosaicKeywords`: a WCSMOSAIC tile with no WCS in
  `mosaicSystem` (or any tile while the reference tile, `fits`, has none) gets an
  identity `wcsToRef_` and is left **pending**; the load no longer fails.
  `Context::mosaicPending()` counts them; `isWCSMosaic()`/`realignMosaic()`
  are new public accessors.
- `Base::wcsApply()`/`wcsChanged()` (`basecommand.C`): every `wcs
  replace/append/reset` variant reads its text once and gives each slice its
  own stream, then in a WCS mosaic re-runs the whole alignment walk,
  `alignWCS()` and `update(MATRIX)`.
- Grammar: `$frame has wcs mosaic` → 1 when the frame is a WCS mosaic with no
  tile pending. **`parser.Y` only** (reuses `MOSAIC_`); `/usr/bin/bison` 2.3 no-op
  regen was byte-identical first, so the `parser.C` diff is the one rule.
- `FitsImage::replaceWCS`: a `#FILE-FITS-WCS` first line is treated like
  `#ASDF-FITS-WCS` (cards stored in `wcsCards_`, re-applied by `resetWCS()`).
  `avm.tcl` now sends that.
- Tcl (`mosaicwcs.tcl`): `LoadedTileWhich $frame` = first slice of the last
  tile (`get fits count` − slices per tile + 1), used by `avm.tcl` and both
  `asdf.tcl` attach procs instead of `1`. `MosaicWCSCheckPending $frame $mode`
  warns, called from `ProcessLoad` for every type except asdf/photo/tiff.
- **Behaviour change for FITS:** a WCS-less tile in `mosaic wcs` / `mosaic
  image wcs` now loads unaligned with a Warning ("Mosaic: a tile has no WCS in
  wcs and is shown unaligned") instead of failing and unloading every tile.
- **Side bug fixed, `FitsImage::parseWCS`:** `str.get(buf,80,'\n')` reads 79
  chars, so a newline-terminated card filling all 80 columns (any long
  comment) left its `\n` behind and **every card after it was dropped**. `wcs
  replace` with cards pasted from a real header (`mips24.nonan.fits`) gave a WCS
  37° off. Now eats that `\n`; unterminated headers unaffected.

Tested (scratch harness; `Tests/mosaicwcs.sh` now covers the FITS/AVM parts, §4.2): `ch4.nonan` + `mips24.nonan`
`mosaic wcs` vs. the same with tile 2, or tile 1, WCS-stripped then `wcs
replace`d: tile pixel and sky under 8 canvas points (4 per tile) identical to
all printed digits; `has wcs mosaic` 0 while pending, 1 after; `wcs reset 1` on
the stripped tile → pending again. AVM `photo/avm.png`: WCS exact after `block
to 2`/`block to 1` and after `wcs reset`. `Tests/photo.sh avm`: 20/20 pass.

**Still open from T-B:**
- ~~ASDF/AVM loaders must call `MosaicWCSCheckPending` after attaching.~~
  Done in step 4 (§3.5); ASDF's WCS is no longer late at all since T-A (§1.6).
- No re-centre after a late alignment (now only AVM tiles are late): `loadDone` centres with the tile still
  pending, so the view can be off after the attach.
- A user `wcs replace` is an override (`wcsAltHeader_`) that `block` drops,
  as before; in a WCS mosaic that tile now goes back to pending (previously
  `block()`'s failure was ignored by `blockCmd` and the old matrix kept).

---

## 2. The distortion problem (FITS too)

### 2.1 What the code does

- `Base::calcAlignWCS(fits1, fits2, ...)` (`base.C:792`) builds the full AST
  pixel→pixel mapping between two images. Then it **reduces it to one affine
  `Matrix`** with `astLinearApprox` over a **±10 px box at fits2's centre**
  (tolerance about 1 px; HPX gets a footprint-sized box). If the fit fails it
  falls back to the local Jacobian at the centre.
- That matrix is the tile's `wcsToRef_`, and rendering uses
  `dataToRef = wcsToRef_ * rgbToRef` (`fitsimage.C:2827`). **One affine transform
  per tile, through the whole render pipeline.**
- Frame align / WCS lock (`base.C:649–680`, `frame.C:632`, `framea.C:66,147`)
  go through the same `calcAlignWCS`, so they have the same limit.

### 2.2 What that means

- Within one tile, everything that goes through AST (coordinate readout, grid,
  regions, catalogs, contours-to-sky) is exact.
- Between tiles: each tile is placed and rotated as a rigid affine copy of
  its centre's local tangent. Curvature (SIP, TPV, GWCS polynomials) shows up as
  **misregistration that grows towards tile edges, and visible seams.** For
  Roman (4088² detectors, distortion strongly non-linear; old test plan R7) this
  is the main problem. For typical HST/SIP FITS mosaics it's smaller but real.
- The readout stays self-consistent: it reports the true sky position of the
  pixel *under the cursor*. But that pixel is drawn in the wrong place relative to
  its neighbour tile, so readout and picture disagree across a seam.

### 2.3 Options, cheapest first

**D-0: Measure first. DONE 2026-12-18.** `utils/mosaic_align_probe/`
(script, README with tables, raw `results/`). On real Roman L2 `_cal` files:

- DS9's centre-box affine misplaces tiles by **16–34 px (1.8″–3.7″) at the
  edges** of a multi-detector mosaic (RMS 5–11 px), and 3.6 px between dithers of
  one detector.
- The same distortion refit as **FITS SIP order 5 gives the same numbers**, so
  this is not ASDF-specific.
- D-1 (one affine over the whole footprint) helps only 10–40%.
- D-2: **8×8 cells → ≤0.93 px worst case; 16×16 → ≤0.25 px worst, ≤0.06 px RMS.**
- **New finding: tile 1's pixel grid is a bad mosaic reference.** Other
  detectors land 0–11% inside it, so mapping into it extrapolates tile 1's
  distortion polynomial (SIP and GWCS disagree there by up to 3 px; AST can't
  tell, because `bounding_box` is dropped). Against an undistorted TAN grid at
  tile 1's centre, each tile's error depends only on its own distortion (14–24 px
  for one affine, ≤0.08 px at 16×16). See D-2a.

**D-1: Better single affine.** *Dropped as a fix on its own: D-0 shows only
10–40% improvement.* Original idea (small, contained to `calcAlignWCS`): Least-squares
fit over the **whole tile footprint** (e.g. a 9×9 grid) instead of the ±10 px
centre box. This spreads the error across the tile instead of letting it grow
from the centre outwards, which roughly halves the worst case. It still can't
represent curvature. Only for the mosaic path: frame-align of a small
image onto a big one may still prefer the local fit, so add a parameter instead of
changing the default.

**D-2: Piecewise-affine tiles** (medium; the realistic "correct enough" fix).
Divide each tile into N×M cells (e.g. 8×8 for a 4088² detector), each with its
own affine `wcsToRef`, chosen so the residual is under ~0.1 px. Rendering
(`fillImage` and friends, which loop over tiles using one inverse matrix)
needs a per-cell lookup. Coordinate readout, region hit-testing, crop and
pan/zoom bounds all use `dataToRef`/`refToData` and have to become cell-aware.
Worth sketching the render loop change before committing.

**D-2 design (2026-12-18).**

- *Representation: a bilinear mesh, not independent per-cell affines.* Each
  aligned tile gets a `TileWarp` (new `tksao/frame/tilewarp.{h,C}`): two
  regular node grids, each node holding the exact mapped position, with
  bilinear interpolation between nodes. Forward grid over the tile's DATA
  rectangle → ref coords; inverse grid over the tile's ref bounding box →
  DATA coords. A mesh is continuous (no cracks or overlaps at cell edges, which
  independently fitted affines would leave), and lookup is a floor plus four
  multiply-adds. Bilinear interpolation of nodes is somewhat less accurate per
  cell than a least-squares affine, so the node count comes from a tolerance
  (default 0.1 px, measured at cell centres and edge midpoints against AST):
  N = 4, 8, 16, 32, 64 per side until it passes. D-0 suggests 16–32 for Roman L2.
- *Exact map.* The same `cvt` FrameSet `calcAlignWCS` builds (tile FITS pixel
  → reference FITS pixel), sampled with `astTran2`, with `ref = cvt(d+.5)-.5`
  matching `wcsToRef_ = T(.5)·A·T(-.5)`. The inverse grid is built by Newton
  iteration on the forward mesh, not from AST's inverse (GWCS polynomial
  inverses may be iterative or missing), so forward∘inverse is consistent by
  construction; it is then checked against AST's forward map.
- *No warp when it isn't needed.* If the affine is already within tolerance
  everywhere on the tile (L3 skycells, plain TAN FITS, XISF, AVM), the tile
  keeps today's matrix path unchanged.
- *The affine stays.* `wcsToRef_` becomes the footprint least-squares fit
  (D-1) when there is a warp, and the whole `Matrix` family keeps meaning
  "the tile's best global affine": bounds, panner, zoom-to-fit, crop
  rectangles, lengths and angles keep using it (≤ ~1% scale error on Roman).
  `TileWarp` stores the max |exact − affine| as a margin, so loops can reject
  a tile with the affine first and pay for the mesh only near it.
- *What becomes exact, in order:*
  1. `Frame::fillImage` (prototype first), then `fillMask`, `FrameRGB`,
     `FrameT`, `FrameMultiColor`. Per tile: `ref = screen·sysToRef`,
     `data = warp→toData(ref)`, then today's bounds test.
  2. Point conversions in `fitsmap.C` (IMAGE/PHYSICAL/DETECTOR/AMPLIFIER and
     every WCS system all go through `refToImage`/`imageToRef`).
  3. Tile hit-testing (`Base::isInCFits`, `isInFits` and the like).
  4. Region statistics and analysis (`frblt.C`, ~30 `refToData` uses), crop,
     cuts, contours-to-sky.
- *Reference stays tile 1's pixel grid for D-2.* Alignment between tiles is
  still exact with that choice (both tiles go through the same sky → ref map),
  but far tiles see tile 1's extrapolated polynomial: distorted display and
  possibly bad inverse convergence. That is what D-2a fixes; it reuses the same
  machinery with a different reference FrameSet.
- *Test.* L2 `wfi01` + `wfi10` (f146, same exposure, today 33 px off) and the
  f213 dithers: a self-check of the mesh against AST at random points
  (`DebugMosaic`), plus readout across tiles. L3 and FITS mosaics must come out
  with no warp and identical numbers.

**D-2a: A TAN mosaic reference grid** (goes with D-2). Build the
reference as an undistorted TAN projection at tile 1's centre, scale and
orientation, and align *every* tile (tile 1 included) to it through cells. This
changes the mosaic's ref coordinates away from "tile 1's image pixels", so
anything that assumes ref == tile 1 image coordinates (frame align/lock to
non-mosaic frames, crosshair, panner, `pan to image`) needs checking. Cell count
should come from a tolerance (e.g. 0.1 px) and differ per tile, not be fixed.

**D-3: Exact per-pixel mapping** (`astTranGrid` cached per tile at the
current zoom/pan). Exact, but a cache keyed on the view, invalidated on every
pan/zoom/rotate. Probably too slow for interactive use with 18×16 Mpx.

**D-4: Resample on load** (optional mode, not a replacement). Use
`astResampleX`/`astRebinSeq` to put all tiles on the reference tile's grid as one
image (Montage/`reproject` style). Exact registration and a simple render
path, but pixel values are interpolated, memory is large, and per-tile identity
(DQ, header per tile) is lost. Could be a separate "resampled mosaic"
command later.

**Recommendation (revised after D-0):** skip D-1. Go to D-2 + D-2a, with
tolerance-driven cell counts (expect 8–16 per side for Roman detectors). Keep
D-4 as a possible separate feature.

### 2.5 D-2 as implemented (2026-12-18; `cb31c7fc6`, `614582843`)

- `tksao/frame/tilewarp.{h,C}` (new; listed in `tksao/configure{,.ac}`): class
  `TileWarp`, a bilinear forward mesh DATA → ref and a Newton-inverted inverse
  mesh ref → DATA. Node count per side grows 5→9→17→33→65 until the error at
  half-step check points is ≤ tol. `build()` returns NULL when a least-squares
  affine is already within tol, so undistorted mosaics keep today's path.
- `Base::calcAlignWarp` (`base.C`) builds the same AST `cvt` as `calcAlignWCS`
  and hands it to `TileWarp::build`. With a warp, the tile's `wcsToRef_` is the
  warp's least-squares affine (the footprint fit), not the centre linearization.
- `Context::processMosaicKeywords` builds a warp per WCSMOSAIC tile. Tolerance is
  0.1 px, fixed in `Context::mosaicWarpTol()` (was the env knob
  `DS9_MOSAIC_WARP`, retired in §2.7).
- Warp-aware so far: `Frame::fillImage` (per-tile table, quick reject on the
  affine with a slack of the affine margin, then `toData`), `findFits`,
  `isInFits`, `isInCFits`, and 2-D `mapFromRef`/`mapToRef` (so coordinates,
  the pan readout and anything built on `mapToRef` see the warped position).

**Measured.** Roman L2 f213, 6 `_cal` tiles (the D-0 set):

| tile | nodes/side | mesh error | affine off by |
|---|---|---|---|
| `…002_0002_wfi16` | 17 | 0.056 px | 3.5 px |
| `…002_0003_wfi16` | 33 | 0.071 px | 16.3 px |
| `…003_0001_wfi18` | 33 | 0.063 px | 22.6 px |
| `…006_0001_wfi09` | 33 | 0.065 px | 30.8 px |
| `…007_0001_wfi07` | 33 | 0.059 px | 9.6 px |

Probing a 21×21 grid of points over the mosaic: at the 43 points that land on a
tile other than tile 1, the sky that tile reports vs tile 1's WCS at the same
ref point differs by median 0.23″ / max 2.23″ with warps off, and median 0.055″
/ max 0.17″ with warps on. 0.055″ is the probe's own half-pixel offset (it is
also the error on tile 1 itself). The worst remaining points sit far outside
tile 1 at a corner of another tile, where tile 1's GWCS polynomial is being
extrapolated, so the residual is probably the reference, not the mesh (D-2a's
TAN reference removes that question). Render of the 6-tile mosaic at zoom fit:
0.40 s on, 0.39 s off.

Not distorted: an L3 skycell mosaic (3 f158 cells) builds no warp. The FITS
`ch4.nonan` + `mips24.nonan` mosaic **does** get one (5 nodes, affine off by
0.21 px over its 5810 px height), so 0.1 px changes an existing FITS mosaic
slightly. If that is unwanted, a default of 0.5 px leaves it alone.

**Warp cache (done 2026-12-18).** Every tile load reruns
`processMosaicKeywords` over all tiles, and `Context::block()` rebuilds every
tile's `ast_` on every load too, so a warp is now cached per tile, keyed on:
- a hash of the inputs `initWCS()` built `ast_` from, for this tile and the
  reference tile (`FitsImage::wcsKey()`: the GWCS YAML text, else the
  header cards);
- the mosaic system, the tolerance, and the tile's size (blocking changes
  the size, so a block change rebuilds once).

It deliberately does not hash `ast_` itself: `astToString()` of a Roman GWCS
FrameSet spins for minutes. That was tried first and hung the load.

Measured on the 6-tile L2 set: 5 warp builds at load (was 15), 5 more at
`block to 8`, 5 more back at `block to 1`.

**Warp-aware now (done 2026-12-18).** `tilelocate.h` (new) holds
`TileLocator`, the per-tile "which DATA pixel is this point" test the render
loops share, with the mesh behind the affine's quick reject. Used by:
- `Frame::fillImage`, `Frame::fillMask`, and the `FrameRGB`, `FrameT` and
  `FrameMultiColor` fill loops;
- `FrameBase::saveFitsResampleFits` (save resample).

Point lookups go through `FitsImage::refToDataV`/`dataToRefV`/`widgetToDataV`:
- region statistics, histograms, radial and pixel-table walks in `frblt.C`
  (bounding boxes through new `FitsImage::refBoxToData`, which pads by the
  warp's margin);
- the `data` command, crop (`crop` set/get), centroid, the info panel
  (`framebase.C`, `framea.C`, `frame3dbase.C`), the graph projections, and
  region masks in `frsave.C`;
- contour vertices (`fvcontour.C`: the thread arg carries the tile and the
  grid → DATA matrix).

Verified:
- 14 sky points on the two most distorted tiles (wfi18, wfi09), each read
  from the tile alone and from the mosaic with `data wcs`. Warp off: 1 of 14
  right (the tile centre). Warp on: all 14 right. 8 come from the tile
  itself; at the other 6 an earlier tile overlaps, and the mosaic returns
  exactly that tile's own value.
- Renders of the 6-tile mosaic are byte-identical to before the refactor,
  warp off and on, including after `block to 8` and back.
- Contours on the blocked mosaic draw.

Note for testing: `data wcs` takes its width and height in **degrees**, so
`data wcs fk5 ra dec 1 1` asks for a 1°×1° box (32,700² Roman pixels) and
looks like a hang. Use about 0.00002.

**Still not warp-aware:**
- lengths and angles (`mapLenFromRef`, `mapAngle*`): the affine is the
  right local answer there to well under the margin;
- the 3-D frame's own render (`Frame3d`, ray casting via `refToData3d`);
- `frcommand.C` pan-bbox cursor snapping (uses `cfits`, normally tile 1).

### 2.6 D-2a as implemented (2026-12-18; `44316d770`, fixes `9497b08b1`)

- `Base::mosaicTanRef` (`base.C`) builds an undistorted TAN grid: tangent at
  the sky position of tile 1's centre (FITS pixel w/2+.5, h/2+.5), CD from
  tile 1's local Jacobian there (±1 px central differences in gnomonic
  standard coordinates), RADESYS ICRS. Since §2.10's fix the CD is made
  square and orthogonal: scale sqrt(|det J|), J's parity, +y along J's +y
  column (the Jacobian itself carried tile 1's 1.36° skew; the 2026-12-18
  table below was measured with it). It is a FITS-WCS header read through a
  `FitsChan`, returned as an opaque inverted `AstFrameSet`. NULL when tile 1
  has no 2-D celestial WCS or spans more than ~10° (one TAN projection is no
  good there).
- `Base::calcAlignWarpTan` places any tile on that grid: the footprint
  affine always, and a mesh when the affine is off by more than tol.
  `TileWarp::build` grew an out-parameter for the affine so the no-warp case
  still gets it.
- `Context::mosaicUseTan` decides once per walk: **TAN only when tile 1
  itself is off the TAN grid by more than tol.** Otherwise tile 1's pixels
  stay the reference, exactly as before, so undistorted mosaics (FITS
  `ch4`+`mips24`, L3 skycells, XISF, AVM) are unchanged; checked, both log
  "affine within 0.1 px, no warp" for tile 1 and keep the old path. In TAN
  mode tile 1 gets a warp and a non-identity `wcsToRef_` like any other tile
  (IRAF mosaics already have a non-identity tile 1, so the generic code
  copes). The choice is a function of tile 1's WCS, tol and system, all
  already in the warp cache key.
- **Sky ↔ ref hand-off (`fitsmap.C`).** In TAN mode a tile's warp and its WCS
  polynomial are only good over the tile, and callers convert sky positions
  through `cfits` (tile 1): pan to a sky position, `data wcs`, crosshair, sky
  regions. So `mapToRef`/`mapFromRef` for WCS systems hand a point that is
  off this tile to the first tile that holds it (`mosaicWcsToRef`,
  `mosaicTileAtRef`). Only in TAN mode (`mosaicOnTan()`: tile 1 has a warp);
  every other frame takes the old code path.
- (The env knob `DS9_MOSAIC_TAN=0` that forced tile 1's pixels as the
  reference for comparisons was retired in §2.7.)

**Measured.** Roman L2 f213, the 6-tile set. For 36 sky points (corners,
centre and one interior point of each tile, read from each tile loaded
alone), the crosshair's position in the mosaic (zoom 1) was compared with
where a pure TAN projection about tile 1's centre puts it. The TAN Jacobian
comes straight from tile 1's GWCS (Python env `ds9asdf`: asdf 5.4, gwcs 1.0.3;
no `roman_datamodels` needed to read `roman.meta.wcs`). Script:
`an10g.py` in the session scratchpad (copy it into `Tests/` with the mosaic
suite).

| tile | old ref: max off TAN | TAN ref: max off TAN |
|---|---|---|
| `…002_0001_wfi16` (tile 1) | 17.1 px | 0.054 px |
| `…002_0002_wfi16` | 20.6 px | 0.052 px |
| `…002_0003_wfi16` | 48.4 px | 0.059 px |
| `…003_0001_wfi18` | 93.8 px | 0.067 px |
| `…006_0001_wfi09` | 67.5 px | 0.059 px |
| `…007_0001_wfi07` | 35.7 px | 0.050 px |

With the TAN reference the median is 0.040 px and the worst 0.067 px, inside
the 0.1 px mesh tolerance: the mosaic is an undistorted TAN picture. With
the old reference it carried tile 1's distortion, extrapolated, up to 94 px
at the far tiles.

Two traps hit while measuring, both in the test, not DS9:
- An earlier version took the Jacobian from DS9 sky readouts ±10 px apart
  (printed to 1e-7°), which limits it to about 0.5 px at 5000 px. Use GWCS.
- The origin crosshair sits at DS9's canvas centre after `pan to 2044.5
  2044.5 image`, which is (−0.26, −0.55) px off tile 1's centre. Measure
  offsets from the origin's own sky position, or every point shows a
  constant ~0.65 px error.
- DS9 sky (read as `fk5`) vs GWCS sky (ICRS) differs by a constant 28.8 mas:
  the FK5/ICRS frame offset. Converted with astropy, DS9 matches GWCS to
  0.14 mas median, 0.23 mas max (print precision) at all 36 pixels.

- Mesh sizes drop: every tile needs 17 nodes/side against the TAN grid (mesh
  error ≤0.075 px, affine off by 13–18 px), against 17–33 against tile 1's
  pixels.
- `data wcs` at the 36 points: 22 return the tile's own value, the same 22
  in both modes; at the other 14 an earlier tile overlaps and wins (checked
  for D-2's set in §2.5).

**TAN-mode checks (2026-12-18, fixes in `9497b08b1`).** Run with
the 6-tile L2 f213 mosaic, each with `DS9_MOSAIC_TAN=0` as the control, and
`prefs precision 10 10 4 3 8 7 5 3 8` (the first two numbers are linear and
degree; the defaults of 8 and 7 hide sub-pixel differences).

- **`pan to … image` off tile 1.** Round trip `pan to x y image` → `pan
  image`: in TAN mode it was 0.008 px on tile 1 and drifted to 0.7 px 7000 px
  off it (the forward and inverse meshes extrapolate independently).
  *Fixed* (`tilewarp.h`/`.C`): beyond the inverse grid, `toData` inverts the
  forward mesh exactly (Newton); single-point `toData` gets a few Newton
  steps of polish. Now exact everywhere tested, same as the old reference.
  The render loop keeps the plain grid lookup.
- **Masks.** Two fixes:
  - `Frame::updateMaskMatrices` *permanently* set `maskSystem` to IMAGE when
    a mask had no WCS yet. Now a local, so a late WCS no longer loses the
    user's choice. (At the time ASDF masks got no WCS at all: `asdf.tcl`
    deliberately did not attach one, so it could not overwrite the image's,
    and an ASDF mask was placed by pixels. **Superseded by T-A (§1.6):** the
    WCS is now built in C++ on the mask's own image, so ASDF masks align by
    WCS like FITS ones - see "ASDF masks" below.)
  - Over a TAN-mode mosaic, a single-image mask gets placed on the TAN grid
    like a tile: footprint affine plus a warp, cached. Checked with a FITS
    SIP refit of wfi18 (gwcs `to_fits_sip`, order 5, matches GWCS to <1e-4
    px) as the mask: it gets exactly wfi18's tile warp (17 nodes, 0.0754 px,
    affine off by 17.75 px), and renders at wfi18's corner show the mask's
    border and grid on the tile's pixels. With the old reference, the mask
    is visibly rotated and ~15 px off.
  - Any other mask uses `Base::calcAlignRef` (below) instead of
    `calcAlignWCS`.
- **ASDF masks (checked 2026-12-19, after T-A).** With `mask system wcs`
  (the default is `physical`), an ASDF mask now aligns by its own WCS. On
  the synthetic 3-tile mosaic, a one-pixel mask (`mask mark range` on tile
  3's pixel (200,200), value 399800) from `asdf mask tile3.asdf` lands at
  -0.07, +0.02 mosaic px from that pixel - inside the 0.1 px warp
  tolerance, measured against tile 3 alone with the same mask. The same
  through `block to 2` and back. A whole ASDF mosaic as the mask (`mosaic
  mask wcs tileN.asdf`, each tile its own mask layer as for FITS) lines up
  the same way, also over a frame whose tile 1 is a different tile. With
  `mask system physical` the mask goes by pixel numbers (tile 1's frame)
  and was not near tile 3's pixel, as for FITS. Found on the way:
  - The "a tile has no WCS ... shown unaligned" warning fired on every
    FITS or TIFF `mosaic mask` load, since it asked `has wcs mosaic` of the
    frame's image. Now skipped for mask layers (`load.tcl`, `tiff.tcl`;
    ASDF already was). Uncommitted; `asdf.sh mask` 4/0, `mosaicwcs.sh` 32/0,
    `tiff.sh` 126/0 + 15/0, `photo.sh avm` pass.
  - Each mask load over XPA (`fits mask`, `mosaic mask wcs`) adds two mask
    layers, one of them empty; release 8.9.0 does the same. Not this
    branch's.
  - `xpa.html`/`samp.html` gave `mosaic wcs mask foo.fits` (and `wcs new`,
    and the same for `mosaicimage`), but the grammar
    (`mosaicwcsparser.tac`: `opts sys STRING_`) takes `mosaic mask wcs
    foo.fits`; the documented order was a parse error. For `iraf`/`wfpc2`
    the keyword comes first (`mosaic iraf mask foo.fits`). Predated the
    branch; docs fixed 2026-12-19 after trying every order over XPA.
- **RGB channels.** `FrameA::updateAlignmentMatrices` had the same
  permanent downgrade to IMAGE, so an ASDF RGB frame was never WCS aligned
  (mosaic or not). Fixed the same way. Channel alignment now uses
  `Base::calcAlignRef`: the affine from one channel's mosaic ref to the key
  channel's, fitted through the sky over a 7×7 sample, onto the key's TAN
  grid when it has one (falls back to `calcAlignWCS` when neither channel is
  on TAN). Test: red = wfi16_0001 + wfi18, green = wfi18 + wfi16_0001
  (different first tiles, so different TAN grids); 12 sky points set as the
  crosshair through each channel: red and green agree to ≤0.07 px. With the
  old reference they are up to 30 px apart.
- **`Base::wcsChanged`** now runs `alignWCS()` and `update(MATRIX)` for every
  frame, not just WCS mosaics, so masks, RGB channels and WCS alignment pick
  up a WCS that arrived after the load.
- **Frame lock `wcs`** (frame 1 the mosaic, frame 2 wfi09 alone, `tile
  yes`). Pan centres agree to 0.08 mas in TAN mode (0.3 px off with the old
  reference). The sky at ±300 canvas px differs between the frames by up to
  ~4″ in *both* modes: `wcs align` matches rotation/flip and zoom, not the
  ~7% anisotropic scale difference between wfi09's native pixels and the
  mosaic's grid. That is DS9's existing lock behaviour, not the mosaic. Pan
  centres off wfi09's own footprint are wfi09's polynomial extrapolated,
  also unchanged.
- **Panner.** Checked later, correct (§2.8). Zoom to fit, which uses each
  tile's footprint affine, frames the TAN mosaic correctly in the renders.

### 2.7 Knobs retired (2026-12-18)

`DS9_MOSAIC_WARP` and `DS9_MOSAIC_TAN` are gone; the env lookups in
`Context::mosaicWarpTol()`/`mosaicUseTan()` are removed. Decided against
preferences: the tolerance is fixed at **0.1 px** (measured meshes 0.05–0.07
px, render time within noise; the one undistorted mosaic it newly meshes,
ch4+mips24, was 0.21 px off with one affine, so meshing it is a gain), and
the TAN reference stays automatic (used only when tile 1 itself is
distorted; the tile-1-pixel alternative was worse in every check, up to
94 px). `mosaicWarpTol()` is kept as the single place to change it. The
negative controls recorded in §4.2 can no longer be rerun without a code
edit (return 0 from `mosaicWarpTol()` for warp off).

### 2.8 Panner in TAN mode (checked 2026-12-18, no change needed)

The panner image comes from the same `Frame::fillImage` (`Coord::PANNER`,
per-tile `pannerToData` plus the tile's warp, via `tilelocate.h`), and the
view box and compass are plain affine maps in ref coords, so they follow the
TAN grid with no special code. Checked on the 6-tile Roman L2 f213 mosaic and
the synthetic `Tests/mosaicwcs` tiles, capturing the panner with
`image create photo -format window -data $ds9(panner,canvas)`:
- Image: identical layout to the main frame rendered at the panner's zoom
  (~0.018) and centre. (A side-by-side with `zoom to fit` looks different
  only because the square panner and the wide frame crop differently —
  don't be misled by that comparison.) ch4+mips24 (no TAN) matches too.
- View box: after `pan to` wfi09's centre at zoom 1, the box sits on wfi09.
- Compass: display-up is PA 30.7° and display-left PA 119.4° from sky
  samples 100 px apart, both at tile 1 and at a tile ~7000 px away; the
  panner draws N 31° right of up and E 30° above left. Matches.
Not automated in `Tests/`: it needs a screen capture of the panner.

### 2.9 Coordinate grid in TAN mode (fixed 2026-12-18, `27a787709`)

`Grid2d` (`tksao/frame/grid2d.C`) built its AST plot as WIDGET ->
`fits->widgetToImage` -> tile 1's own WCS. On a D-2a TAN mosaic tile 1's
`widgetToImage` is only its footprint affine onto the TAN grid (its warp holds
the rest), and tile 1's WCS is its distorted GWCS, extrapolated over the other
tiles. So the grid was drawn in the wrong place: right at tile 1's centre,
off by up to ~30 screen px at zoom 1 (~3") elsewhere on the 6-tile Roman L2
f213 mosaic.

Fix: when `fits->mosaicOnTan()` and the grid's system is the mosaic's
(`Context::getMosaicSystem()`, new public getter), the plot goes WIDGET ->
ref (before `rgbToRef`) + .5 = TAN-grid FITS pixels -> `mosaicTanRef()`'s
TAN WCS (inverted back to base = pixels). That TAN WCS is exactly the sky
the tiles are placed on. Any other system (an alternate `wcsa`..., or
image/physical/...) keeps the old path; FITS and other non-TAN mosaics are
unchanged code-wise.

Checked on the Roman L2 f213 mosaic: point regions at the 0.05° grid's sky
crossings (regions go through the warp, already verified) against the drawn
crossings, 240 px views at zoom 1, grid lines found by RANSAC
(`scratchpad/grid/meas.py`).
- Before: 1.0–3.5 px near tile 1's centre, 6–30 px elsewhere.
- After: every on-data crossing at the same (0.2, 0.5) px offset, which is
  the marker's own rendering bias. Zoom-to-fit and a galactic grid with
  galactic markers also cross through every marker.
- Gotcha: a view entirely off the data draws no grid lines at all — tile 1
  loaded alone does the same, so it is ordinary DS9/AST behaviour. And the
  grid colour reverted to white between runs: white lines on the white
  off-data background look like missing lines. Set `grid grid color`.
`mosaicwcs.sh` 24/24 after the change. Not automated (needs image analysis).
Not done: `Grid25d` (3-D frames) uses `refToImage` the same way, but 3-D
frames don't honour warps at all (§2.5).

### 2.10 Regions and catalog symbols in TAN mode (checked 2026-12-18)

Method: on the 6-tile Roman L2 f213 mosaic, circle (10"), box (20"x10",
angle 30), ellipse (15"x6", angle 60), polygon and catalog circles (10") at
tile 1's centre and on wfi18 and wfi09, with red point regions at where each
outline, corner, axis end or vertex falls on the sky, computed independently
(exact spherical/gnomonic offsets; `scratchpad/reg/gen.py`). Distance from
each marker to the drawn outline at zoom 2 (`scratchpad/reg/meas.py`).

| Shape | Mosaic, all 3 tiles (max / median, ref px) | wfi18 alone |
|---|---|---|
| circle | 1.03 / 0.90 | 3.72 / 1.25 |
| box | 2.25 / 1.58 | 3.75 / 3.38 |
| ellipse | 1.68 / 1.21 | 1.35 / 0.97 |
| polygon | 1.03 / 0.90 | 1.68 / 0.90 |
| catalog circle | 1.25 / 0.75 | 3.36 / 1.25 |

- Positions (polygon vertices, centres) are exact: 0.9 px is the method's
  floor (marker and outline drawing). Results are identical on every tile.
- Box and ellipse were ~1 px above the floor because the TAN grid inherited
  tile 1's skew: its pixel axes meet at 91.36° at its centre (GWCS), and DS9
  draws shapes as if pixels were orthogonal. **Fixed (`9e6e768e6`):**
  `Base::mosaicTanRef` now builds square, orthogonal pixels — scale
  sqrt(|det J|), J's parity, +y along tile 1's +y so `getWCSRotation` still
  agrees. After: every shape on every tile at the floor (max 1.03, median
  0.56–0.65 px; box 0.90, ellipse 0.75 max); `fk5` listing byte-identical;
  grid crossings (§2.9) all at the 0.5 px marker offset; `mosaicwcs.sh`
  24/24.
- `fk5` save/load round trip exact to the printed digits.
- `image` export: each shape is written against the tile under its centre
  (`# tile n`), positions in that tile's pixels, correct. But lengths went
  through `Scale(refToImage)`, which keeps only the matrix diagonal, and
  angles were not rotated into the tile's frame: the wfi18 box listed 186.5 px
  wide (191.4 px when wfi18 is loaded alone), angle 0.5° different. Same
  code path as FITS mosaics.
- **FIXED 2026-12-19 (`409716248`).** A WCS-mosaic tile now converts IMAGE
  (PHYSICAL, DETECTOR, AMPLIFIER) lengths and angles through the sky, the way
  the tile alone would: length × (tile 1's `getWCSSize` / this tile's), angle
  + (tile 1's `getWCSRotation` − this tile's). New
  `FitsImage::wcsTileToImage()` (`fitsmap.C`) used by `mapLenFromRef/ToRef`;
  `Base::mapAngleFromRef/ToRef` and `listAngleFromRef` take the marker's tile
  (new trailing `FitsImage*` argument), passed by every ds9-format writer
  (box, ellipse, annuli, pandas, composite, text, vector), the Tcl angle
  getters in `frmarker.C`, and the ds9 parser's `angle`/`optangle` rules
  (`ds9parser.Y` → `ds9parser.C`, bison 2.3, no-op regen byte-identical
  first). Falls back to `refToImage` for a single image, an IRAF mosaic, a
  tile without a celestial WCS, or one whose orientation is not NORMAL.
  - A first attempt used `refToImage`'s row norms and nearest rotation. It
    round-tripped but did not match the tile alone (wfi18 box 186.56 px,
    359.94°), because the global affine is ~2.6 % anisotropic on wfi18 while
    DS9's own fk5→image conversion uses one isotropic scale and the WCS
    rotation. Matching the tile alone is the useful definition: an image-
    coordinate file then means the same thing on the mosaic and on the tile.
  - A second attempt multiplied by the block factor and doubled every
    length under `block to 2`: ref lengths are already tile 1's image
    lengths; blocking does not enter.
  - Checks: Roman L2 wfi18 (tile 4) lists circle 95.696833, box
    191.39367×95.696833 at 358.73644 — identical to wfi18 alone; that file
    loaded on wfi18 alone lists in fk5 as exactly the original 10", 20"×10"
    at 30°. Mosaic image → fk5 round trip exact (one angle 30.000001).
    FITS ch4+mips24: mips24 shapes identical to mips24 alone in image and
    physical, unblocked and `block to 2`. `fk5` listings byte-identical to
    before; drawn shapes unchanged (all at the measurement floor).
    Suites: `regions.sh` 124/0, `mosaicwcs.sh` 25/0, `mosaic.sh` 6/0,
    `mosaicimage.sh` 6/0, `backup.sh mosaic` and `mosaicimage` 2/0 each,
    `asdf.sh` 193/0 (+4/0, 3/0).
  - Committed as `409716248`. Automated 2026-12-19 in `Tests/mosaicwcs.sh`
    section `regions` (8 checks): circle, box, ellipse and bpanda on mips24
    in a ch4+mips24 FITS mosaic and on tile 3 of the synthetic TAN mosaic —
    image sizes/angles equal the tile alone (and under `block to 2`, to 4
    digits: blocking re-samples the tile's WCS size at the blocked centre,
    ~4e-5), image→fk5 round trip, and the tile's shapes loaded on the tile
    alone read as the fk5 region. With `wcsTileToImage` forced to 0 all 8
    fail. Needs arcsec-length precision 8 (`prefs precision ... 5 8 8`).
    Full `mosaicwcs.sh` 32/0.
- Side note: `xpaset ds9 catalog symbol units arcsec` failed to parse
  ("expecting ... CIRCLE ..., found arcsec"); set via
  `CatalogCmdSymbol units arcsec` instead. Not investigated.

### 2.11 Code review fixes (2026-12-19, `MOSAIC_CODE_REVIEW.md`)

Another agent reviewed the branch; its numbered findings were each checked
against the code before changing anything. All twelve held up.

| # | Finding | Done |
|---|---|---|
| 1 | a failed inverse mesh could reach the renderer half-built | `TileWarp::build()` returns NULL if the inverse cannot be built, and reports a status (`WARP_NONE/OK/APPROX/FAILED`) and the measured error; `invertPoint` rejects non-finite steps and unconverged points |
| 2 | resampled FITS save wrote tile 1's distorted WCS through its affine | on a TAN mosaic the header is the TAN grid (`mosaicTanRef`) through `rgbToRef`; see the AST bug below |
| 3 | an AVM-tagged TIFF mask replaced the science tile's WCS and tags | `TIFFLoadNative` skips `AVMLoadPhoto` for a mask layer |
| 4 | a tile with a different number of slices dereferenced NULL | `Context::loadMosaic` refuses it ("Mosaic tile has a different number of slices than the first tile"), the tiles already loaded stay; `loadFinishMosaic` NULL-guarded |
| 5 | AVM scaled later tiles' WCS by tile 1's size | `AVMTileSize` reads NAXIS1/2 of the tile just loaded |
| 6 | `refBoxToData`'s affine path bounded only two corners | all four, both paths |
| 7 | margins used `sqrt(det)`, short on anisotropic maps | `matrixMaxScale()` (largest singular value) in `refBoxToData` and `tilelocate.h` |
| 8 | `imageBBox` (zoom to fit, bounds) was affine-only | `FitsImage::boundFootprint()` samples a warped tile's edges (16 per edge) through the warp; `Base` and `FrameA` use it |
| 9 | backup matched only the literal `{mosaic wcs}` and numbered by `get fits count` | any `mosaic` mode but `mosaic image`, and `slice`, appends as the next free `$varname.N`; a fresh load clears stale tile records; restore walks `.2, .3, ...` until one is missing |
| 10 | photo/TIFF restore dropped `slice` | `BackupPhotoMode` keeps it for those two importers |
| 11 | cube warps ignore slice-dependent spatial WCS | **not fixed, documented**: each tile's warp is built at slice 1 and kept for every slice. Fine for every cube seen so far (spatial WCS independent of the higher axes); a coupled WCS would be placed as slice 1 throughout |
| 12 | `mosaicOnTan()` needed a second tile | now `tile 1 has a warp && WCS mosaic` |

From the design notes:
- **Placement quality is recorded per tile** (`FitsImage::placement()`:
  pending, reference, affine, warped, approx, fallback, plus the error in ref
  pixels). New `get wcs mosaic` (frame command; one `{kind error}` per tile,
  empty unless a WCS mosaic) — `parser.Y` rule only, `parser.C` regenerated
  with bison 2.3 after a byte-identical no-op regen. `MosaicWCSCheckPending`
  now also warns when a tile is `approx` or `fallback`.
- **Non-TAN path installs what was validated**: `calcAlignWarp` returns the
  footprint affine it measured, and that (not the centre-based
  `calcAlignWCS` result) is used when no mesh is needed. Expect existing FITS
  mosaics to move by < 0.1 px.
- **`wcsTileToImage` uses the mosaic's system** (`mosaic wcsa` etc.), not
  `Coord::WCS`.
- Not done: a `Context`-owned reference-projection object; sky in detector
  gaps still extrapolates the nearest tile (`mosaicWcsToRef`); region
  lengths/angles still use one scale and rotation per tile.

**AST bug found on the way (pre-existing, affects plain images too).** A TAN
WCS with a diagonal CD (no rotation), remapped by an *identity*
`MatrixMap` + `ShiftMap`, simplifies wrongly: the FITS-WCS header written
from it has `CDELT ~1e8` and `CRPIX` at the shift. Any north-up image saved
at zoom 1 (`saveimage fits`, i.e. `save fits resample`) got that header.
Reproduced standalone against `lib/libast.a`; a `UnitMap` or `WinMap` in
place of the identity `MatrixMap` is fine, as is any zoom other than 1.
Worked around in `wcsMatrixMap()` (`tksao/frame/wcsast.C`): an identity
linear part goes in as a `UnitMap`. Not reported upstream yet.

Checked: `mosaicwcs.sh` 32/0; synthetic mosaic `get wcs mosaic` →
`{warped 0.044} {warped 0.062} {warped 0.064}`, ch4+mips24 →
`{reference 0} {warped 0.014}`; a 3-plane FITS tile after a 2-D one is
refused and the first tile kept; the TAN resampled save at zoom 1 puts all
59 on-image expected points on their pixel or its neighbour (max 0.71 px,
half-pixel rounding), 15/15 exact at zoom 2; a plain north-up save at zoom 1
correct again.

### 2.4 Side bug found while reading

- **FIXED 2026-12-18 (`5150463f3`, built and tested).** `calcAlignWCS`, `base.C:813`:
  `if (fits1->hasWCSEqu(sys2))` decides
  whether to set **wcs2's** sky frame, so it should almost certainly be
  `fits2->hasWCSEqu(sys2)`. Harmless when both are celestial. Wrong when
  aligning a celestial image against a non-celestial one.

---

## 3. Plumbing per format

### 3.1 Common C++ (`tksao/frame`)

- [x] **DONE 2026-12-18 (`5150463f3`, built and tested on the Mac).** `Context::loadMosaic`
      had no `ASDF`/`XISF` next-slice cases, and `default:` left `next == NULL`
      for `->isValid()`. Added both cases (mirroring `Context::load`). Also
      NULL-guarded every switch-built `next`/`snext` in `context.C`: `load`,
      `loadExtCube`, `loadMosaic`, both loops in `loadMosaicImage`, and
      `loadMosaicWFPC2`. No reachable path hits those today (the grammar never
      sends a non-FITS type there), so this is defensive until §3.1's grammar
      work lands. No behaviour change for FITS.
- [x] **DONE.** New `Base::loadMosaic{Asdf,Xisf,Photo,Tiff}Cmd(type, sys, ...)` next to
      the FITS ones (`baseload.C:~636`), and `Frame::` overrides for the mask
      layer like `Frame::loadAsdfCmd` (`frameload.C:468`).
- [x] **DONE (`.Y` only, reused `MOSAIC_`/`wcsSystem`; no flex):**
      `load asdf mosaic <sys> <name> <file> <path> [layer]`, `load xisf mosaic
      <sys> <name> <file> <image> [layer]`, `load photo mosaic <sys> <var>
      <name>`, `load tiff mosaic <sys> <name> alloc <path> [layer]`. Was:
      Grammar: `loadAsdf`, `loadXisf`, `loadPhoto` and `loadTiff` in
      `parser.Y` (`:1949–1967`) have no `MOSAIC_` variant. This **needs
      bison and flex** (no new token if `MOSAIC_`/`WCS_` are reused, but
      `parser.C` still regenerates). Follow the no-op-regen procedure in
      `CLAUDE.md` and the old `TODO_ASDF.md` notes ("reverse-apply the 13-hunk
      flex skeleton churn"). If only `.Y` changes, use `/usr/bin/bison` 2.3 on
      the Mac, which reproduces `parser.C` byte-for-byte.
- [x] RGB frames: no override, so an RGB frame gets a per-channel mosaic
      through `Base`, as FITS mosaics do (grayscale XISF already falls back to
      `Base`). Colour sources are not split into channels. Was: `FrameRGB` overrides several load commands. Decide whether
      RGB mosaics of XISF/AVM are in scope (probably not in the first pass).

### 3.5 Step 4 as implemented (2026-12-18)

- **Dispatch by content, not a new option:** `LoadMosaicWCSFile` /
  `LoadMosaicWCSAlloc` (`mosaicwcs.tcl`) sniff the first bytes
  (`MosaicWCSFileType`: `#ASDF`, `XISF0100`, TIFF, PNG/JPEG/GIF, else FITS) and
  hand non-FITS tiles to their own loader with mode `{mosaic <sys>}`
  (`LoadMosaicWCSOther`). So `-mosaic wcs a.asdf b.asdf`, `xpaset -p ds9
  mosaic wcs f.xisf`, SAMP and the Open-as-mosaic dialog all work unchanged.
  ASDF/XISF `:<array>` selectors are honoured. XPA *data* (`cat f.asdf |
  xpaset ds9 mosaic wcs`) still goes the FITS socket route.
- `LoadMosaicMode`: `ProcessLoad`'s asdf/xisf branches pass only a mosaic
  mode (XISF's `{rgb cube}` mode is backup bookkeeping). `XisfLoadImage` and
  `AsdfLoadArray` gained a `mode` argument; photo/TIFF already passed theirs.
- After the WCS attach, photo/TIFF/ASDF call `MosaicWCSCheckPending`; ASDF's
  `has wcs wcs` probe is skipped in a mosaic (it reads tile 1).
- Tested: XISF `layer1_tan` + `layer1_tan_northup` mosaic identical (tile pixel
  and sky at 5 points) to the same mosaic of their FITS twins;
  `unknown_projection.xisf` → pending + warning. AVM `avm.png` + `avm.jpeg`
  aligned, identical after `block to 2`/`1`; `avmpos.png` → pending + warning.
  **Roman L3 f158 2×2 (x56y59, x56y60, x57y59, x57y60): exact** — tile-1 points
  unchanged by adding tiles, tile-1 x 5200 → x56y60 x 400, tile-1 y 6899 →
  x57y59 y 2099 (exact 4800 px steps), sky continuous across both seams. FITS
  `ch4`+`mips24` probe unchanged.
- ~~Still per-frame, not per-tile: ASDF tree cache / XISF file, AVM tags,
  backup of non-FITS mosaics.~~ Per tile since §3.6. Still: no view re-centre
  after a late (AVM) alignment.

### 3.2 XISF

- [x] Only plumbing (§3.1) plus Tcl: `LoadXisfFile` ignores `mode`, so route
      `mosaic wcs` through it (done, §3.5). The WCS is already in the header at load.
- [ ] (open) XISF distortion layer (`DistortionModel:*` thin-plate splines) is
      deliberately not applied (`xisf.C:~1554`), so mosaics will use the linear
      solution. Document it; consider later together with D-2.

### 3.3 ASDF

- [x] (done, §3.5) Tcl: `LoadAsdfFile {fn layer mode}` accepts `mode` and ignores it
      (`asdf.tcl:1391`). Pass `mosaic wcs <sys>` through to a new
      `loadParam(load,type)` path in `ProcessLoad` (`load.tcl`).
- [x] Timing: T-B (§1.5), then T-A (§1.6); the hard-coded `which 1` is gone.
- [x] Post-load bookkeeping per tile (§3.6).
- [x] Backup/restore of an ASDF mosaic (§3.6).
- [ ] (open) GWCS `bounding_box` is dropped by `yamlchan.c` (old TODO, known AST gap).
      For mosaics that means each tile's valid-pixel domain isn't enforced, which
      matters for overlap order and readout near reference-pixel borders.

### 3.4 Photo/TIFF + AVM

- [x] Plumbing (§3.1). `ImportPhotoFile {fn mode}` already takes a mode (§3.5).
- [x] Timing: T-B, plus the cards store that survives `resetWCS()` (§1.5).
- [x] `AVMStoreFrame` per tile, and AVM mosaic backup/restore (§3.6).
- [ ] (no action needed) AVM has no distortion terms (`Spatial.CDMatrix`/`Spatial.Rotation`,
      linear only), so §2 isn't an issue unless there are many tiles over a wide
      field.

---

### 3.6 Per-tile header and backup bookkeeping (2026-12-18, `881abe37e`)

All Tcl (`ds9/library`), no C++.

- **Stores keyed by tile.** The ASDF tree (`asdf(tree|file,<frame>,<id>)`),
  the XISF file behind the XML header (`xisf(file,<frame>,<id>)`) and the AVM
  tags (`avmframe(<frame>,<id>)`) are kept per tile. `id` is the tile's number
  as `get fits file name <id>` and the header menu count it: the tile's first
  slice, `LoadedTileWhich`; 1 for a plain frame.
- **Clearing.** `ProcessLoad` used to clear the ASDF tree and XISF file on
  every image load, mosaic tiles included, so the last tile won. Now it clears
  them (and the AVM tags, which it never cleared) only on a load that replaces
  the frame: anything but a `mosaic` tile, plus `mosaic image`, which does
  `unloadFits()` first. A `mosaic wcs` tile is appended
  (`Context::loadMosaic`), so earlier tiles keep theirs.
- **Header viewer.** `DisplayHeaderMenu` lists tiles as it always did for FITS
  mosaics, and `DisplayHeaderTile` sends each to its own viewer: the ASDF tree
  for an ASDF tile, else the FITS header (plus the XISF XML or AVM tags). A
  mosaic may mix formats. ASDF viewer windows are per tile
  (`.asdfhdr-<frame>-<id>`). `header <id>`, `header close <id>` and `header
  save <id> <file>` route the same way through `AsdfTreeIdFor`. On a plain
  ASDF frame any id still means its one tree, as before.
- **Backup/restore.** Tile load params were already saved per tile
  (`<frame>`, `<frame>.2`, …), but the restore script reloaded ASDF and XISF
  tiles with an empty mode, so each tile would replace the one before it. It
  now passes the tile's mosaic mode (`BackupMosaicMode`). Photo and native
  TIFF tiles are now restored through their importers (`ImportPhotoAlloc`,
  `TIFFLoadNative`), not `ProcessLoad` alone, so AVM is read again for every
  tile. `WCSBackup` restores only tile 1's WCS (as cards), so in a mosaic
  tiles 2+ would otherwise have come back with no WCS, and the AVM header tags
  were lost for every tile. Single PNG/JPEG/TIFF frames already kept their WCS
  through tile 1's cards; checked before and after.
- `Tests/asdf.sh` and `Tests/xisf.sh` probed `asdf(file,<frame>)` and
  `xisf(file,<frame>)` directly; updated to the `,1` element (3 lines,
  still uncommitted in the `Tests/` repo, next to the user's own edits).

**Checked** (29 checks, all passing):
- two L3 skycells as an ASDF mosaic:
  - each tile has its own tree;
  - `header save 1`/`2` write the right tree each;
  - `header 2` opens only tile 2's viewer, and `header close 2` closes it;
  - backup/restore gives back 2 tiles, aligned, with the same sky at the same
    pixel and both trees;
- a plain FITS load clears the trees;
- a FITS + ASDF mosaic routes tile 1 to FITS and tile 2 to ASDF;
- XISF mosaic: per-tile files and XML; restore keeps 2 aligned tiles, the
  same sky, and both files;
- AVM mosaic (PNG + JPEG + TIFF): per-tile tags; restore keeps 3 tiles, all
  aligned (`has wcs mosaic` = 1), the tags for all 3, and the same sky.

Not checked: the old build's restore of an AVM mosaic, to show tiles 2+
losing their WCS. That rests on reading `WCSBackup`.

### 3.7 Loading by content for single loads (2026-12-19)

The `mosaic wcs` sniffer is now `FileSniffType` (`ds9/library/open.tcl`;
`MosaicWCSFileType` wraps it, folding png/jpeg/gif into `photo`), and
`LoadFileAuto` dispatches on it. Used only where no format was named:
- **bare command-line names**: `file(type)` starts as `auto`; while it is,
  each bare name is sniffed for that one load (`CommandLineLoad`). Any
  type option (`-fits`, `-asdf`, ...) sets the type as before, and it
  sticks for later names, as before.
- **Finder open** (`MacOSOpenDocEvent`/`MacOSPrintDocEvent`).
- **drag and drop** of a file whose extension `LoadDrop` does not know
  (known extensions keep their mapping).
- **File > Open** (`OpenDialog fits`): a non-FITS pick goes to
  `LoadFileAuto` (format `auto`), skipping the HEALPix dialog. The FITS
  file-box filter also lists ASDF, XISF, TIFF, PNG, JPEG and GIF.
- **explicit FITS** (`LoadFitsFile`: `-fits`, `xpaset fits`, Open's FITS
  path): a file that sniffs as something else is refused with "this is
  ASDF data, not FITS; load it as asdf" instead of a FITS-reader error.

Non-files (`foo.fits[1]`, `-`, URLs) and anything unrecognised stay FITS;
a FITS name with a colon is not split (the `:<array>` split needs the part
before the colon to be a file). Gzipped ASDF/PNG still go to FITS and fail
as before. Not covered: BMP/PPM and other tkimg formats, ENVI, NRRD, raw
arrays (no magic) - they still need their option. SAMP and XPA loads name
their type, so they are unchanged.

The drop and Finder cases call `LoadDrop`/`MacOSOpenDocEvent` directly, so
they test the routing only: this macOS X11 build has no drag and drop
(XQuartz sends no drop events), so a real drop is untested here.

`Tests/autoload.sh` (18 checks): every type copied without an extension and
loaded as a bare name, a FITS name with a colon, `foo.fits[0]`, `-asdf`
still explicit, drops of four types, a Finder open, and the explicit-FITS
message. Docs: `command.html` (intro and `fits`), release notes.

## 4. Tests (`Tests/`: separate git repo, commit there separately)

- [x] Baseline first: D-0 numbers recorded (`utils/mosaic_align_probe/`); the
      existing `Tests/mosaic.sh` left alone, new suite is `mosaicwcs.sh`.
- [x] (done by GWCS truth instead of a catalog overlay, §2.5/§2.6; not in
      `Tests/`, the data is too big) Roman: 2–4 neighbouring detector `*_cal.asdf` from one exposure as a
      `mosaic wcs`. Check the seam with a star catalog overlay (each source
      should land on its star in *both* tiles in the overlap or gap region).
- [x] (done, §3.5: exact 4800 px steps) **Roman L3 skycells — the first ASDF mosaic test (do this before L2).**
      `/Users/glotfeltyk/DS9/Roman/MAST_2026-12-18T1437/ROMAN/product/`: 148
      `*_coadd.asdf` (43 GB), a 3×3 block of skycells `083m06x{56,57,58}y{59,60,61}`
      in f062/f106/f146/f158/f213, several visits each; data `[5000, 5000]`
      float32. WCS is `gwcs/fitswcs_imaging` (plain TAN, no distortion), so it
      goes through the FITS-cards path (now `asdfFitsWcsImagingCards` in C++). Measured
      2026-12-18 (lz4 blocks decoded by hand): **every cell shares one tangent
      point** — `crval` 83.076923077 −5.886842139, `cdelt` 1.527778e-05, `pc`
      identity — and only `crpix` differs, by exact multiples of 4800 (so 200 px
      overlap): x56y59 (−40700.5, −26300.5), y60 → crpix1 −45500.5, y61 →
      −50300.5; x57 → crpix2 −31100.5, x58 → −35900.5 (the name's `y` steps
      axis 1, `x` steps axis 2). Expected: neighbours placed exactly 4800 px
      apart with DS9's existing single-affine alignment, and the overlap strips
      matching pixel for pixel — an exact check of the T-B/step-4 plumbing with
      §2 out of the picture. Nine 5000² float32 tiles ≈ 0.9 GB per filter.
- [x] (done: `Tests/mosaicwcs/`, §4.2) Synthetic: the `Tests/asdf/make_gwcs_fixtures.py` family. Two tiles cut
      from one GWCS with a known polynomial, so expected seam error is
      computable.
- [x] (done, `mosaicwcs.sh xisf`) XISF: two `Tests/xisf` WCS fixtures offset on the sky.
- [x] (done, `mosaicwcs.sh avm`) AVM: two PNGs or JPEGs with AVM tags, then `block to 2` and back (this
      catches the §1.3 `resetWCS` issue).
- [ ] (partly) Regressions to keep: mask-layer loads must not touch the
      image's WCS (`asdf.sh` mask checks); wrong-grid arrays (`roman/amp33`)
      get no WCS (guard ported to C++, §1.6; no Roman fixture in `Tests/`); a
      tile whose WCS AST rejects gives a `Warning`, not a lost mosaic (`xisf`
      `unknown_projection` and `avmpos` pending checks; no ASDF case).

---

### 4.1 Mosaic suite plan (started 2026-12-18)

Existing `Tests/mosaic.sh` and `Tests/mosaicimage.sh` are the old FITS
suites — read them first and **add a new script (`mosaicwcs.sh`)** rather than
clobber them. Fixtures under `Tests/mosaicwcs/`, made by a generator run in the
`ds9asdf` conda env (`~/miniforge/envs/ds9asdf`, `python -I`); the generator
also writes the expected values to a text file so the test needs no Python.

Sections, each reusing a scratch harness from this session
(`/private/tmp/claude-503/s/387290792460/scratchpad`, may be wiped):
- FITS baseline: `data/ch4.nonan.fits` + `data/mips24.nonan.fits`; `mosaic/mosaicimage.fits`.
- XISF vs FITS twins: `xisf/wcs/layer1_tan{,_northup}` — same sky at same points.
- AVM: `photo/avm.{png,jpeg,tiff}`, `block to 2`/`1`, pending `avmpos.png` warns.
- T-B: WCS-stripped tile + `wcs replace` later matches the normal mosaic.
- Synthetic ASDF: two small tiles from one GWCS with a strong polynomial
  (TAN mode must trigger): `data wcs` equals single-tile values; pan-image
  round trip; positions vs precomputed TAN geometry (`an10g.py` logic);
  per-tile headers and `header save <n>`; backup/restore; RGB channels;
  SIP FITS mask (`mk_sipmask.py` logic) lands on its tile.
- Optional, if the Roman dir exists: L3 4800 px spacing; L2 TAN check.
- Gotchas: run ds9 from `Tests/`; `prefs precision 10 10 4 3 8 7 5 3 8`;
  `data wcs` w/h are degrees; `mask load` not `mask open`; canvas coords of a
  hidden frame need `tile yes`; guard against a second `DS9Test` instance.

### 4.2 `Tests/mosaicwcs.sh` as written (2026-12-18)

Fixtures in `Tests/mosaicwcs/` (generator, `expected.txt`, `README.md`): three
400² ASDF tiles from one GWCS with a cubic polynomial distortion (best single
affine off by up to 5.7 px), pixel value = `(tile-1)·N² + (y-1)·N + x` (kept
under 10⁶: DS9 prints values with `%g`, precision prefs don't apply).

Sections and checks (24, all pass; ~2 min):
- `blocks`: `tile1_blocks.asdf` (block-stored coefficients) reads exactly.
- `synth`: 3 trees; `has wcs mosaic`; **placement** — `data wcs` at 124 sky
  points reads exactly the expected pixel; **TAN geometry** — canvas offsets
  at zoom 1 match a pure TAN grid about tile 1's centre within 0.15 px (42
  probes); 4 `pan to … image` round trips (on and off tile 1); per-tile
  `header save`; `$asdf(file,…,3)`; plain load clears trees.
- `backup`: backup/restore keeps 3 aligned tiles, every 4th probe exact.
- `fits`: ch4+mips24 aligned; ch4 centre value matches single load.
- `xisf`: XISF mosaic sky = FITS-twin mosaic sky at 3 points; per-tile file.
- `avm`: png+jpeg aligned; tile 1 sky = single load, also after `block 2`/`1`;
  `avmpos.png` tile stays pending.

Negative controls (checked by hand): `DS9_MOSAIC_WARP=0` fails placement
(tile 2 4/38, tile 3 1/37) and geometry; `DS9_MOSAIC_TAN=0` fails only
geometry (max 40 px). Wired into `Tests/all.sh` after `backup.sh`.

**Found:** GWCS transform parameters stored as ndarray *blocks*
(`source: n`, asdf's default for the polynomial coefficient matrices) are
misread by DS9's ASDF/GWCS reader **with no warning** — a single tile came
out several px off its own GWCS. Inline arrays (Roman's layout) are fine. The
generator forces inline; fixing the reader is a separate item.

**Fixed 2026-12-18 (`2ec04a8c5`).** Cause: `AsdfResolveNdarrays` did decode
the blocks correctly, but `AsdfNest` wrote Tcl's double strings (`6e-05`,
`8e-08`). YAML 1.1 — which AST's parser follows — takes a float only with a
decimal point, so those were strings and AST used 0 for them, silently.
Confirmed by feeding variants of the resolved text through `wcs replace`:
flow vs block rows and the leftover `byteorder:` line made no difference;
adding `.0` to the mantissa made it match the inline file exactly. New
`AsdfYamlNum` (`ds9/library/asdf.tcl`) writes `6.0e-05`, and `.inf`/`-.inf`/
`.nan`. Regression fixture `Tests/mosaicwcs/tile1_blocks.asdf` (asdf's
default storage) and a `blocks` section in `mosaicwcs.sh`: all 49 tile-1
probes exact. Any real file with block-stored GWCS parameters whose decoded
values print in exponent form was affected, not only polynomials.

Not covered yet: RGB channel alignment and SIP mask placement (render-only;
were checked by eye on Roman L2), the panner, Roman data (too big for
`Tests/`; scratch harnesses only), frame lock.

## 5. Suggested order

1. ~~D-0 measurement script (FITS SIP + Roman), plus the `base.C:813` fix.~~
   Done.
2. ~~`Context::loadMosaic` NULL-deref fix and the next-slice cases.~~ Done.
3. ~~T-B deferred alignment plus the correct `which`, and the AVM cards store.~~
   Done (§1.5), with one `.Y`-only getter.
4. ~~Grammar plus Tcl plumbing for `mosaic wcs` on XISF → AVM → ASDF.~~ Done (§3.5).
5. ~~D-1 footprint fit.~~ Dropped (D-0).
6. ~~D-2 piecewise affine + D-2a TAN reference grid.~~ Done (§2.5, §2.6).
6b. ~~Per-tile header/backup bookkeeping.~~ Done (§3.6).
6c. ~~`Tests/mosaicwcs.sh`~~ Done (§4.2), committed in `Tests/`.
6e. ~~ASDF reader: GWCS transform arrays stored in blocks are misread.~~ Fixed (§4.2).
6d. ~~Retire `DS9_MOSAIC_WARP`/`DS9_MOSAIC_TAN`; pick default tolerance.~~ Done (§2.7).
6f. ~~Panner in TAN mode.~~ Checked, correct, no change (§2.8).
7. ~~T-A: move ASDF WCS extraction into C++.~~ Done (§1.6).
8. ~~Docs pass.~~ Done (`fa02b34f9`).
9. ~~Grid, region and catalog checks in TAN mode; square TAN pixels;
   image-coordinate regions per tile.~~ Done (§2.9, §2.10), regions
   automated in `mosaicwcs.sh regions`.

Nothing left in this order; see "Open" at the top for loose ends.
