# TODO: per-mask properties table in the Mask Parameters dialog

Status (2026-12-19): **phases 1 and 2 implemented** on branch `mask_props`
(`1b3398f90`, `c0b74af72`; PR #509). A `logicaland` mark followed (see
"Logicaland mark" below). `Tests/mask.sh`
(66 checks) passes: per-mask get/set over XPA and the command line, view
on/off verified by saveimage hashes (all hidden = no masks; mask 1 alone =
a fresh single-mask load), the dialog table, backup/restore of changed
properties and view, the failed-load fix, and delete/up/down (by command
and by the table's buttons) with the `.mN` records renumbered to match,
checked through backup/restore.
Phase 2 decisions (2026-12-19, user): mosaic mask tiles **stay one mask
(one row) per tile**, and transparency/blend **stay frame-wide**; neither
is planned any more. Phase 2 was therefore delete/up/down only.
Deviations from the design below:
- `mask N up` moves toward mask 1, `down` away, matching multicolor
  `layer N up|down`; a move past either end is a silent no-op. The table
  uses the same `<` `>` and `-` buttons as the multicolor layer rows.
- `mask clear` now also removes the frame's `.mN` records (gotcha 4).
- Per-mask row state lives in its own `maskrow` array, kept out of `mask`
  so prefs/backup's `array get mask` don't pick it up.
- `xpaget mask file N` returns the full path; the dialog shows the root
  name (`get mask file name N`, ROOTBASE).
- `parser.C` was regenerated from `tksao/` (`bison -d -p fr -o
  frame/parser.C frame/parser.Y`): the checked-in file now carries
  `frame/`-prefixed `#line`s, so that is the byte-identical recipe today,
  not the run-from-`frame/` one AGENTS.md describes.

Goal: a frame can hold several masks, but a mask's color / mark / range are
fixed at load time. Add a table to the existing *Mask Parameters* dialog
(`Analysis > Mask Parameters`, `MaskDialog` in `ds9/library/mask.tcl`) with one
row per loaded mask, where each mask's color, mark and range can be changed
after loading, plus a **View** checkbox to show/hide it (like the RGB dialog's
per-channel view checkboxes).

---

## 1. How it works today

### C++ (`tksao/frame/`)

- `FitsMask` (`fitsmask.h`) holds one mask: its own `Context`, an alignment
  matrix `mm_`, and **private, read-only** `colorName_`, `mark_`, `low_`,
  `high_`. No setters; no `view` flag.
- `Frame` (`frame.h`) owns `List<FitsMask> mask` plus a set of **frame-level
  "next load" defaults**: `maskColorName`, `maskMark`, `maskLow`, `maskHigh`.
  Also truly frame-wide settings: `maskAlpha` (transparency), `maskBlend`,
  `maskSystem` (alignment).
- `Frame::loadMask()` (`frameload.C:1085`) copies the defaults into a new
  `FitsMask` and appends it. That copy is the only time a mask's properties
  are ever set.
- The `mask color|mark|range` frame commands (`parser.Y` `mask:` rule,
  `Frame::maskColorCmd` etc.) change **only the defaults**, and do not even
  call `update()`. `get mask color|mark|range` return the defaults, not any
  loaded mask's values.
- Rendering: `Frame::fillImage()` (`frame.C:~334`) — 1 mask: `fillMask` +
  `alphaCompositeMask`; N masks: `fillMask` each, chained through
  `blendMask(..., maskBlend)` with the list head as the first backdrop, then
  one `alphaCompositeMask` with `maskAlpha`. `fillMask` reads
  `msk->colorName()/mark()/low()/high()` per mask, so per-mask properties are
  already honored at render time — they just can't be changed.
- `List<T>` (`tksao/list/list.h`) has `head/next/count/insert/extract`, enough
  for index lookup, delete and reorder.

### Tcl (`ds9/library/mask.tcl`)

- `mask(color|mark|low|high)` mirror the C++ defaults.
- `MaskLoad` → `MaskParamsDialog` (modal `.mskd`) asks color/mark/range before
  each load and pushes them as the defaults (`open.tcl:161`).
- `MaskDialog` (`.msk`): menus File/Edit/Align/Blend + a transparency slider.
  No per-mask UI at all.
- `UpdateMaskMenu` (called from `UpdateDS9`, `util.tcl:240`) refreshes the
  Tcl mirror from `get mask ...`.
- XPA/SAMP: `ds9/parsers/maskparser.tac` / `masksendparser.tac` — `mask color`,
  `mask mark`, `mask range`, `mask transparency`, `mask blend`, `mask system`,
  `mask load`, `mask clear`, and the matching gets. All operate on the
  defaults / frame-wide values.

### Backup (`ds9/library/backup.tcl`)

- Each mask's `loadParam` record is saved as global `${frame}.m${N}`
  (`ProcessLoadSaveParams`, `load.tcl:420`), including `mask,color|mark|low|high`
  captured **at load time** (`load.tcl:458`).
- `BackupFrameLoad` walks `.m1 .. .m[get mask count]`; `BackupFrameLoadParam`
  emits `mask color/mark/range` *before* each mask load so the reload picks
  them up as defaults (three copies of that block: ASDF, XISF, generic).
- `MaskBackup` writes the frame-wide transparency/system and the defaults.

### The precedent to copy: multicolor layers

`FrameMultiColor` + `ds9/library/multiframe.tcl` already implement exactly
this UI pattern for multicolor-frame layers:

- C++ grammar: `layer INT color STRING`, `layer INT view yesno`,
  `layer INT blend ...`, `layer INT delete|up|down`, and
  `get layer color|view|... [INT]` (`parser.Y` `layer:` / `getLayer:`;
  `layerRef` = optional 1-based index, 0 = current).
- Tcl: `MultiColorMakeLayerRow` builds one grid row per layer
  (ColorMenuButton, combobox, scale, `ttk::checkbutton` for View, up/down,
  delete); `UpdateMultiColorDialog` rebuilds rows only when the count changes
  and refreshes values under an `updating` guard flag so widget callbacks
  don't fire back into the frame.

The mask table should follow the same shape (and the same naming), so the
two dialogs feel alike and the code is easy to review side by side.

---

## 2. Design

### 2.1 Semantics (decide first)

Keep the existing commands meaning what they mean today, and add **indexed**
forms for per-mask access:

| Command | Meaning |
|---|---|
| `mask color red` (no index) | unchanged: default for the **next** load |
| `mask 2 color red` | new: change loaded mask #2 |
| `get mask color` | unchanged: the default |
| `get mask color 2` | new: mask #2's color |

Rationale: scripts and backups in the wild do `mask color X; mask load f`
and expect it to affect the mask being loaded, not existing ones. This
mirrors `layer` exactly (`layer color X` vs `layer 2 color X`).

Indices are **1-based in load order** (list order = blend order; mask 1 is
the bottom backdrop). Out-of-range index → `TCL_ERROR` (unlike `layerIndex`,
which silently clamps — clamping would make a scripting typo edit the wrong
mask).

Transparency, blend and alignment system stay **frame-wide** in this pass.
(Per-mask transparency/blend would need a render-loop rewrite — see §4.)

### 2.2 C++ (`tksao/frame/`)

`fitsmask.h/.C`
- Add `int view_` (default 1) to `FitsMask`, plus setters:
  `setColorName(const char*)`, `setMark(MaskType)`, `setRange(double,double)`,
  `setView(int)`, and getter `view()`.

`frame.h/.C`
- `FitsMask* findMask(int nn)` — walk `mask.head()` nn-1 times; NULL if out
  of range. Note `List::head()/next()` move the list's `current_` cursor;
  `fillImage` and `pushMatrices` also use it, so either walk with
  `begin()` + `->next()` (no cursor) or be sure no caller is mid-iteration.
  Prefer `begin()`/`ptr->next()`.
- New commands (all `result = TCL_ERROR` on a bad index):
  - `maskColorCmd(int, const char*)` — validate with `getXColor()` like
    `FrameMultiColor::layerColorCmd`; `update(BASE)`.
  - `maskMarkCmd(int, FitsMask::MaskType)`, `maskRangeCmd(int,double,double)`,
    `maskViewCmd(int,int)` — each `update(BASE)`.
  - `getMaskColorCmd(int)`, `getMaskMarkCmd(int)`, `getMaskRangeCmd(int)`,
    `getMaskViewCmd(int)`, `getMaskFileNameCmd(int)` (via
    `msk->context()->fits->getFileName(ROOTBASE)` — gives the table a label
    without depending on Tcl `loadParam` records).
  - Phase 2: `maskDeleteCmd(int)` (extract + delete + `updateMaskMatrices`
    + `update(MATRIX)`), `maskUpCmd/DownCmd(int)` (reorder; changes blend).
- Factor the switch in `getMaskMarkCmd()` into a helper taking a
  `MaskType`, shared by the default and indexed getters.
- Declare the new virtuals in `base.h` next to the existing mask block,
  with empty bodies (non-`Frame` frames: rgb/3d — the menu entry is already
  disabled for them).
- **Render (`Frame::fillImage`)**: replace `switch (mask.count())` with a
  loop over *visible* masks: first visible → backdrop, each next visible →
  `blendMask`, then `alphaCompositeMask` if at least one was visible. Same
  output as today when all are visible; zero visible → image untouched.
  (While there: the current N-mask branch leaks nothing but is easy to get
  wrong — keep the `bg`/`src`/`msk` ownership explicit.)
- Leave `pushMatrices`/`updateMaskMatrices` alone — hidden masks still keep
  their alignment so showing them again is instant.

`parser.Y` (bison only — `.Y` regen is byte-safe on this box per
CLAUDE.md; **don't touch `lex.L`**, so no new tokens: `VIEW_`, `COUNT_`,
`FILE_`, `NAME_`, `DELETE_`, `UP_`, `DOWN_` are all already in `lex.L` —
checked 2026-12-19):

```
mask : ...existing...
     | INT COLOR_ STRING        {fr->maskColorCmd($1,$3);}
     | INT MARK_ maskType       {fr->maskMarkCmd($1,(FitsMask::MaskType)$3);}
     | INT RANGE_ numeric numeric {fr->maskRangeCmd($1,$3,$4);}
     | INT VIEW_ yesno          {fr->maskViewCmd($1,$3);}
     /* phase 2 */
     | INT DELETE_ | INT UP_ | INT DOWN_
     ;
getMask : ...existing...
     | COLOR_ INT {fr->getMaskColorCmd($2);}
     | MARK_ INT  ...  | RANGE_ INT ... | VIEW_ INT ...
     | FILE_ NAME_ INT {fr->getMaskFileNameCmd($3);}
     ;
```

Watch for conflicts: `mask MARK_ INT` (backward-compat numeric mark) already
exists, and `get mask MARK_ INT` would be new — distinct rules (`mask` vs
`getMask`), but run bison and check for new S/R conflicts. Regenerate with
`bison` directly (not `make parser`, which also runs flex), then
`make tksaoclean tksao ds9clean ds9`.

### 2.3 Tcl UI (`ds9/library/mask.tcl`)

Add a table frame `$w.masks` to `MaskDialog`, between the transparency
slider and the buttons. Columns:

| # | File | View | Color | Mark | Low | High | (phase 2: Move, Delete) |
|---|---|---|---|---|---|---|---|

- `#`: `ttk::label` with the index.
- File: `ttk::label` from `get mask file name N` (truncate/tooltip long paths).
- View: `ttk::checkbutton -variable mask(view,N) -command [list MaskRowView N]`.
- Color: `ColorMenuButton $f.color$N mask color,$N [list MaskRowColor N]`
  (same helper the load dialog and multicolor use).
- Mark: `ttk::combobox -values {zero nonzero nan nonnan range} -state readonly`,
  `<<ComboboxSelected>>` → `MaskRowMark N`. (Labels could match
  `MaskParamsDialog`'s Zero/Non-Zero/NAN/Non-NAN/Range menu — a
  menubutton of radiobuttons, as there, is the alternative.)
- Low/High: `ttk::entry -width 10`, applied on `<Return>` and `<FocusOut>`
  → `MaskRowRange N`; state `disabled` unless mark is `range`. Validate with
  `string is double`; on bad input restore from `get mask range N`.

Procs (mirroring multiframe.tcl):
- `MaskMakeRow f N`, `MaskClearRows f` (regexp on child names).
- `MaskRowView/Color/Mark/Range N` — guard on `imask(updating)`, send
  `$current(frame) mask N ...`, then `UpdateDS9`? No — a mask edit does not
  change anything outside the frame; just let `update(BASE)` redraw. Call
  `UpdateMaskDialog` only if needed to resync.
- `UpdateMaskDialog` — if the dialog exists and the frame is `base`: read
  `get mask count`; rebuild rows only when the count changed
  (`imask(rowcount)`); then refresh all `mask(*,N)` from the indexed getters
  under `imask(updating) 1`. Empty-state label ("No masks loaded") when 0.
  Call it from `UpdateMaskMenu` (already on the `UpdateDS9` path, so frame
  switches, loads and clears are all covered) and at the end of `MaskDialog`.
- Initialise `imask(rowcount) 0`, `imask(updating) 0` in `MaskDef`; reset
  `rowcount` in `MaskDestroyDialog` (multicolor does the same).
- Keep the per-mask state under `mask(...,N)` keys, but **exclude them from
  `pmask`/prefs and from `MaskBackup`'s `array get mask`** (backup.tcl:1092
  dumps the whole `mask` array — stale `view,N` keys would be harmless but
  noisy). Simplest: put row state in a separate array, e.g. `maskrow`.

`MaskParamsDialog` (pre-load) stays as is — it sets the defaults for the
mask about to be loaded. Optionally add a View checkbox there later.

### 2.4 XPA / SAMP / command line (`ds9/parsers/`)

taccle/fickle only — a plain `make ds9` regenerates. Add to `maskparser.tac`:

```
 | INT_ COLOR_ STRING_       {MaskCmdIndexed $1 color $3}
 | INT_ MARK_ mark           {MaskCmdIndexed $1 mark $3}
 | INT_ RANGE_ numeric numeric {MaskCmdIndexed $1 range "$3 $4"}
 | INT_ VIEW_ yesno          {MaskCmdIndexed $1 view $3}
```

and to `masksendparser.tac`: `COUNT_`, and `COLOR_ INT_`, `MARK_ INT_`,
`RANGE_ INT_`, `VIEW_ INT_`, `FILE_ INT_` (or `NAME_ INT_`). The mask
`.tac`/`.fcl` pair does **not** have `VIEW_`, `COUNT_` or `FILE_` yet — add
them (`%token` + `.fcl` keyword); fickle regen is safe, unlike flex.
`MaskCmdIndexed` validates the index against `get mask count` and reports
`Error` otherwise, then calls `UpdateMaskDialog`.

Note the existing command `mask` with no args opens the dialog, and
`ProcessMaskCmd` always calls `MaskDialog` — fine.

Docs: `ds9/doc/ref/command.html`, `xpa.html`, `samp.html` (mask sections) —
add the indexed forms. `ds9/doc/ref/framecmd.html` for the frame-level ones.

### 2.5 Backup / restore

Today a restored mask gets its **load-time** properties. After this change
it must get its **current** ones, including view.

- In `BackupFrameLoad`'s mask loop (`backup.tcl:437`), after each
  `BackupFrameLoadParam` for `.m$ii`, emit:
  ```
  $which mask $ii color [get mask color $ii]
  $which mask $ii mark  [get mask mark $ii]
  $which mask $ii range [get mask range $ii]
  $which mask $ii view  [get mask view $ii]
  ```
  This works for all three load paths (ASDF/XISF/generic) without touching
  them, because it runs after the load. The pre-load default block can stay
  (it's still needed so a failed indexed set degrades to the load-time look).
- Caveat: index `$ii` in the backup must equal the mask's index after
  restore. True as long as every `.mN` record restores exactly one mask —
  see the mosaic caveat in §3.

---

## 3. Gotchas found while reviewing

1. **Mosaic masks are N masks, not one.** Every `Frame::loadMosaic*Cmd` with
   `LayerType MASK` calls `loadMask()`, which *appends a new `FitsMask`*. So
   a mosaic mask loaded segment by segment (`mosaic wcs` per file, or a
   multi-extension `mosaic` load that the Tcl side loops over) shows up as
   several rows, and `get mask count` counts segments. For a
   `mosaic image` load (whole file at once) it is one `FitsMask` with
   several tiles in its context. Decide: (a) accept one row per segment
   (simplest, consistent with today's blend behavior — each segment is
   blended as its own mask today, which is arguably already a bug), or
   (b) make a mask-mosaic segment load append to the *last* mask's context
   (`loadMosaic` into `mask.tail()->context()` when the mode is a mosaic
   continuation). (b) is the right fix but touches load semantics; track it
   separately. Check how `.mN` loadParam records number mosaic segments
   before choosing — backup correctness in §2.5 depends on it.
2. **Failed load leaves a phantom mask.** `loadMask()` appends the `FitsMask`
   before `cc->load(...)` runs; on failure the empty mask stays in the list
   (`fillMask` returns a blank image for `fits==NULL`, so it's invisible) and
   `get mask count` is one too high. It would appear as an empty row and
   throw backup indexing off. Fix in `Frame::loadDone(rr)` (or each MASK
   branch): if `!rr`, extract and delete `mask.tail()`. Worth doing first,
   independent of this feature.
3. **`mask color` etc. don't redraw.** `Frame::maskColorCmd` (default
   setter) has no `update()`. Correct for a default, but if anyone expects
   `mask color red` to recolor the existing mask, it never did. Document
   the distinction in the help (§2.1).
4. **`mask clear` leaves `${frame}.mN` loadParam globals behind** (Tcl
   `MaskClear` only calls the frame). Harmless today because backup walks to
   `get mask count`, but a per-mask delete (phase 2) must renumber/unset
   them, or switch the backup to not rely on `.mN` ordering at all.
5. **List cursor.** `List::head()/next()` mutate a shared cursor; a new
   `findMask()` that uses them while some caller is iterating would corrupt
   that iteration. Use `begin()` + `FitsMask::next()`.
6. **RGB/3D frames**: menu entry is disabled (`UpdateMaskMenu`), but
   `MaskDialog` can still be reached by command line/XPA (`mask` command
   calls `MaskDialog` unconditionally). `UpdateMaskDialog` must cope with a
   non-`base` current frame (show empty table), and the base-class stubs
   must exist so `get mask color 1` on an RGB frame doesn't crash
   (Base default should set `TCL_ERROR` or return empty).
7. **Blend order is load order.** With per-row editing users will want to
   reorder; that's phase 2 (`mask N up|down`) and changes rendering because
   the head is the backdrop.

---

## 4. Phasing

**Phase 1 (this feature)**
1. Fix phantom mask on failed load (gotcha 2) + test.
2. `FitsMask` setters + `view_`; `Frame` indexed set/get commands;
   visible-only render loop; `parser.Y` rules (bison only).
3. `maskparser.tac` / `masksendparser.tac` indexed forms.
4. Table in `MaskDialog` + `UpdateMaskDialog`.
5. Backup emits current per-mask props.
6. Docs.
7. Tests (`Tests/`, separate git repo): new `Tests/mask.sh` or extend
   `color.sh`'s mask block — load two masks, `xpaset mask 2 color blue`,
   `xpaget mask color 2`, `mask 1 view no` and compare `saveimage png`
   sha256 against a one-mask render; backup/restore round trip preserves
   color+view; bad index errors; `get mask count` after a failed load.

**Phase 2** (done)
- Per-mask delete / up / down (C++ + table buttons + `.mN` renumbering).
- Not doing (user, 2026-12-19): mosaic-mask-as-one-mask (gotcha 1 stays:
  one row per tile), and per-mask transparency/blend (frame-wide stays).

**Logicaland mark** (done, after phase 2)
- New mark for bit-flag masks (JWST/Roman DQ): a pixel is marked when
  `(value & bits) != 0`. User decision (2026-12-19): the bits are **part
  of the mark** -- `mask mark logicaland <bits>`, `mask <n> mark
  logicaland <bits>`, and `get mask mark [<n>]` returns `logicaland
  <bits>`. Bits are optional in a set (the current ones are kept); default
  1. Internally the mark and bits stay separate (`mask(mark)` is one word
  for the menus; `mask(bits)`, `FitsMask::bits_`, `Frame::maskBits`).
- Pixels are read with `getValueDouble`, not the float the other marks
  use, so 2^31+1 keeps bit 0. `FitsMask::toBits()` converts: negatives
  keep their two's complement bits (signed 32/64-bit sign bit), NaN -> 0.
- Needed a `lex.L` change: the new `logicaland` keyword, and the INT rule
  now returns REAL for integers outside `int` (it used `atoi`, so 2^31,
  bit 31, overflowed). `lex.C` regenerated with the characterized-churn
  recipe (AGENTS.md): what remains against fresh flex output is exactly
  the no-op churn.
- Bits in commands are decimal `INT_` only: a `STRING_` alternative would
  swallow the next `-option` on the command line. The dialog and table
  entries also accept hex (`0x6`, normalized to decimal). A non-integer
  bits word (`mask 1 mark logicaland x4`) is an error, but the mark still
  changes to logicaland with the old bits, as other trailing-junk
  commands do (the `mask STRING_` rule accepts and errors).
- Not done: 64-bit values above 2^53 lose low bits through the double.

---

## 5. Files touched (phase 1)

- `tksao/frame/fitsmask.h`, `fitsmask.C`
- `tksao/frame/base.h` (virtual stubs)
- `tksao/frame/frame.h`, `frame.C`, `frameload.C` (phantom fix)
- `tksao/frame/parser.Y` → regenerated `parser.C`/`parser.H` (bison 2.3 only)
- `ds9/library/mask.tcl`
- `ds9/library/backup.tcl`
- `ds9/parsers/maskparser.tac`, `masksendparser.tac` (+ `.fcl` if tokens missing)
- `ds9/doc/ref/command.html`, `xpa.html`, `samp.html`
- `Tests/` (separate repo)
