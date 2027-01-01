# The STC-S corpus

Each document is an STC-S description in `<name>.stcs`, read by an StcsChan and held to the expectation files beside it.
The C library's tree, `ast_tester/fixtures/stcs/`, is the source of the files: the C library writes them, and the Rust port of AST, at `crates/starlink-ast/tests/fixtures/stcs/`, and the Java port copy them byte for byte.
Two programs check them: `ast_tester/check_stcs_corpus.c`, one `stcs_corpus_<name>` ctest for each document, checks the C library, and `crates/starlink-ast/tests/test_stcschan_corpus.rs` checks the Rust port.

## Layout

`corpus.txt` has one row per document, its fields separated by white space, with `#` starting a comment that runs to the end of the line:

```text
<name> moc=<order>|moc=- stcs=yes|no|- [indent]
```

- `moc=<order>`: the document's MOC at that HEALPix order is compared with the CDS crates' bracket.
  The `<name>.moc` file is the CDS overlap set, the MOC the `moc` Rust crate's `stcs2moc` makes, and `<name>.fullin.moc` is the CDS full-in set, the cells the CDS crates find fully inside the region.
  The Rust port's `write_expectations` writes both.
  The port's Moc, made at that order from the document's region, must contain every cell of the full-in set and lie within the overlap set, both exactly.
  `moc=-`: it is not, because the reader rejects the document or the `moc` crate refuses it (the comment says why).
- `stcs=yes|no|-`: whether the CDS `stc-s` Rust crate parses the document by the IVOA grammar; a `no` names the grammar point in the comment, and `-` means the crate has not checked the document yet.
- `indent`: the document is also written back with Indent set at the default StcsLength, as `<name>.out-indent`.

The C checker reads the name and the `indent` field; the `moc` and `stcs` fields are for the Rust port's checks against the CDS crates.
A row written from C carries `moc=- stcs=-` until the Rust port fills the two fields in, with the `.moc` and `.fullin.moc` files.

The expectation files of a document the reader rejects:

- `<name>.error`: the C name of the error code (such as `AST__BADIN`) on its first line, and the message on its second.

Those of any other document:

- `<name>.native`: the Native dump of what the document reads to with StcsArea, StcsCoords and StcsProps all set, a KeyMap holding `AREA`, `COORDS` and `PROPS` where the document has them.
- `<name>.props.native`: the Native dump of the properties KeyMap the document reads to with StcsProps alone.
- `<name>.warnings`: the warnings of the read with all three attributes set, at ReportLevel 3, one per line; the file is empty when there are none.
- `<name>.out`: the text an StcsChan writes for that object with Indent 0 and StcsLength 70, each line as the sink receives it, trailing space included, followed by a newline.
- `<name>.out-20`: the same written with Indent 1 and StcsLength 20; StcsLength is ignored when Indent is zero, so this variant is written with Indent set.
- `<name>.out-indent`, for a row that says `indent`: the same written with Indent 1 and StcsLength 70.
- `<name>.write-warnings`, for a document whose writes give warnings: those warnings, at ReportLevel 3, one per line, which each of the writes above gives; a document without this file is written without a warning.

And of a document with `moc=<order>`:

- `<name>.moc`: the MOC the CDS `moc` crate's `stcs2moc` makes from the document at that order, in its ASCII form and nothing else, so Aladin and MOCPy read it.
- `<name>.fullin.moc`: the cells the CDS crates find fully inside the document's region at that order, in the same ASCII form, written by the Rust port with the `.moc` file.

The dumps use the extension `.native`, not `.ast`, because every `.ast` file in the fixture tree is taken for a transform fixture by the transform oracle's coverage test.

## Comparison

A document reads as its expectations when its read fails with the error in its `.error` file, or when its dumps match its `.native` and `.props.native` files and its warnings match its `.warnings` file.
The C checker takes the message of an `.error` file to be the first one the error reporting receives after the context message that names the calling routine.

A document writes as its expectations when the text written for the object it reads to is its `.out`, `.out-20` and, where the row says `indent`, `.out-indent` file, each write writes one object, and each gives the warnings of its `.write-warnings` file, or none.
Each of those texts must also read back to an object that is written, at Indent 0 and StcsLength 70, as the `.out` text.
The dump of that object is not compared with `.native`, as it differs in C as in the port: the written text holds the words the writer supplies by default, such as `TOPOCENTER`, which the properties KeyMap then records.

The texts are compared by one rule on every platform: every numeric token by AST's own `astEQUAL` tolerance, `|a-b| <= max(1e5 (|a|+|b|) DBL_EPSILON, 1e-12)`, as `compare_dumps.c` implements it, and every other token, and the white space between tokens, exactly, trailing spaces and the final newline included.
The files cannot be byte-exact on any platform in particular: they were captured on glibc 2.34, and the glibc 2.39 of Ubuntu 24.04 rounds some libm results differently in the last digit, the worst drift seen being a relative 2e-12 in the uncertainty boxes derived from an Error sub-phrase, which four units in the last place and a relative 1e-13 both reject.
Each line is split on single spaces, so that a doubled or trailing space is a difference everywhere.
The Rust and Java ports adopt the same rule when they copy the tree; until they do, their checkers may differ from this one in the tolerance they allow a number.
The warnings and the error messages are compared exactly.

Two documents are checked for what they do instead, each listed by name with the reason in both programs.
`timeinterval-allsky`, in `WRITES_NOTHING_EXCLUDED`, writes no object, so its `.out` files are empty and it is not read back; its writes still give the warnings of its `.write-warnings` file.
`position`, in `READ_BACK_EXCLUDED`, writes text the reader rejects, and that text must still fail to read with `AST__BADIN`.
Each program fails when either document starts to behave like the others.

For a document with `moc=<order>`, the Rust port checks that AST's Moc at the row's order, made from the Region the document reads to with StcsArea alone with MinOrder equal to MaxOrder, contains every cell of the `.fullin.moc` file and lies within the `.moc` file, both exactly, since a cell whose center is inside overlaps the region and a cell fully inside has its center inside.
The CDS crates must also give the cells of the two files, so that a change in the cells they choose is seen.
A document whose Moc falls outside those bounds is listed, with the reason, in `CDS_MOC_EXCLUDED` in `test_stcschan_corpus.rs`.
Every row with `stcs=yes` whose area AST can make a Moc of is also compared cell for cell, at its `moc` order or at order 8, with a center-rule oracle in `tests/common/stcs_oracle.rs`, which evaluates the document's shapes with plain spherical geometry at the center of every HEALPix cell; the four AllSky rows and `position`, a PointList with no area, are excluded by name in `CENTER_RULE_EXCLUDED` because C makes their Moc empty.

## Notes on documents

- `time-identifier` starts its time sub-phrase with the identifier `Time`, which crashed the C library before `timeid = TIME_ID;` in `ReadProps` was moved out of the comment that held it (`stcschan.c`, 3 December 2026).
- `timeinterval-allsky` reads to an Interval whose sky axes are unbounded, which the C library cannot write as a PositionInterval, so it writes nothing, with a warning for each limit of the first axis.
- `position` is written with its position twice, `Position ICRS TOPOCENTER 10 20 10 20`, which the reader rejects.
- A redshift sub-phrase at the end of a document never ends with a unit or with `VELOCITY` or `REDSHIFT`, and no document has `SPHER3` or `UNITSPHER` after its frame, as the C library crashes on each.

## Regenerating

The expectation files other than the `.moc` and `.fullin.moc` files are written by the C library, with the `--write` option of `check_stcs_corpus`:

```shell
cmake --build build-dev --target regen_stcs_corpus
build-dev/ast_tester/check_stcs_corpus --write ast_tester/fixtures <name>
```

The first recaptures every row, going on past a row whose capture fails and naming the failed rows at the end; the second recaptures one row.
Each writes the row's files into the source tree, removes a file that no longer applies, and then checks the row as the ctest would, so a capture that disagrees with itself fails on the spot.
Neither writes `.moc` files or `corpus.txt`: a new document gets its row by hand, with `moc=- stcs=-` until the Rust port supplies the `.moc` and `.fullin.moc` files and the two fields from the CDS crates.
The Rust port writes the `.moc` and `.fullin.moc` files from the CDS crates, in the superproject, with:

```shell
STCS_CORPUS_WRITE=1 cargo test -p starlink-ast --test regions \
    test_stcschan_corpus::write_expectations -- --ignored
```
A regenerated file that differs from the committed one is a change in what the reader or the writer does, to be explained before it is committed, and the Rust and Java ports take the committed files as they are.
