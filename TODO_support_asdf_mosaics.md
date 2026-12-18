# TODO: WCS mosaics from ASDF, XISF and AVM-tagged bitmap images

**Goal.** Let `mosaic wcs` (multi-file, one tile per file) take ASDF, XISF and
photo/TIFF images that carry AVM WCS tags, as well as FITS. The case that
matters most is a Roman WFI exposure: 18 detector `*_cal.asdf` files, each with
a GWCS that includes a strongly non-linear polynomial distortion.

Written 2026-12-18 against `master` @ `b1e45c258`. The working docs from the
ASDF/XISF branches (`TODO_ASDF.md`, `TODO_XISF.md`, `WCS_TEST_PLAN.md`,
`ASDF_NATIVE_SUPPORT_DESIGN.md`) were removed in `38ccf9618`. Get them back with
`git show 38ccf9618^:TODO_ASDF.md` and so on. `PHASE3_WCS_HANDOFF.md`, still at the
repo root, explains why ASDF's WCS goes in through `wcs replace <which> <tempfile>`.

**Status 2026-12-18 (branch `mosaic_asdf_xisf_avm`, uncommitted):** §3.1
NULL-guard fix, §2.4 fix and **T-B (§1.4) are done, built and tested on the Mac**,
plus a `parseWCS` bug found while testing (§1.5). **§5 step 4 (`mosaic wcs` for
XISF, photo/TIFF+AVM, ASDF) is done too, tested on Roman L3 skycells (§3.5).**
Next: per-tile bookkeeping (§3.3/§3.4), then D-2 (§2).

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

Tested (scratch harness, not yet in `Tests/`): `ch4.nonan` + `mips24.nonan`
`mosaic wcs` vs. the same with tile 2, or tile 1, WCS-stripped then `wcs
replace`d: tile pixel and sky under 8 canvas points (4 per tile) identical to
all printed digits; `has wcs mosaic` 0 while pending, 1 after; `wcs reset 1` on
the stripped tile → pending again. AVM `photo/avm.png`: WCS exact after `block
to 2`/`block to 1` and after `wcs reset`. `Tests/photo.sh avm`: 20/20 pass.

**Still open from T-B:**
- ASDF/AVM loaders must call `MosaicWCSCheckPending` *after* attaching (they
  are skipped in `ProcessLoad`); do it with §5 step 4, when they get a mosaic
  mode. `asdf.tcl`'s post-attach `has wcs wcs` check reads `cfits` (tile 1),
  not the tile just loaded; in a mosaic it needs a per-tile probe.
- No re-centre after a late alignment: `loadDone` centres with the tile still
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

### 2.4 Side bug found while reading

- **FIXED 2026-12-18 (uncommitted, unbuilt).** `calcAlignWCS`, `base.C:813`:
  `if (fits1->hasWCSEqu(sys2))` decides
  whether to set **wcs2's** sky frame, so it should almost certainly be
  `fits2->hasWCSEqu(sys2)`. Harmless when both are celestial. Wrong when
  aligning a celestial image against a non-celestial one.

---

## 3. Plumbing per format

### 3.1 Common C++ (`tksao/frame`)

- [x] **DONE 2026-12-18 (uncommitted; passes a g++ `-fsyntax-only` on Linux,
      still needs a real build and test on the Mac).** `Context::loadMosaic`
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
- Still per-frame, not per-tile: ASDF tree cache / XISF file for the header
  viewer (last tile wins, and `ProcessLoad` clears them per tile), AVM tags,
  backup of non-FITS mosaics. No view re-centre after late alignment.

### 3.2 XISF

- [ ] Only plumbing (§3.1) plus Tcl: `LoadXisfFile` ignores `mode`, so route
      `mosaic wcs` through it. The WCS is already in the header at load.
- [ ] XISF distortion layer (`DistortionModel:*` thin-plate splines) is
      deliberately not applied (`xisf.C:~1554`), so mosaics will use the linear
      solution. Document it; consider later together with D-2.

### 3.3 ASDF

- [ ] Tcl: `LoadAsdfFile {fn layer mode}` accepts `mode` and ignores it
      (`asdf.tcl:1391`). Pass `mosaic wcs <sys>` through to a new
      `loadParam(load,type)` path in `ProcessLoad` (`load.tcl`).
- [ ] Timing: T-B now, T-A later (§1.4). Fix the hard-coded `which 1`.
- [ ] Post-load bookkeeping is per frame, not per tile: `AsdfSetTree`
      caches **one** YAML tree per frame for the header viewer, and `loadParam`
      backup keeps one file/path. Both need to be per tile (FITS mosaics
      already show per-tile headers; see how `DisplayHeader` picks the extension).
- [ ] Backup/restore: `backup.tcl` reloads ASDF from `loadParam(asdf,*)`, and
      a mosaic needs the list of tiles.
- [ ] GWCS `bounding_box` is dropped by `yamlchan.c` (old TODO, known AST gap).
      For mosaics that means each tile's valid-pixel domain isn't enforced, which
      matters for overlap order and readout near reference-pixel borders.

### 3.4 Photo/TIFF + AVM

- [ ] Plumbing (§3.1). `ImportPhotoFile {fn mode}` already takes a mode.
- [ ] Timing: T-B, plus the cards store that survives `resetWCS()` (§1.3, §1.4
      item 4).
- [ ] `AVMStoreFrame` keeps one set of tags per frame. Make it per tile for the
      header dialog.
- [ ] AVM has no distortion terms (`Spatial.CDMatrix`/`Spatial.Rotation`,
      linear only), so §2 isn't an issue unless there are many tiles over a wide
      field.

---

## 4. Tests (`Tests/`: separate git repo, commit there separately)

- [ ] Baseline first: `Tests/mosaic.sh` with a SIP FITS mosaic, and record D-0
      numbers before any change.
- [ ] Roman: 2–4 neighbouring detector `*_cal.asdf` from one exposure as a
      `mosaic wcs`. Check the seam with a star catalog overlay (each source
      should land on its star in *both* tiles in the overlap or gap region).
- [ ] **Roman L3 skycells — the first ASDF mosaic test (do this before L2).**
      `/Users/glotfeltyk/DS9/Roman/MAST_2026-12-18T1437/ROMAN/product/`: 148
      `*_coadd.asdf` (43 GB), a 3×3 block of skycells `083m06x{56,57,58}y{59,60,61}`
      in f062/f106/f146/f158/f213, several visits each; data `[5000, 5000]`
      float32. WCS is `gwcs/fitswcs_imaging` (plain TAN, no distortion), so it
      goes through `AsdfFitsWcsImagingCards` → `#ASDF-FITS-WCS`. Measured
      2026-12-18 (lz4 blocks decoded by hand): **every cell shares one tangent
      point** — `crval` 83.076923077 −5.886842139, `cdelt` 1.527778e-05, `pc`
      identity — and only `crpix` differs, by exact multiples of 4800 (so 200 px
      overlap): x56y59 (−40700.5, −26300.5), y60 → crpix1 −45500.5, y61 →
      −50300.5; x57 → crpix2 −31100.5, x58 → −35900.5 (the name's `y` steps
      axis 1, `x` steps axis 2). Expected: neighbours placed exactly 4800 px
      apart with DS9's existing single-affine alignment, and the overlap strips
      matching pixel for pixel — an exact check of the T-B/step-4 plumbing with
      §2 out of the picture. Nine 5000² float32 tiles ≈ 0.9 GB per filter.
- [ ] Synthetic: the `Tests/asdf/make_gwcs_fixtures.py` family. Two tiles cut
      from one GWCS with a known polynomial, so expected seam error is
      computable.
- [ ] XISF: two `Tests/xisf` WCS fixtures offset on the sky.
- [ ] AVM: two PNGs or JPEGs with AVM tags, then `block to 2` and back (this
      catches the §1.3 `resetWCS` issue).
- [ ] Regressions to keep: mask-layer loads must not touch the image's WCS;
      wrong-grid arrays (`roman/amp33`) get no WCS; a tile whose WCS AST
      rejects gives a `Warning`, not a lost mosaic.

---

## 5. Suggested order

1. ~~D-0 measurement script (FITS SIP + Roman), plus the `base.C:813` fix.~~
   Done (fix needs a build and test on the Mac).
2. ~~`Context::loadMosaic` NULL-deref fix and the next-slice cases.~~ Done
   (needs a Mac build).
3. ~~T-B deferred alignment plus the correct `which`, and the AVM cards store.~~
   Done (§1.5), with one `.Y`-only getter.
4. ~~Grammar plus Tcl plumbing for `mosaic wcs` on XISF → AVM → ASDF.~~ Done (§3.5).
5. ~~D-1 footprint fit.~~ Dropped (D-0).
6. D-2 piecewise affine + D-2a TAN reference grid. Prototype the
   `fillImage` per-cell loop first.
7. T-A: move ASDF WCS extraction into C++.
