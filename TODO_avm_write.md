# TODO: write AVM tags into images made by `saveimage`

Status (2026-12-23), branch `avm_write`: **Part 1 done** (committed).
That is the frame command (`$frame get fits header resample`), the canvas
shift (`AVMSaveImageWCS`) and cards→AVM (`AVMFromWCS`), the last two in
`ds9/library/avmwrite.tcl`. **Part 2 done** (uncommitted): XMP packet
(`AVMXMPPacket`, committed), embedding into PNG/JPEG/GIF (`AVMEmbed*`),
TIFF through a tkimg patch, and the `saveimage` hook, all committed.
Regression checks: `Tests/photo.sh avmwrite` (below), passing on X11
and on an Aqua build on a 2x display (open item 2). Fade mode gets no AVM
(open item 3).
Reviewed 2026-12-23 against the code: references check out; review
points folded in below (encoding, LONPOLE, `Spatial.FITSheader`,
canvas-coord assumption, open items 6–7).

DS9 already *reads* AVM (Astronomy Visualization Metadata) from PNG, JPEG,
GIF and TIFF (`ds9/library/avm.tcl`, PR #434, then the mosaic work in
#508). This is the write half: when `saveimage png|jpeg|gif|tiff` saves a
frame that has a celestial WCS, embed an XMP packet with AVM `Spatial.*`
tags that describe the *saved* pixels, so the PNG/JPEG opens with the
right WCS in DS9, pyavm/astropy, WorldWide Telescope, etc.

Spec: https://noirlab.edu/public/media/archives/techdocs/pdf/techdoc114.pdf

## Decisions (2026-12-22, user)

- **No preference/option.** If the saved view has a usable WCS, write it.
  No `saveimage ... -avm` flag, no prefs entry, no dialog change.
- **Tile mode: omit the WCS.** One WCS can't describe a canvas with several
  frames on it. Same for any display mode that isn't one frame on screen
  (see "When to write" below).
- **Skip tcllib.** Its `png`/`jpeg`/`tiff` modules aren't shipped and don't
  fit (see "Why not tcllib"); the PNG, JPEG and GIF writers are short
  enough to own.
- **TIFF: still open, probably a tkimg patch** (see "TIFF").

## What `saveimage` captures

`SaveImagePhoto` (`ds9/library/saveimage.tcl:140`) grabs the whole Tk
canvas: `image create photo -format window -data $ds9(canvas)`, then writes
it with Tk's png, DS9's `GIFWritePhoto` (`util.tcl:1766`), or tkimg's
jpeg/tiff. The canvas holds more than the frame — colorbar
(`colorbar.tcl`), graphs (`graph.tcl`, `create window`), and in tile mode
every frame. So the WCS must be of the **canvas** pixel grid, i.e. the
frame's widget WCS shifted by where the frame sits on the canvas.

## Part 1 — the WCS of the saved pixels

### Reuse `save fits resample`

`FrameBase::saveFitsResampleKeyword` (`tksao/frame/frsave.C:385`) already
does the hard part: it copies the image's AST FrameSet, remaps its base
frame through `imageToRef * refToWidget * cc` (zoom, rotate, pan, flip,
plus the Y flip to FITS order) and writes it out as FITS-WCS cards. It
already handles WCS mosaics on a TAN reference (`mosaicOnTan`) and
HEALPix windows, and falls back from the native encoding to `FITS-WCS`.

**Done (2026-12-23).** The AST part is now
`FrameBase::saveFitsResampleWCS(FitsHead&, const char* encode)`
(`frsave.C`); `saveFitsResampleKeyword` calls it with `NULL` (native
encoding, FITS-WCS fallback — unchanged). The new command

```
$frame get fits header resample
```

(`parser.Y`, reusing the `RESAMPLE_` token, so no lexer change;
`FrameBase::getFitsHeaderResampleCmd`, `frcommand.C`) forces `FITS-WCS`,
writes the sky in the **image's own system** (open item 6, below), and
returns SIMPLE/BITPIX/NAXIS1-2 (= widget size) plus the WCS cards, one
80-char card per line, or **empty** if there's no WCS or AST can't write
FITS-WCS. `Base` has an empty default, so 3D frames return empty; RGB
returns the current channel's WCS. Checked over XPA: on `data/i.fits`
(plain, and zoom 2/rotate 30/orient x) the cards are identical to
`save fits resample`'s.

What it returns, measured — the cards→AVM step must handle all of it:

- **PC+CDELT, not CD.** Build CD as `CDELTi * PCi_j`.
- **Latitude axis first.** `wcs/tnx.fits`, `wcs/tpv.fits`,
  `wcs2/South_galactic.fits`, `rgb/rgbimage.fits` come out with
  `CTYPE1='DEC--…'`: AST swaps axes rather than write a ~90° PC. AVM
  assumes axis 1 = longitude, so swap CRVAL and the CD *rows* (keep the
  pixel columns) when CTYPE1 is the latitude.
- **SIP survives** as `RA---TAN-SIP` + `A_/B_/AP_/BP_` cards.
- **TNX/TPV become `-TAN` plus `QVi_j`** (AST's TPN polynomial), not
  `PVi_j`, so the distortion check must look for `QV` too.
- `MJD-OBS`/`DATE-OBS` and `WCSAXES` are present; ignore them.
- **Ecliptic `EQUINOX` was written as an MJD** (`51544.5` for J2000), and
  an ecliptic header's EQUINOX was ignored on read. This was an AST bug,
  fixed upstream in 145eae2ab
  ([Starlink/ast#95](https://github.com/Starlink/ast/pull/95), merged
  2026-10-22, in v9.6.0), with no open issue. **Backported 2026-12-23**
  into `ast/src/fitschan.c` (code hunks only, plus a history entry) and
  recorded in Manifest note 16; drop it on moving to AST ≥ 9.6.0. Checked:
  J2000 and B1950 ecliptic headers now write `EQUINOX = 2000.0`/`1950.0`,
  and the B1950 one reads ~0.57° away from the J2000 one (it read
  identically before).

Grammar: `tksao/frame/parser.Y` (bison only; see CLAUDE.md on running
`bison` directly so `lex.C` isn't churned). Plumb nothing into `ds9/` beyond
the call from Tcl.

Check: the cards must describe the frame's widget size
(`options->width/height`), and be empty when there's no WCS
(`!currentContext->fits->ast_`).

**Make the encoding a parameter; AVM forces `FITS-WCS`.** Today the
function writes in the image's *native* encoding (`fits->encoding_`) and
only falls back to `FITS-WCS` if `astWrite` fails (`frsave.C` ~446–500).
For a DSS plate, or an image loaded as FITS-IRAF/FITS-PC/FITS-AIPS, the
cards would come back in that dialect and the CD/PC+CDELT reading below
couldn't parse them. So the helper takes the encoding: `save fits
resample` passes the native one (unchanged behaviour), the AVM command
passes `FITS-WCS`. That also makes "AST couldn't write FITS-WCS → skip"
(below) a clean test instead of sometimes getting another dialect back.

**Get the cards at grab time.** Call the command inside `SaveImagePhoto`,
next to the `image create photo -format window` (after `RealizeDS9` and
the 3D sync in `SaveImage`), so pan/zoom can't change between the WCS and
the pixels.

### Shift to canvas pixels

**Done (2026-12-23):** `AVMSaveImageWCS ph` in `ds9/library/avmwrite.tcl`
(new file; `ds9/make.include` picks up `library/*.tcl` by glob, so no
wiring). Given the photo just grabbed from the canvas, it returns the
canvas WCS as a dict of FITS keyword → value (strings unquoted, NAXIS1/2 =
photo size), or `{}` with a `debug(tcl,avm)` message. Helpers:
`AVMSaveImageOneFrame`, `AVMParseCards`. **Not called from `saveimage`
yet**; Part 2 will call it in `SaveImagePhoto` right after the grab, with no
event processing in between, because blink switches frames from an
`after` event and `MacOSPhotoFix` runs `update` before the grab.

Verified two ways (ds9 X11 build, scratch scripts not in `Tests/` yet):
- **Against DS9's own coordinates:** at 9 canvas points per layout, the
  shifted header (astropy) gives DS9's `get coordinates canvas x y` sky to
  0.000 px. The layouts were: default; zoom 2/rotate 30/orient x/panned;
  colorbar left/top/right/off; both graphs; colorbar left + vertical graph
  + zoom 0.5/rotate 45; a Galactic image; tile with 1 frame; blink. Tile
  with 2 frames gives `{}`. DS9's canvas convention is that integer canvas
  `x` is the *centre* of photo column `x` (0-based), i.e. FITS
  `X = x+1`, `Y = H-y`. (DS9 answers `0 0` for points off the image.)
- **Against rendered pixels:** an image with one hot pixel, grabbed, and
  the bright spot's centroid run through the header, compared with the hot
  pixel's own sky position. Unrotated at zoom 1, 3 and 5 the error is
  0.000 px. At even zoom (2, 4) it is exactly ½ screen px per axis: the
  source pixel's block is centred between screen pixels. Rotated, it is
  ≤ 0.44 px, from nearest-neighbour rounding. So the rendered image is
  within one screen pixel everywhere.

How it works, and the notes it was built from:

- frame item's canvas position: `$ds9(canvas) coords $current(frame)` plus
  its `-anchor`/`-width`/`-height` (see `LayoutFrames`,
  `layout.tcl:742`). In single mode with no colorbar/graph the offset is 0.
- canvas size for `Spatial.ReferenceDimension`: the grabbed photo's
  `image width`/`image height` (use the photo, not the canvas config, so the
  number matches the file).
- FITS Y runs bottom-up: CRPIX2 shifts by the distance from the frame's
  *bottom* edge to the canvas bottom, not the top offset.
- **HiDPI / macOS:** check whether the window grab is in device pixels
  (2x on Retina) after `MacOSPhotoFix` (`util.tcl:1724`). If the photo is
  larger than the canvas, scale CRPIX about the pixel edge
  (`(crpix-.5)*s+.5`) and divide the CD matrix by `s`, the same way
  `AVMToWCS` rescales on read.
- **Canvas coords = window pixels** only because the canvas has
  `-highlightthickness 0` (`layout.tcl:168`), default `-borderwidth 0`,
  and no scrolling. Assert it (`$ds9(canvas) canvasx 0` / `canvasy 0` are
  0, border+highlight are 0) and skip AVM otherwise, so a later layout
  change fails loudly instead of shifting CRPIX by a few pixels.
- Half-pixel convention: `cc` in `saveFitsResampleKeyword` has an X-only
  `Translate(1,0)` ahead of `FlipY()`. `save fits resample` presumably gets
  this right, but the canvas shift adds its own; the round-trip test
  (corner pixels included) is what proves it.

### Cards → AVM tags (inverse of `AVMToWCS`, `avm.tcl` ~line 700)

**Done (2026-12-23):** `AVMFromWCS cards` in `avmwrite.tcl` takes the
dict from `AVMSaveImageWCS` and returns a dict of AVM tag → value (vector
tags as Tcl lists), or `{}` with a `debug(tcl,avm)` reason. It writes
CoordinateFrame, Equinox (FK4/FK5/ECL only: exactly `J2000` or `B1950`,
else the bare number. pyavm takes those or a number, and raises on e.g.
`J2000.0`; our reader takes all three), CoordsystemProjection, ReferenceValue,
ReferencePixel, ReferenceDimension, CDMatrix (always), Scale and Rotation,
and `Quality=Full`. `MetadataVersion` belongs to the packet (Part 2).

- **Axes:** latitude-first headers are swapped back to lon first (CRVAL
  and the CD *rows*; CRPIX stays).
- **CD:** from CD, or PC·CDELT. Scale/Rotation use CROTA2 form:
  `Scale[0] < 0` when det(CD) < 0 (the usual east-left sky), and is positive
  for a mirrored view. That is why CDMatrix is always written, since our reader
  forces east-left from Scale alone.
- **No AVM** (each with a debug reason):
  - not a celestial pair, or a CTYPE with more than the 3-letter
    projection (`-SIP`)
  - SIP/`A_`/`B_`/`AP_`/`BP_`, `QV`/`PS` cards, any `PV` on the latitude
    axis, `PV<lon>_0..2`
  - LONPOLE (or `PV<lon>_3`) more than 1/100 pixel from its default (0 if
    CRVAL(lat) ≥ θ0, else 180; θ0 = 90 zenithal, 0 otherwise)
  - non-zenithal LATPOLE/`PV<lon>_4` ≠ 90
  - RADESYS other than ICRS/FK5/FK4; CUNIT not `deg`
  - **a projection outside AVM's list TAN SIN ARC AIT CAR CEA.** pyavm
    0.9.10 enforces this as a controlled vocabulary (`cv.py`). The spec PDF
    itself couldn't be fetched (NOIRLab returned an empty 202,
    virtualastronomy.org a 502). Our reader accepts any 3 letters, so ZEA,
    XPH etc. would round-trip in DS9; they are skipped so that other readers
    don't reject the packet.

**Checked** (scratch scripts, not yet in `Tests/`):
- In `tclsh` on synthetic headers: SIP, QV, LONPOLE=118.9, linear and empty
  give `{}`; DEC-first, Galactic CAR with LONPOLE=360, FK4 (`B1950.0`)
  and ecliptic convert; TAN/SIN/ARC/AIT/CAR/CEA give AVM; ZEA/XPH don't.
- In ds9, grab → `AVMSaveImageWCS` → `AVMFromWCS` → back through our reader
  `AVMToWCS`, compared with astropy on a 9×9 grid over the whole canvas:
  **≤ 2e-9 px**. The cases covered ICRS/FK5/FK4/GAL/ECL; TAN/CAR (and,
  before the projection rule, ZEA/XPH); zoom 0.5–2, rotation 30/45/200,
  orient x/y/xy, colorbar left/top; a latitude-first RGB image; and a
  Galactic image shown under `wcs sky fk5`. TNX, TPV, SIP and ZPN (PV1_1)
  give no AVM. (astropy's `pixel_to_skycoord` gets latitude-first headers
  wrong; the check reorders by `wcs.lng`/`wcs.lat` itself.)
- **pyavm 0.9.10** (installed in `ds9asdf`, 2026-12-23) on the tags from
  13 ds9 views: it accepts every tag (it validates on assignment). Its
  `to_wcs()` gives the canvas WCS to **≤ 3e-9 px**, both directly and after
  its own `to_xml()`/`from_xml()`.
  - **Mirrored views need CDMatrix.** With CDMatrix removed, pyavm (like
    our reader) rebuilds from Scale/Rotation with east-left forced. That is
    exact for east-left views, but ~750 px off for mirrored ones. `i.fits`
    is mirrored in its default view, as are FK4/ecliptic copies of it and
    `orient x` views. CDMatrix is deprecated since AVM 1.1, so a reader that
    ignores it will show a mirrored view's WCS flipped. **Decided
    (2026-12-23, user): keep writing AVM for mirrored views.** It is right in
    DS9, pyavm and any reader that honours CDMatrix.
  - A skewed CD (e.g. `wcs2/a68.fits`) is ~0.26 px off through Scale/Rotation
    alone, which can't express skew. CDMatrix carries it exactly.
  - For ICRS and Galactic, pyavm warns "Spatial.Equinox is not present,
    assuming 2000". This is harmless and correct (no equinox applies).
  - pyavm's `to_wcs(use_full_header=True)` reads `Spatial.FITSheader`, so
    the distorted-WCS option (full cards there) would work for pyavm too.
- Still to do with real files (Part 2): `AVM.from_image` on PNG/JPEG
  written by DS9.

Original notes:

Read back CTYPEn, CRVALn, CRPIXn, CDi_j (or PCi_j·CDELTi, or CDELT+CROTA2),
RADESYS, EQUINOX from the cards and emit:

| AVM tag | From |
|---|---|
| `Spatial.CoordinateFrame` | `RA--`/`DEC-` + RADESYS → ICRS/FK5/FK4; GLON→GAL, SLON→SGAL, ELON→ECL |
| `Spatial.Equinox` | EQUINOX (FK4/FK5/ECL only) |
| `Spatial.CoordsystemProjection` | the 3 letters after `-` in CTYPE |
| `Spatial.ReferenceValue` | CRVAL1, CRVAL2 |
| `Spatial.ReferencePixel` | CRPIX1, CRPIX2 after the canvas shift |
| `Spatial.ReferenceDimension` | photo width, height |
| `Spatial.CDMatrix` | CD1_1, CD1_2, CD2_1, CD2_2 — **always write** |
| `Spatial.Scale`, `Spatial.Rotation` | derived from CD (for readers that ignore CDMatrix) |
| `Spatial.Quality` | `Full` |
| `MetadataVersion` | `1.2` |

Always write CDMatrix: our reader (and pyavm) prefers it, and our reader
forces east-left parity when it only has `Scale`, so a flipped (`orient x`)
view described by Scale/Rotation alone would read back mirrored. For
Scale/Rotation follow the pyavm decomposition (sign of the determinant →
parity; rotation from the CD columns).

A WCS whose CTYPEs aren't a celestial pair (linear, spectral, a 3D frame's
view) → write nothing.

### When to write (else: write the file with no XMP, no error)

- Exactly one frame on the canvas (`AVMSaveImageOneFrame`): `single`,
  `blink`, or `tile` with one active frame and no span. Not `fade` (user
  decision, 2026-12-23: a grab there may blend two frames, and it is no
  view to tag even when their WCSs agree). Tile then
  uses `LayoutFrameOne` too, so it is the same layout. Never `tile` with
  more frames, and never `reveal`.
- The current frame has a celestial WCS.
- Frame type is not `3d` (the view is a projection of a cube; no celestial
  mapping). RGB: use the current channel's WCS — the same one shown.
- The cards came out as plain FITS-WCS with no distortion. AVM can only say
  "linear pixel → 3-letter projection". If the cards carry SIP
  (`-SIP` suffix, `A_ORDER`), TPV/TNX/ZPX, `PVi_j` beyond the projection's
  own, a non-default `LONPOLE`/`LATPOLE` (AVM has no field for the native
  pole, so e.g. CAR/CEA/AIT with the reference off the native origin would
  read back rotated), or AST couldn't write FITS-WCS at all (GWCS/ASDF, HEALPix that
  didn't simplify, etc.): **open** — either skip, or get AST to fit a TAN
  approximation (FitsChan `FitsTol`, `astWrite` with `FITS-WCS` will
  linearise within tolerance) and write it with `Spatial.Quality=Position`.
  Our own reader ignores Position, so that only helps other tools. Default
  to skip for the first cut.
  Third option: also put the full FITS-WCS cards (SIP etc.) in
  `Spatial.FITSheader` — `avm.tcl` already parses that tag — and have our
  reader prefer it, so DS9 round-trips exactly while other tools get the
  TAN approximation.

## Part 2 — embedding the XMP

Tk 9's `-metadata` only writes `DPI`/`aspect` for PNG (`tkImgPNG.c`) and
`comment` for GIF; tkimg's jpeg/tiff only resolution. So PNG/JPEG/GIF are
post-processed after `$ph write`; TIFF goes through tkimg (below). Keep the
writers next to the readers in `avm.tcl` (or a new `avmwrite.tcl`, added to
the `ds9/library` file lists), one proc per format, each the mirror of its
`AVMExtractXMP*` reader.

Write in place via a temp file in the same dir + `file rename -force`, as
`GIFWritePhoto` already does, so a failed insert never leaves a truncated
image. Insertion failure → keep the image without AVM, `debug(tcl,avm)`
message, no user error.

- **PNG** — `iTXt` chunk, keyword `XML:com.adobe.xmp`, compression flag 0,
  empty language and translated keyword, UTF-8 packet. Insert right
  after `IHDR` (simplest, and valid; any spot before `IDAT` works). CRC over type+data with Tcl 9's built-in `zlib crc32`.
  ~25 lines.
- **JPEG** — APP1 (`FFE1`) segment: `http://ns.adobe.com/xap/1.0/\0` +
  packet; the segment length ≤ 65533 includes the 29-byte namespace, so
  the packet ≤ 65504 bytes (an AVM packet is a few KB; skip if larger
  rather than writing ExtendedXMP). Insert after SOI and any APP0
  (JFIF) segment. ~20 lines.
- **GIF** — application extension `21 FF 0B "XMP DataXMP"`, raw packet, then
  the 258-byte "magic trailer" (`01 FF FE … 01 00 00`) that makes the raw
  bytes parse as sub-blocks; insert before the trailer byte `3B`. Hook into
  `GIFWritePhoto` before its rename. Our reader
  (`AVMExtractXMPGIF`) already handles this layout.
- **TIFF** — see below.

**Done (2026-12-23).** In `avmwrite.tcl`:
- `AVMSaveImagePacket ph` → UTF-8 packet bytes or `{}` (all of Part 1 +
  the packet, inside `catch`; a failure is a debug message, no AVM).
- `AVMEmbedFile fn format packet` reads the written file, inserts, writes
  a temp file in the same dir, copies the permissions, `file rename
  -force`. Any failure leaves the file as written.
- `AVMEmbedPNG` (iTXt after IHDR), `AVMEmbedJPEG` (APP1 after SOI and any
  APP0; errors if the packet > 65504 bytes), `AVMEmbedGIF` (extension +
  magic trailer before `3B`; upgrades a `GIF87a` header to `GIF89a`).

`SaveImagePhoto` (`saveimage.tcl`) computes the packet right after the
grab, before `HiPSDeepStatusResume`/`TileCanvasResume`, then embeds per
format after the write; TIFF passes `-metadata [dict create XMP $packet]`.

**Checked** (scratch `svrun.sh`/`svcheck.py`; real `saveimage` over XPA,
each case saved twice, with AVM and with it switched off):
- i.fits (fit; zoom 2 + rotate 30 + orient x), GLON-CAR, FK4/B1950,
  ecliptic, FK5 CAR, × png/jpeg/gif/tiff: our reader (`AVMRead` +
  `AVMToWCS`) and pyavm `AVM.from_image` both give back the canvas WCS to
  ≤ 2e-10 px over the image.
- SIP, tile with 2 frames, cleared frame: no XMP in any format; pyavm
  finds none.
- Decoded pixels (Pillow) identical with and without AVM, every case and
  format. Pillow verifies the PNG chunk CRCs on load; macOS `sips` opens
  all four. TIFF tag 700 is type BYTE, count 1527. pngcheck / jpeginfo /
  tiffinfo aren't installed here.
- tclsh: GIF87a input → GIF89a and extracts; JPEG with no APP0 extracts;
  a 65505-byte packet is refused, 65504 accepted; a failed embed leaves
  the file byte-identical and no temp file.

Pre-existing, not ours: `saveimage gif` files are mode 0600, because
`GIFWritePhoto` writes through `file tempfile` and renames. Our embed
keeps whatever mode the file has.

### XMP packet

**Done (2026-12-23):** `AVMXMPPacket tags` in `avmwrite.tcl` returns the
packet as a Tcl string. The format writers must encode it as UTF-8, so the
`begin` BOM becomes `EF BB BF`. The layout is pyavm's `to_xmp`: the xpacket
PI, `x:xmpmeta` / `rdf:RDF` / one `rdf:Description rdf:about=""` with
`xmlns:avm="http://www.communicatingastronomy.org/avm/1.0/"`, then
`avm:MetadataVersion` `1.2` and one `avm:` element per tag.
- The vector tags (ReferenceValue, ReferencePixel, ReferenceDimension,
  CDMatrix, Scale) are named explicitly and written as `rdf:Seq` of
  `rdf:li`; everything else is a plain element. Values are XML-escaped.
- Numbers use Tcl's default double format (shortest exact round-trip).
- There is no padding, though the packet is marked `end="w"`. pyavm doesn't
  pad either.
- pyavm's own `to_xml` stamps MetadataVersion 1.1; we write 1.2, which is
  what the values follow.

**Checked:**
- `xmllint --noout` on 10 packets from real views: all well-formed.
- pyavm `AVM.from_xml`, on the full packet and on the bare `x:xmpmeta`:
  every field reads back with no warnings for FK5.
- Full chain in ds9 (grab → `AVMSaveImageWCS` → `AVMFromWCS` →
  `AVMXMPPacket`), then read back by both `AVMParseXMP` + `AVMToWCS` and
  pyavm's `to_wcs()`, compared with the canvas WCS: **≤ 2e-9 px** for
  `i.fits` (plain, zoom 2/rotate 30/orient x, zoom 0.5/rotate 200),
  Galactic CAR, FK5 CAR, a latitude-first RGB image, m51hst, FK4 and both
  ecliptic. A SIP image gives no packet.

Not in the first cut: movies. `movie.tcl` (~696, ~734) grabs the canvas
itself rather than through `SaveImagePhoto`, so movie frames get no AVM;
deliberate, not an oversight.

Not in the first cut: carrying over descriptive tags (Title, Creator,
Credit, …) when the loaded image was itself AVM-tagged.
`AVMStoreFrame` keeps them per frame, so it'd be cheap later.

## TIFF

**Done (2026-12-23): tkimg patch.** `CommonWrite` in `tkimg/tiff/tiff.c`
reads key `XMP` from the `-metadata` dict as bytes
(`Tcl_GetBytesFromObj`) and sets `TIFFTAG_XMLPACKET`. File and
InlineData writes share `CommonWrite`; only the file path is exercised.
Recorded in `Manifest.md` note 4. Rebuild: `make -C tkimg/tiff install`
then `make ds9clean ds9`.

Plan as written:

tkimg's writer already receives the `-metadata` dict:
`CommonWrite(interp, tif, fileName, opts, blockPtr, metadataIn)` in
`tkimg/tiff/tiff.c` (~line 1045). Patch: if the dict has an `XMP` key,
`TIFFSetField(tif, TIFFTAG_XMLPACKET, len, bytes)` (tag 700, defined in
`tkimg/compat/libtiff/libtiff/tiff.h:394`). Then DS9 passes
`-metadata [dict create XMP $packet]` on the tiff `write`. Small, and
libtiff takes care of the IFD with every compression option.

Cost: tkimg becomes locally patched — record it in `Manifest.md`'s note
for tkimg (note 4 already lists local changes) and keep the patch minimal.
Check the same `metadataIn` path for the "InlineData" (string) write.

Alternative if the patch is rejected: rewrite IFD0 ourselves (append the
packet and a copy of IFD0 with tag 700 added at EOF, repoint the header
offset). ~60 lines; classic TIFF only, which is all tkimg writes.

## GWCS (ASDF) images — checked 2026-12-23

What `get fits header resample` returns for a GWCS frame, and what AVM
comes of it. Scratch scripts (`gw.tcl`, `gwcheck.py`, `mkdist2.py`), not
in `Tests/`. "Agrees" = the canvas-shifted cards vs ds9's own sky at
15 canvas points on the image.

- **No silent approximation.** AST writes either an exact FITS-WCS or
  nothing. A TAN GWCS with a quadratic polynomial distortion (~5 px at
  the corners) *and* an inverse comes out as `RA---TAN-SIP` with
  `A_/B_` (forward) and `AP_/BP_` (inverse, 4th order) cards, agreeing to
  0.009 px; `AVMFromWCS` refuses it as SIP. The same GWCS with zero
  distortion comes out as plain TAN, agrees to 0.003 px, and gets AVM.
- **No inverse → no FITS-WCS → no AVM**, even for a purely linear GWCS
  (ds9 warns "the WCS has no defined inverse" on load). Real files whose
  distortion models lack an `inverse:` get no AVM for that reason alone.
- `Tests/asdf/gwcs/` (27 projections, ICRS): cards agree to ≤ 3e-6 px
  everywhere (CSC 0.86 px is astropy's CSC approximation, not ours).
  AVM written for gnomonic (TAN), hammer_aitoff (AIT), plate_carree (CAR),
  zenithal_equidistant (ARC). Refused, as projections AVM lacks: AIR BON
  COE COD COO COP CYP HPX XPH MER MOL PAR PCO QSC SFL STG TSC ZEA, and CSC.
  `zenithal_perspective` (AZP) and `slant_zenithal_perspective` (SZP):
  AST writes no FITS-WCS at all (out of AVM's vocabulary anyway; maybe
  an AST writer gap worth a look on the ASDF side).
- **Was over-strict, fixed:** `cylindrical_equal_area` comes out as CEA
  with `PV2_1 = 1.0` and `slant_orthographic` as SIN with
  `PV2_1 = PV2_2 = 0` -- the defaults, i.e. plain CEA and plain SIN.
  `AVMFromWCS` used to reject any latitude-axis `PV`; it now skips those
  at their default (within 1e-10) and still refuses any other value
  (open item 12). Both fixtures now get AVM: saved as PNG and reloaded,
  ds9 and pyavm put the sky within 0.01 px at 15 points (same as
  gnomonic). `photo.sh avmwrite` still 100/100.
- `Tests/asdf/transform/` (pixel → lon/lat with no projection): the
  linear ones come out as CAR with a non-default `LONPOLE` → refused,
  correctly (AVM has no native pole). divide, fix_inputs, planar2d,
  remap_axes, rotate3d, rotate_sequence_3d, ortho_polynomial: no
  FITS-WCS. None of these fixtures is nonlinear (`polynomial` has degree
  1 coefficients), hence the hand-made distorted GWCS above.

## Why not tcllib

Evaluated 2026-12-22 (`tcllib/modules/{png,jpeg,tiff}`); none are shipped
today (`ds9/make.include` copies only base64/ftp/log/math::fuzzy).

- `png::addComment` writes iTXt but computes the CRC only if `crc32` is
  already loaded (another tcllib module to ship), else writes CRC 0; its
  arg check does `close $fh` before `$fh` exists; it reads the rest of the
  file into memory.
- `jpeg::addComment` writes COM (`FFFE`) segments only — no APP1/XMP.
- `tiff` 0.2.3: tag 700 not in its name table, classic TIFF only, and
  untested on tkimg's compressed output.

## Tests (`Tests/` — separate repo)

**Done (2026-12-23): `photo.sh avmwrite`**, a phase of `Tests/photo.sh`
(also run by plain `photo.sh`). Run from `Tests/`:
`PY=<python with astropy, Pillow, pyavm> PATH="$PWD/../bin:$HOME/local/bin:$PATH" ./photo.sh avmwrite`.
Files: `photo/avmwrite.tcl` (sourced into ds9), `photo/avmwrite.py`
(pyavm; SKIPPED without it), fixtures `photo/avmw_{tan,fk4,ecl,gal,sip}.fits`
from `photo/mkavmwrite.py`. Per view it records ds9's sky at a 5×5 grid
of canvas points (in the image's own sky system: FK4 and ecliptic convert
differently in AST and astropy), saves all four formats, then:
- loads each file into a new frame; the sky at the matching image pixel
  agrees to 0.01 px;
- pyavm `AVM.from_image` agrees to 0.01 px;
- the file decodes exactly like the same view saved with AVM off.
Views: ICRS TAN fit; zoom 2 + rotate 30 + orient x + panned; colorbar
left; colorbar top + horizontal graph; FK4, ecliptic, Galactic CAR. No
XMP in any format for SIP, tile with 2 frames, an empty frame, a 3D frame.
100 checks pass. Negative control: shifting the written CRPIX1 by 0.05 px
fails all 56 position checks (7 views × 4 formats × ds9 and pyavm).

Not covered (from the plan below): `orient xy`, a WCS mosaic, HiPS, a
linear WCS (the empty and 3D frames stand in for "no celestial WCS"),
`pngcheck`/`jpeginfo`/`tiffinfo` (not installed here).

Plan as written — round trip, per format (png, jpeg, gif, tiff):

1. Load a FITS with a TAN WCS; `saveimage <fmt>`; load the saved image in a
   new frame; compare sky ↔ pixel at several canvas pixels (corners,
   center) against the source frame's (`xpaget ds9 crosshair wcs` or
   `$frame get coordinates`), tolerance ≲ 0.1 pixel.
2. Repeat with zoom ≠ 1, `rotate 30`, `orient x`, `orient xy`, panned off
   center, colorbar on vs off and vertical vs horizontal, a graph shown.
3. Galactic and FK4 WCS (CoordinateFrame/Equinox); and an FK5 image
   saved after `wcs galactic` — pins down open item 6.
4. No WCS / linear WCS / 3D frame / tile mode → file has no XMP
   (`AVMExtractXMP` returns nothing). Image bytes identical to today's
   output apart from the inserted chunk (compare the pixel data, or the
   decoded photo).
5. SIP image → no XMP (first cut).
6. A WCS mosaic and a HEALPix window, where `save fits resample` already
   does the work.
7. Cross-check one file of each format with pyavm / astropy if available.
8. File still valid: `pngcheck`, `jpeginfo`/`djpeg`, `tiffinfo` if present.

## Open items

1. Distorted WCS: skip (first cut) vs AST TAN fit with
   `Spatial.Quality=Position`. **Tried 2026-12-23** (temporary env-var
   hook in `saveFitsResampleWCS`, reverted; distorted GWCS from the GWCS
   section, zoom 6, error = TAN cards vs ds9's sky at a 5×5 grid over the
   inner 80% of the saved image, in saved-image pixels):
   - `SipOK=0` does make AST fall back to a linear (TAN) fit, gated by
     `FitsTol`: with the default 0.1 px the write fails (no AVM).
   - **The FitsChan must be given `NAXIS1/2`** (the output size) before
     `astWrite`. Without them AST anchors the fit at pixel (1,1)
     (`FindBasisVectors`) and tests a default box: the strong case passed
     `FitsTol` 1 and came out **82 px** off. With NAXIS it fails at
     `FitsTol` 1 and 3, as it should.
   - With NAXIS: strong distortion (~5 source px at the corners, ~30
     saved px) passes at `FitsTol` ≥ 10 and is 16 px off; mild (~0.5
     source px) passes at `FitsTol` 1 and is 1.6 px off. So the error
     can exceed `FitsTol` (it is per axis, ours is 2-D): ds9 must measure
     the error itself to choose `Spatial.Quality` (`Full` vs `Position`).
   - Undistorted control with `SipOK=0`: plain TAN, 0.003 px.
   - The fit is AST's; ds9 would add: `SipOK=0` + NAXIS + a `FitsTol`
     on the AVM path only, an error measurement, and the Quality rule
     (and optionally the exact SIP cards in `Spatial.FITSheader`).
2. ~~HiDPI grab scale on macOS~~: **checked 2026-12-23** on an Aqua
   build of this branch (`ds9_8.9.0b1_aqua`, `ds9(wm)=aqua`) on a 4K display
   at 2x (looks like 1920x1080). Tk's window grab comes back at the
   canvas's logical size (canvas 640x480 -> photo 640x480, saved PNG
   640x480), so the scale is 1 there too. `photo.sh avmwrite` passes
   104/104 against the Aqua build (run with `PATH` pointing a `ds9`
   wrapper at `bin/SAOImageDS9.app/Contents/MacOS/ds9`). The generic
   scale path (photo larger than canvas) is still never exercised; it
   stays as a guard.
3. ~~`blink`~~: checked, the grab holds the current frame only, and
   `AVMSaveImageWCS` must run right after the grab (see Part 1).
   ~~`fade`~~: no AVM in fade mode (user decision). `photo.sh avmwrite`
   checks it ("fade, 2 frames", all four formats); with the old rule the
   same save carried AVM.
4. ~~TIFF: tkimg patch vs our own IFD rewrite.~~ tkimg patch (user
   decision), done.
5. ~~Name of the new frame command.~~ `get fits header resample`.
9. AVM projection vocabulary: TAN SIN ARC AIT CAR CEA matches pyavm's
   controlled vocabulary; still worth a look at the spec text itself.
10. ~~pyavm cross-check~~ done for the tags, and on real files of all
    four formats (Part 2).
12. ~~Accept projection parameters at their defaults~~: done -- CEA
    `PV2_1 = 1`, SIN `PV2_1 = PV2_2 = 0` (AST writes them for GWCS input;
    see the GWCS section). A non-default value still refuses AVM.
11. ~~Mirrored views~~: keep writing AVM (user decision); correct for
    readers that honour CDMatrix.
8. ~~Ecliptic `EQUINOX` written as an MJD~~ — upstream AST fix
   backported (see Part 1).
6. **Done (2026-12-23): AVM uses the image's own sky system** (user
   decision). `WCSState` records the default WCS's `System`/`Equinox` at
   load (`fitsimage.C`, right after `scanWCS`, before `wcsSkyFrame`
   applies the display system); `FitsImage::wcsNativeSky()` puts them back
   on the copy, in `saveFitsResampleWCS(..., nativesky=1)` only.
   `save fits resample` still follows `wcs sky` (output for `i.fits` is byte-identical).
   More exactly, it follows whatever sky system `ast_` was *last* set to,
   by `wcs sky` or by any coordinate query (`get coordinates ... fk5`
   leaves it FK5), which is a pre-existing quirk. The AVM path doesn't
   depend on it.
   Checked under `wcs sky` icrs/fk5/galactic: GLON-CAR stays `GLON-CAR`
   with `LONPOLE=360`, GLON-ZEA stays Galactic, FK4/B1950 stays
   `RADESYS='FK4'` `EQUINOX=1950`, ICRS stays ICRS, ELON stays ecliptic.
   A TAN-reference WCS mosaic is still written in ICRS (its grid is built
   that way); fine for AVM.
   Original finding: **the output followed the display sky system**.
   `wcs2/GLM_00350+0115_mosaic_I4_cutout_14706.fits` (GLON-CAR) gives
   `RA---CAR` + `LONPOLE=118.9` under `wcs sky icrs`/`fk5` (ICRS is the
   default), but `GLON-CAR` + `LONPOLE=360` (≡ default) under
   `wcs sky galactic`. So with the default setting a Galactic image would
   fail the LONPOLE rule and get no AVM, and an image's AVM would change with
   the WCS menu. Recommendation: write AVM in the **image's own** sky
   system. That needs the original system kept somewhere (FitsImage, or
   re-read from the header) and set on the copy before `astWrite` in the
   AVM path only.
7. Release notes: every PNG/JPEG/GIF/TIFF export of a celestial-WCS frame
   now carries its sky position. Expected, but worth one line.
