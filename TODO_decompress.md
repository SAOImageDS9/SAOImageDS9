# TODO: decompress with the vendored libraries, not external programs

Status (2026-12-23): **steps 1-4 done and committed** on branch
`decompress` (`a0c71163e`, `9792e829b`, `d67de3a37`, `e0de25776`; Tests repo
`c45678e`, `4deb779`, `ef4f622` on its own `decompress` branch). **Step 5
decided: xz stays external (option A); nothing to build.** Regions,
catalogs, Prism, plots, contours and FITS images, including URL,
image-server and HV downloads, decode gzip, bzip2, zstd, lz4 and .Z
in-process. The only external decoders left are `xz` and the obsolete
`pack` encoding's `pcat`. Not pushed. Tested on macOS/aqua only: Linux and
**Windows** are still to do, and Windows is the reason for this work. The
open items are at the end of step 6. What was built and how it was tested
is recorded under each step.

Original status (2026-12-22): plan only. Written on the
Linux box after a survey of `master` (`127ba35dd`), to be carried out on macOS.
Reviewed 2026-12-23 against `master` `5b4d56680`. The line references still
hold. The review's corrections are folded in below: `GzipFile`'s swallowed
return, multi-member gzip, the two `tksao` casts on the stream type, and how
errors reach the image path.

## Why

On Windows, a compressed region file failed to load because ds9 runs a
separate program to decompress anything except gzip, and Windows doesn't have
those programs. bzip2, zstd and lz4 have since been vendored for the ASDF and
XISF readers. They are already built and linked into the `ds9` binary
(`ds9/unix/Makefile.in:146-148` and the matching `macos`/`win` makefiles), but
`fitsy/asdf.C` and `fitsy/xisf.C` are their only callers. This work points the
general file-loading paths at those same libraries.

## Survey: where ds9 runs a program to decompress

| Where | What it covers | gzip | bzip2 | `.Z` | zstd | lz4 | xz |
|---|---|---|---|---|---|---|---|
| `ds9/library/decompress.tcl:43` `DecompressData` | Regions, catalogs, Prism, plot data, contours, VOT/TSV/starbase | in-process (Tcl `zlib gunzip`) | `bzip2 -dc` | `uncompress -c`, else `gzip -dc` | `zstd -dcq` | `lz4 -dc` | `xz -dc` |
| `ds9/library/load.tcl:539` `BZip2File` | FITS images and arrays (`ConvertFitsFile`, `ConvertArrayFile`) | in-process (`allocgz`) | `\| bunzip2 < file` | — | not supported | not supported | not supported |
| `ds9/library/load.tcl:553` `CompressFile` | same | | | `\| uncompress < file` | | | |

Problems in the FITS image path besides needing the program:

- **Detection is by file extension** (`regexp {\.bz2($|\[)}`). The non-FITS path
  checks the file's first bytes (`DecompressType`).
- **The pipe command is built as a string**, so a path containing a space breaks it.
- **A missing program fails quietly.** If `bunzip2` is absent, `open` fails,
  the handler returns 0, and the load falls through to `GzipFile`. The user sees
  "not a FITS file" instead of a missing-decoder message.
- **FITS images have no zstd, lz4 or xz support at all.**
- **`GzipFile` never returns 1.** Its `return 1` is inside a `catch`, which
  catches the return (code 2) instead of leaving the proc, so the proc always
  returns 0. Checked with `bin/tclsh9.0`. It only works because it sets
  `loadParam(load,type)` as a side effect. `ConvertFitsFile` then goes on to
  `BZip2File` and `CompressFile`, so a gzip file named `*.bz2` or `*.Z` is
  sent to the external program anyway.

The non-FITS path has a problem of its own:

- **`zlib gunzip` decodes only the first gzip member.** Checked with
  `bin/tclsh9.0`: two gzip members back to back (`cat a.gz b.gz`, `pigz -i`,
  `bgzip`) decode to the first member's data, and no error is raised. That is
  the "looks like a clean end of data" failure the `decompress.tcl:12` comment
  warns about.

Two places detect only the gzip signature (`1f8b`), so they treat a
`.fits.bz2` as uncompressed: `ds9/library/catfits.tcl:26` (the FITS catalog
reader) and `ds9/library/drop.tcl:27` (drag-and-drop). That check runs only
on x11/aqua: on win32 both already use `allocgz` for everything, so for them
only step 3 matters on Windows.

**On Windows every FITS image load is already an `allocgz` load.**
`ProcessLoad` (`load.tcl:~170`) turns `mmap`/`mmapincr` into `allocgz` there,
and `gzopen` passes an uncompressed file through unchanged. So on Windows
step 3's `NONE` case is how every plain FITS image gets read, not a rare case.

**Missed by this survey, found in step 4:** three download paths ran
`bunzip2` and `uncompress` on a download's content-encoding. They are
`url.tcl` (`LoadURLFits`), `imgsvr.tcl` (DSS and the other image servers)
and `hvsup.tcl` (HV analysis replies). Each built `open "| bunzip2 < $fn"`
and switched to a `channel` load, which fails on Windows. All three already
used `allocgz`, so step 4 deleted the bzip2/compress branches. The `pack`
encoding (`pcat`) has no decoder and was left alone.

**Out of scope:** `ExternalFits` (`load.tcl:592`, set up in `external.tcl`)
runs filters that users configure themselves. That's a feature, not a missing
decoder.

## What the vendored libraries provide

All three are static libraries built by rules in `make.include` (`lz4`,
`bzip2`, `zstd` targets, around line 280).

- **bzip2:** `libbz2` decodes as a stream (`BZ2_bzDecompress`).
  `fitsy/asdf.C:1047-1110` already has a loop that handles several bzip2
  streams written back to back (as pbzip2 does). Reuse that approach.
- **zstd:** built decompress-only (`ZSTD_LIB_COMPRESSION=0`,
  `ZSTD_LEGACY_SUPPORT=0`). `ZSTD_decompressStream` is in `libzstd.a`; checked
  with `nm`. Use the streaming API. The `ZSTD_decompress` call that XISF uses
  needs the output size up front, and a file made by the `zstd` command doesn't
  always record it. The streaming API also handles several frames in a row and
  skippable frames.
- **lz4:** `LZ4F_decompress` (the frame API) is in `liblz4.a`. That is the
  format the `lz4` command writes, magic `04 22 4D 18`. The ASDF and XISF
  readers use the raw *block* format, which is different, so their code doesn't
  carry over. The older `lz4 -l` format (magic `02 21 4C 18`) stays unsupported.
- **`.Z` (Unix compress, LZW):** no library. The decoder is roughly 150 lines
  of C. Don't copy gzip's `unlzw.c`, which is GPL. Write it from scratch or base
  it on ncompress, which is public domain.
- **xz:** no library. See step 5.

## Plan

### Step 1: one shared decoder in fitsy

Add `fitsy/decompress.{h,C}`, a small C++ class, roughly:

```c++
class FitsDecompress {
public:
  enum Type {NONE, GZIP, BZIP2, ZSTD, LZ4, COMPRESS, XZ};
  FitsDecompress(const char* fn);  // or an int fd, for stdin
  Type type();                     // detected from the first bytes
  ssize_t read(char* buf, size_t n);  // 0 at end of data, -1 on error
  const char* error();
  ~FitsDecompress();
};
```

- **Peek, don't seek.** Read the first 6 bytes into an internal buffer and hand
  them back on the first `read()`, so it works on stdin and pipes.
- **Use the same signatures as `DecompressType` in `decompress.tcl:15`:**
  `1f8b` gzip, `425a68` bzip2, `1f9d` compress, `28b52ffd` zstd, `04224d18`
  lz4, `fd377a585a00` xz.
- **Decoding:** gzip through zlib `inflate` with gzip headers (`MAX_WBITS+16`),
  repeated so several gzip members in one file all decode. Alternatively keep
  `gzFile`, which also passes data through untouched when it isn't compressed
  and already reads back-to-back members (`gzread` continues past a member's
  end).
  bzip2, zstd and lz4 use the streaming APIs above. `NONE` reads the file as is.
- **Truncated input must return an error, not 0.** See the comment at
  `decompress.tcl:12`: a truncated file must never look like a clean end of data.
  That holds for `fitsy decompress` (step 2). The image path (step 3) can't
  carry it: `FitsStream<T>::read` returns a `size_t` count with no way to
  report an error, so there a decode error shows up only as a short read. That
  is acceptable, because the FITS reader already rejects data shorter than the
  header says. Don't copy the existing `gzFile` loop, though: when `gzread`
  returns -1 it does `rr += r` on a `size_t` (`strm.C:200-213`). Stop on
  `r <= 0` before adding.
- **Build.** ~~Regenerate `fitsy/configure`~~: don't. There is no matching
  autoconf on this Mac (`fitsy/configure` is from 2.72), and `AGENTS.md`
  ("Adding source files") says to hand-edit instead. Done that way:
  `decompress.C`/`decompress.h` were added after `xisf.C`/`xisf.h` in both
  `fitsy/configure.ac` and the `vars="` lists in `fitsy/configure`. Two lines
  each, nothing else moved. To rebuild: `make fitsyclean`, then
  `rm fitsy/Makefile`, then `make fitsy` with
  `PKG_CONFIG_PATH=/opt/X11/lib/pkgconfig:/opt/X11/share/pkgconfig`. The
  header installs as `include/decompress.h`; nothing else in the tree uses
  that name.
- **Keep it separate from the ASDF/XISF block decoding.** Those are block
  formats, and the code is not shared.

**As built (2026-12-23):**

- `FitsDecompress(const char* fn)` and `FitsDecompress(int fd)`. The fd
  constructor takes ownership and does `fdopen`. `isValid()`, `type()`,
  `typeName()` (returns `DecompressType`'s names), `read()`, `error()`.
- `read(buf, n)` fills the whole of `buf` unless the data ends or an error
  happens. It returns 0 at a clean end and -1 on an error; bytes decoded
  before the error are returned on the earlier call. The first error is kept.
- Gzip uses `inflate` (+16) with an explicit check for another member, and
  bzip2 re-inits on `BZh`. Data after the last member that isn't another
  member is ignored, as `gzip -d`/`bzip2 -d` do. zstd (`ZSTD_decompressStream`)
  and lz4 (`LZ4F_decompress`) keep calling with empty input so output still
  inside the library gets flushed. At end of input, a nonzero hint means
  truncated. Trailing garbage after a zstd frame is an error, as with
  `zstd -d`.
- `.Z` and xz are detected, and `read()` returns "no decoder for compress"
  (or "no decoder for xz").
- **Tested** with a standalone driver (`dcat`: file or stdin to stdout)
  linked against `lib/lib{z,bz2,zstd,lz4}.a`, also under ASan+UBSan.
  Fixtures were made with the `ds9asdf` env's `zstandard`/`lz4` modules and
  the system `gzip`/`bzip2`/`compress`, since this Mac has no `zstd`/`lz4`
  commands. All of these pass:
  - Every format at read sizes of 1, 7, 4096, 65536 and 10M bytes,
    matching the original.
  - Multi-member gzip and bzip2. Multi-frame zstd with a skippable frame
    between frames, and zstd without a content size. Multi-frame lz4.
  - Plain, empty and 3-byte files, which pass through unchanged.
  - Errors as expected for: files truncated at half their length or by one
    byte (all four formats); a magic-only zstd file; zstd with trailing
    garbage; `.Z`; and a flipped byte in gzip, in bzip2, and in
    checksummed zstd and lz4.
  - Stdin through a pipe.

  Without a checksum, a flipped byte in zstd or lz4 data can decode to
  wrong data with no error. That's the format, not the decoder. The `zstd`
  command writes a checksum by default; `lz4` doesn't. Step 6's fixtures
  should be made with checksums.

### Step 2: non-FITS files go through the shared decoder

**No grammar or parser change is needed.** `fitsy` is a hand-dispatched Tcl
command: `TclfitsyCmd` in `tclfitsy/tclfitsy.C` matches subcommands with
`strncmp(argv[1], ...)`. There's no `.tac`/`.fcl` or `.Y`/`.L` behind it, so
this step can be done on any platform. The `configure` regeneration in step 1
is the part that may be easier on the Mac.

- Add a `decompress` subcommand: `fitsy decompress <fn>` returns the
  decompressed bytes as a byte array (`Tcl_SetObjResult(interp,
  Tcl_NewByteArrayObj(...))`). It works even though the command is registered
  with the string-based `Tcl_CreateCommand`. Follow the existing
  `TclFITSY::asdf`/`TclFITSY::xisf` handlers (lines 143 and 441).
  - The `strncmp` prefixes can't collide: `"dir"` (3 characters) and
    `decompress` already differ at the second character. Match
    `"decompress"` in full.
  - On a decode failure, return `TCL_ERROR` with a message.
- In `decompress.tcl`, `DecompressData` calls `fitsy decompress $fn` for
  gzip, bzip2, zstd and lz4. **Gzip must go through it too.** `zlib gunzip`
  silently drops every gzip member after the first (see the survey), so
  keeping it is not an option. Only `.Z` and xz keep the external-program
  branch until steps 4 and 5. `DecompressOpen`, `DecompressToTmp` and their
  callers (contour, marker, vot, tsv, starbase, plotdata, plotprocess, prism)
  stay as they are.
- Update the header comment in `decompress.tcl:7-10`, which says only gzip is
  decoded inside ds9.

**As built (2026-12-23):**

- `fitsy decompress <fn>` (`TclFITSY::decompress`) is matched with a full
  `strcmp`. **It reads the file through a Tcl channel
  (`Tcl_OpenFileChannel`) and decodes from memory**, using the
  `FitsDecompress(const void*, size_t)` constructor added for this. It
  doesn't `fopen` the name: Tcl file names are UTF-8, `fopen` on Windows
  doesn't take UTF-8, and the `[open]` this replaces took any name.
  (Everything else in fitsy uses plain `fopen`, so FITS images already have
  that limitation; step 3 inherits it.) The decoded bytes go straight into
  the result's byte array.
- `DecompressData`: plain files are read as before; gzip, bzip2, zstd and
  lz4 return `[fitsy decompress $fn]`; `.Z` and xz keep the external
  program. `zlib gunzip` is gone. Errors now read like
  `fitsy decompress: <fn>: zstd: truncated data`, and callers still wrap
  them in their own "Unable to load compressed …" message.
- **Tests:** `Tests/decompress.sh` has a new "in-process decoders" section,
  and the fixtures `Tests/decompress/r.reg.{zst,lz4}` (with checksums) are
  committed along with the `make_fixtures.py` that writes them. The section
  checks:
  - Committed `.zst`/`.lz4` regions load.
  - Multi-member `.gz` and `.bz2` load completely.
  - `.gz`/`.bz2`/`.zst`/`.lz4` load with `auto_execok` hiding all four
    programs.
  - Truncated `.zst`/`.lz4`/`.bz2` error and load nothing.
  - A `.zst` loads from a non-ASCII (UTF-8) directory name. On macOS that
    passes either way; it's there for Windows.
  - `fitsy decompress` on a plain file returns it unchanged, and on a
    truncated one returns the error.

  Result on macOS/aqua: 71 passed, 0 failed (54 existing + 17 new). Not run
  yet on Linux or Windows.

### Step 3: FITS images use the shared decoder

This is the riskiest step: it touches the C++ path that loads images.

- **`fitsy/allocgz.C`:** switch `FitsAllocGZ` from `gzopen`/`gzdopen` to
  `FitsDecompress`. This means either a new `FitsStream<FitsDecompress*>`
  specialization of `read`/`close` in `fitsy/strm.C` (next to
  `FitsStream<gzFile>` at line 200) or retargeting the `gzFile` one.
  - **`tksao` checks the stream type.** `tksao/frame/fitsimage.C:3753`
    (`fits2OpenExt`, which reopens the file for `-TAB` WCS) and `:3785`
    (`fits2NextHDU`) pick a backend with
    `dynamic_cast<FitsStream<gzFile>*>`. With a new type, both casts stop
    matching for every `allocgz` load, and neither reports it: `-TAB` lookups
    find nothing, and the next-HDU walk returns NULL. A new type means
    updating those two casts in the same change (and rebuilding `tksao`).
    Making `FitsAllocGZ` keep the `gzFile` type isn't possible once it no
    longer holds a `gzFile`, so the realistic choice is a new type plus
    those casts. Grep `tksao/` for `gzFile` again before starting.
  - A new type also needs explicit instantiations next to the `gzFile` ones
    (`strm.C:398-924`: `FitsStream`, `FitsFitsStream`, `FitsFitsNextStream`,
    `FitsArrStream`, `FitsNRRDStream`, `FitsMosaicStream`,
    `FitsMosaicNextStream`), and the classes in `allocgz.h` retemplated.
  - On Windows this is how every plain FITS image gets read (see the
    survey), so `NONE` has to be as fast and as correct as `gzopen`'s
    pass-through.
  - Keep the Windows stdin fix: `_setmode(fd, _O_BINARY)` on the duplicated
    descriptor.
  - Keep the comment in the destructor about failed loads holding the file
    open.
  - Every `allocgz` load, including stdin and mosaics, then reads bzip2, zstd
    and lz4.
  - The `allocgz` name becomes misleading. Renaming it touches `tksao` load
    commands and backup files, so just leave it.
- **`ds9/library/load.tcl`:**
  - Delete `BZip2File`.
  - Fix the swallowed `return 1` in `GzipFile` (see the survey): take the
    test out of the `catch` so a match really returns 1 and stops
    `ConvertFitsFile`/`ConvertArrayFile`. The new proc's "clear error
    instead of falling through" depends on its return value.
  - Make `GzipFile` (around line 570) choose `allocgz` whenever
    `[DecompressType $fn]` is gzip, bzip2, zstd or lz4, and rename it (e.g.
    `CompressedFile`). Update the lists in `ConvertFitsFile` and
    `ConvertArrayFile` (lines 503-516).
  - If `DecompressType` reports `compress` or `xz` and no decoder is available
    yet, report a clear error rather than falling through.
- **`catfits.tcl:26`, `drop.tcl:27`:** replace the inline `1f8b` check with
  `DecompressType`. This affects x11/aqua only, since win32 already uses
  `allocgz` for everything in both.
- **Check:**
  - The `allocgz` cases in backup and restore (`backup.tcl:584` and `:802`).
  - That `foo.fits.bz2[2]`-style extension suffixes still parse
    (`FitsFile::parse` in `FitsAllocGZ`).
  - That `nrrd`'s "no allocgz loader" exception (`load.tcl:194`) is still
    right.

**As built (2026-12-23):**

- **fitsy.** `FitsStream<gzFile>` became `FitsStream<FitsDecompress*>`:
  `read`/`close` were specialised in `strm.C`, and all seven explicit
  instantiations were retargeted. `allocgz.h`'s classes are templated on it
  (the class names didn't change, so nothing that names them changed).
  `allocgz.C` builds a `FitsDecompress` from the file name, or from the
  dup'd stdin descriptor (the Windows `_setmode` stays). No `gzFile`
  specialisation is left; `socketgz`'s `gzStream` is unrelated and
  unchanged.
- **Decode errors reach the user.** On -1 the stream read calls
  `internalError(error())`, and `ProcessLoad` appends that to its message:
  "Unable to load fits …: bzip2: truncated data", or "…: no decoder for xz".
- **tksao.** The two casts in `fitsimage.C` (`fits2OpenExt`, `fits2NextHDU`)
  now name `FitsStream<FitsDecompress*>`. One comment in `basecommand.C`
  and one in `hips.C` were reworded. Nothing in `tksao/` names `gzFile` any
  more.
- **`load.tcl`.** `BZip2File` is deleted. `GzipFile` is replaced by
  `CompressedFile`, which picks `allocgz` from `DecompressType`: gzip,
  bzip2, zstd and lz4, **and xz**, so an xz load fails with "no decoder for
  xz" rather than falling through to "not a FITS file". It has no `catch`,
  so its `return 1` really returns: the swallowed return is fixed. A gzip
  file named `.Z` used to be sent to `uncompress`; now it isn't.
  `CompressFile` (`.Z` by name, external `uncompress`) stays until step 4.
- **`catfits.tcl`, `drop.tcl`.** Both use `DecompressType` (x11/aqua; win32
  was already all-`allocgz`).
- **Unchanged and checked:** `backup.tcl`'s `allocgz` cases;
  `FitsFile::parse` still splits `foo.fits.bz2[2]`; the nrrd "no allocgz
  loader" exception is still right (there's no NRRD `AllocGZ` class; the
  `FitsNRRDStream` instantiation is just retargeted).
- **A false alarm, written down so nobody chases it again:** a truncated
  `.fits.gz` can load without error when the cut falls *after* the HDU
  asked for. The reader stops once that HDU is read, exactly as it does
  for a plain file whose later HDUs are missing. Tests have to cut inside
  data the reader needs: `[3]` of a half file, or a 60-byte file.
- **Tests:** `Tests/decompress.sh` gained "images" and "stdin" sections,
  with committed fixtures `decompress/short.fits.{zst,lz4,xz}` (from
  `mecube/short.fits`). They check:
  - `[2]` and the first HDU from `.gz/.zst/.lz4/.bz2` match the plain
    file's `saveimage` hash.
  - `mecube` of each has 3 slices.
  - A plain file forced through `allocgz` (the Windows path) matches.
  - A gzip file named `.bz2` loads.
  - Truncated (`[3]` of half the file) and header-only files of each format
    error and leave the frame empty.
  - xz reports "no decoder for xz".
  - `-TAB` WCS (`wcs2/ngc4579_test_LL1_cube.fits`) from `.gz`/`.bz2` gives
    the same `pan wcs` as the plain file.
  - `mosaicimage iraf` of a `.bz2` `mosaic/ds9_2amp.fits` matches the
    plain file.
  - `ds9 -fits '-[2]' < short.fits.zst` loads and matches.

  Result on macOS/aqua: 106 passed, 0 failed.
- **Regression suites** (macOS/aqua, 2026-12-23), all 0 failed:
  `gzip.sh` 68, `fits.sh` 156+144, `mecube.sh` 120, `array.sh` 154,
  `mosaic.sh` 26, `mosaicwcs.sh`, `backup.sh` 67, and `hips.sh`: all ten
  of its sub-suites (HiPS tiles fall back to this loader). `cat.sh` had 4
  failures, all VizieR returning `404 Not Found` for 2MASS (`II/246/out`):
  a remote server, not the image loader. Not run: the rest of `io.sh`
  (2h+), Linux, Windows.

### Step 4: `.Z` decoder

Add a `COMPRESS` backend to `FitsDecompress`: LZW with 9–16 bit codes, block
mode with the CLEAR code 256, and the code-width change that the format pads
with dummy bytes (the bit-alignment quirk every reimplementation trips over).
Then delete `CompressFile` from `load.tcl` and the `uncompress`/`gzip -dc`
branch from `DecompressData`.

**As built (2026-12-23):**

- **Decoder.** `FitsLzw` state plus `readCompress`/`lzwCode`/`lzwAlign` in
  `decompress.C`, about 200 lines, written from the format (not from gzip's
  GPL `unlzw.c`).
  - The header is `1f 9d` and a flags byte (0x80 block mode, low 5 bits
    maxbits, 9-16; anything else is an error).
  - Codes are LSB first and start at 9 bits. The width grows when the next
    free code passes `(1<<nbits)-1`, and is capped at maxbits.
  - In block mode, code 256 is CLEAR: back to 9 bits with an empty table.
    The next free slot is 256 itself, as compress has it.
  - **The padding quirk:** compress writes codes in groups of eight, i.e.
    nbits bytes. On a width change or a CLEAR the rest of the current group
    is padding, so `lzwAlign` skips to the group's end. Groups count from
    where the current width began.
  - cScSc (code == next free) is handled. A code past it, or a first code
    of 256 or more, is "compress: corrupt data". Strings are built on a
    64K stack and handed out across `read()` calls.
- **No truncation detection for .Z, by design.** The format has no end
  marker or checksum, so a file cut at a code boundary decodes to less data
  with no error. `uncompress` and `gzip -d` can't tell either. Images still
  fail, on the short data ("Unable to load …"). Regions can't. This is
  written in `decompress.h`, `decompress.tcl` and the test.
- **Tcl.** `CompressFile` is deleted. `CompressedFile` now includes
  `compress`, so `.Z` images are found by their bytes, not their name.
  `DecompressData` uses `fitsy decompress` for `.Z`, and `catfits.tcl` and
  `drop.tcl` include `compress`. `url.tcl`, `imgsvr.tcl` and `hvsup.tcl`
  lost their `bunzip2`/`uncompress` branches (see the survey). Nothing in
  `ds9/library` runs bzip2, compress, zstd or lz4 any more; only xz and
  `pcat` remain.
- **Standalone tests** (`dcat`, also under ASan+UBSan):
  - 460 cases, all byte-identical: nine inputs (text, 400K random,
    text+random, empty, one byte, a cScSc string, 70K urandom, the mecube
    FITS file, an 18 MB mosaic) compressed by macOS `compress` at `-b 9`
    to `-b 16` (the mosaic at 9 and 16 only). Each was decoded from a file
    and from memory at read sizes of 1, 4093, 65536 and 100M bytes. The
    random inputs at low `-b` make compress emit CLEAR codes.
  - A 400-run fuzz (flipped bytes, truncation, garbage flags, random tails)
    had no crashes and no hangs; 228 runs reported errors.
  - The step 1-2 suite still passes in both file and memory modes.
  - **Not tested:** non-block-mode `.Z` (BSD `compress` can't write one;
    ncompress's `-C` can).
- **ds9 tests.** `Tests/decompress.sh` adds committed `.Z` fixtures
  (`r.reg.Z`, `short.fits.Z`, made by `compress` from `make_fixtures.py`).
  It checks:
  - A `.Z` region from the fixture, and with `uncompress`/`compress`
    hidden from ds9 too.
  - `.Z` images: `[2]`, first HDU, mecube, and truncated/header-only (these
    expect "Unable to load", since `.Z` can't say "truncated").
  - A new "url" section: a local `decompress/httpserve.py` serves plain,
    `.gz`, `.bz2` (`image/bz2-fits`), `.Z` (`image/x-cfits`), `.zst` and
    `.lz4` (octet-stream), and each `url` load must match the plain one.
    It's skipped without `python3`.

  Result on macOS/aqua: 120 passed, 0 failed. Regression suites rerun,
  all 0 failed: `gzip.sh` 68, `fits.sh` 156+144, `mecube.sh` 120,
  `array.sh` 154, `mosaic.sh` 26, `backup.sh` 67. Not checked: `imgsvr`
  (DSS etc.) and HV downloads, which share the url path's logic but need
  the live services.

### Step 5: xz — decided 2026-12-23: option A, keep the external program

**Decision: option A.** Nothing was vendored and no code changed. As
things stand after step 4:

- Non-FITS files (regions, catalogs, plots, contours) decode xz with
  `xz -dc` from `DecompressData`. Without the program they fail with "no
  decoder for xz".
- FITS images have no xz path. `CompressedFile` sends xz to `allocgz`, so
  the load fails with "Unable to load fits …: no decoder for xz" rather
  than "not a FITS file". `decompress.sh` checks that message.
- Revisit option B only if xz FITS files turn up in practice.

The options as written:

- **Option A (current recommendation):** keep the external `xz -dc` in
  `DecompressData` for non-FITS files only. xz-compressed regions and images
  are rare. A missing program already gives "no decoder for xz".
- **Option B:** vendor liblzma from xz-utils 5.8.x (0BSD license), built
  decode-only. That means wiring it into the `unix`/`macos`/`win` builds (see
  `AGENTS.md` on the seven places a vendored package is wired in) and adding a
  `Manifest.md` row. Because of the 2024 xz backdoor, take only a signed
  release tarball checked against its signature, never a git snapshot or a
  distro copy.

### Step 6: tests (`Tests/` is a separate git repo; commit there separately)

- `Tests/decompress.sh` currently compresses the fixtures as it runs, and skips
  a format when its program isn't installed. Its header comment leaves out
  lz4; fix that while you're in there.
  - After step 2, bzip2, zstd and lz4 must run everywhere: commit small
    pre-compressed fixtures (`.bz2`, `.zst`, `.lz4`) so Windows needs no tools.
  - Add `.Z` after step 4.
  - xz stays skip-guarded unless option B is chosen.
- Add image cases for `.fits.bz2`, `.fits.zst` and `.fits.lz4`, loaded from a
  file, through `-` (stdin), and with an extension suffix `[1]`.
- Compare each against the uncompressed load (image `sha256` via `saveimage`,
  as `CLAUDE.md` describes, or pixel values via `xpaget data`).
- **Multi-member gzip:** a region file made as `cat a.reg.gz b.reg.gz`
  must load all of both. It fails today (first member only).
- **`GzipFile` return:** a gzip file named `foo.fits.bz2` must load through
  `allocgz`, not be sent to `bunzip2`.
- **`-TAB` WCS and next-HDU on a compressed file,** to catch the `tksao`
  casts. Use a `.fits.gz` with a `-TAB` table extension, plus a mosaic.
- **On Windows, plain (uncompressed) FITS images** as well as compressed
  ones, since they go through the new `NONE` path.
- **Negative cases:** a truncated `.bz2`/`.zst`/`.lz4` must produce an error
  rather than a hang or partial data, and a non-compressed file with a
  compressed extension must load normally.
- Run on all three platforms. Windows is the reason for this work.

**Status (2026-12-23):** done on macOS/aqua as recorded under steps 2-4
(`decompress.sh` 120/120), except for these open items:

- **Linux and Windows runs.** Not done. On Windows, check especially plain
  FITS images through `allocgz` and the non-ASCII path region.
- **`.bz2` and `.gz` fixtures** are still made at run time with
  `bzip2`/`gzip` (bzip2 is skipped if absent, gzip is required). Only
  `.zst`, `.lz4`, `.Z` and `.xz` are committed. Cygwin normally has both
  tools; commit `.bz2` fixtures if a Windows test box doesn't.
- **A plain file with a compressed name** (e.g. an uncompressed `foo.reg.gz`)
  isn't checked. `DecompressType` returns `{}` for it, so it should load as
  plain; the reverse (gzip data named `.reg` or `.bz2`) is checked.
- **xz regions** are skip-guarded on `xz` and so have never run on this Mac.
- **Non-block-mode `.Z`** is untested (see step 4).
- **Image-server and HV downloads** aren't exercised (they need the live
  services). The URL path, which shares their logic, is tested.

## Order

Steps 1–2 remove every external program for bzip2, zstd and lz4 when loading
regions, catalogs, plots and contours. That fixes the Windows failure and
doesn't touch image loading. Land them first as one PR (with tests), step 3 as
a second PR, then step 4. Step 5 waits on a decision.

**As it stands (2026-12-23):** all four steps are one commit each on the
`decompress` branch, in order, so they can go up as one PR or be split at
`9792e829b` (steps 1-2) and `d67de3a37` (step 3) as planned. The Tests repo's
`decompress` branch has the matching tests in three commits, which land
alongside. Step 5 needs no PR.
