# mosaic_align_probe — D-0 of `TODO_support_asdf_mosaics.md`

`measure_affine_alignment.py` measures how far DS9's per-tile affine mosaic
placement (`Base::calcAlignWCS`, `tksao/frame/base.C`) drifts from the exact WCS
mapping, and what the alternatives (one footprint-wide affine; k×k piecewise
affine) would give. See the script's docstring for the method. Raw output is in
`results/` (`.txt` tables, `.csv` for plotting).

Environment: Python 3.12, asdf 6.0, gwcs 1.0.4, astropy 8.0, plus `lz4` (L3
coadds use lz4 blocks). Python 3.10's pin set is too old for these files' tag
versions (`transform/*-1.4.0`, `gwcs/step-1.3.0`); everything silently becomes
raw dicts.

```
uv venv -p 3.12 rv12 && VIRTUAL_ENV=rv12 uv pip install asdf gwcs astropy numpy asdf-astropy lz4
rv12/bin/python measure_affine_alignment.py [--tanref] [--sip 5] ref.asdf tile2.asdf ...
```

## Results (2026-12-18, Roman L2 `_cal` from `~/DS9/Roman`)

Errors are |exact − affine| over a 129×129 grid covering each 4088² tile, edges
included, in reference pixels (L2: 0.109–0.110″/px). Max / RMS.

### Against tile 1's own pixel grid (what DS9 does today)

f213, reference `…001001002_0001_wfi16`:

| tile | in ref | **DS9 today** | footprint affine (D-1) | 4×4 cells | 8×8 cells | 16×16 cells |
|---|---|---|---|---|---|---|
| wfi16 dither 2 | 39% | **3.6 / 1.1** | 3.5 / 0.9 | 0.64 / 0.13 | 0.19 / 0.03 | 0.05 / 0.01 |
| wfi16 dither 3 | 7% | **20.5 / 5.9** | 16.5 / 5.4 | 2.45 / 0.54 | 0.69 / 0.15 | 0.18 / 0.04 |
| wfi18 | 3% | **27.4 / 5.8** | 22.8 / 4.9 | 3.24 / 0.43 | 0.93 / 0.12 | 0.25 / 0.03 |
| wfi09 | 0% | **33.8 / 10.9** | 30.8 / 9.7 | 3.30 / 0.82 | 0.93 / 0.22 | 0.24 / 0.06 |
| wfi07 | 11% | **16.5 / 5.3** | 9.9 / 3.0 | 2.95 / 0.49 | 0.89 / 0.13 | 0.24 / 0.04 |

f146 (program 01028), reference `wfi01`: same-exposure `wfi10` is
**33.4 / 9.4 px**. The same detector at the next visit (same pointing) is 0.008 px.

### Against an undistorted TAN grid at tile 1's centre (`--tanref`)

Each tile's **own** distortion, independent of tile 1:

| detector | DS9-style centre affine | footprint affine | 4×4 | 8×8 | 16×16 |
|---|---|---|---|---|---|
| wfi16 (f213) | 18.8 / 5.3 | 14.0 / 3.4 | 0.96 / 0.23 | 0.26 / 0.06 | 0.07 / 0.02 |
| wfi18 | 24.2 / 7.1 | 18.4 / 4.7 | 1.25 / 0.31 | 0.32 / 0.08 | 0.08 / 0.02 |
| wfi09 | 22.9 / 7.0 | 17.6 / 4.6 | 1.21 / 0.30 | 0.31 / 0.08 | 0.08 / 0.02 |
| wfi07 | 17.8 / 5.1 | 13.5 / 3.3 | 0.93 / 0.22 | 0.24 / 0.06 | 0.06 / 0.02 |
| wfi01 / wfi10 (f146) | 14.5 / 4.8 | 10.7 / 3.2 | 0.75 / 0.21 | 0.19 / 0.06 | 0.05 / 0.02 |

### FITS baseline (`--sip 5`)

Each GWCS refit as TAN-SIP order 5 (`to_fits_sip`, ≤0.01 px within the
detector) and run through astropy's SIP code. Against the TAN grid, the
numbers are **identical to the GWCS ones to 0.001 px**. Against tile 1's grid
they agree to about 10%. The gap is entirely in tiles that map outside tile 1's
footprint, where SIP and GWCS extrapolate differently (wfi18: 27.4 vs 27.5;
f146 wfi10: 33.4 vs 30.4).

### L3 coadds (control)

The four f213 coadds share skycell `083m06x57y60`, so they have the same TAN
grid and the error is 0. This says nothing about coadds from *different*
skycells. Add a pair when one is available.

## What it means

1. **Today's placement is off by 16–34 px (1.8″–3.7″) at tile edges** in a
   multi-detector Roman mosaic (RMS 5–11 px), and 3.6 px even between dithers of
   one detector.
2. **This is not ASDF-specific.** The same distortion written as FITS SIP gives
   the same error. FITS mosaics with real distortion are affected the same way.
3. **D-1 (footprint-wide affine) helps only 10–40%.** It isn't worth doing as
   a fix on its own.
4. **D-2 works.** 8×8 cells per 4088² detector → ≤0.93 px worst case; 16×16 →
   ≤0.25 px worst, ≤0.06 px RMS. Cell count should be chosen per tile from a
   tolerance, not fixed (wfi16 dither 2 already meets 0.2 px at 8×8).
5. **The mosaic reference should not be tile 1's pixel grid.** Other detectors
   land 0–11% inside tile 1's footprint, so their "exact" mapping is an
   extrapolation of tile 1's distortion polynomial. SIP and GWCS disagree there
   by up to 3 px, and AST has no bounding box to warn (`yamlchan.c` drops
   `bounding_box`). An undistorted TAN grid at tile 1's centre (as `--tanref`
   builds) is well defined everywhere and makes each tile's error depend only on
   its own distortion. Cost: tile 1 itself then gets drawn through cells too (it
   is 14–19 px from TAN), so frame-to-frame alignment against a non-mosaic frame
   needs the same treatment.

Caveat: the exact mapping here is Python `gwcs`/astropy, not DS9's AST. The old
`WCS_TEST_PLAN.md` A-3 showed AST's GWCS agrees with gwcs to ≤1.5e-3 px across a
detector, so the conclusions carry over. DS9's `astLinearApprox` over the ±10 px
box is emulated with a 5×5 least-squares fit, which is the same thing to well
under the errors reported.
