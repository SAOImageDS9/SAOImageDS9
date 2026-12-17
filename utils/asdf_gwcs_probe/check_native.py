"""Run against a built DS9 with bin/ on PATH and a working display.

    PATH="$PWD/bin:$PATH" python3 utils/asdf_gwcs_probe/check_native.py

Uses only the Python standard library. Fixtures are built directly so even
noncanonical YAML and deliberately invalid byte orders can be exercised.
"""
from pathlib import Path
import os
import struct
import subprocess
import tempfile
import time
import zlib


def fixture(path, tree, pixels, compress=False):
    body = zlib.compress(pixels) if compress else pixels
    header = struct.pack(">4sHI4sQQQ16x", b"\xd3BLK", 48, 0,
                         b"zlib" if compress else b"", len(body), len(body), len(pixels))
    preamble = "#ASDF 1.0.0\n%YAML 1.1\n%TAG ! tag:stsci.edu:asdf/\n--- !core/asdf-1.1.0\n"
    path.write_bytes((preamble + tree + "\n...\n").encode() + header + body)


def check(folder, title):
    def xpa(*args, script=None):
        result = subprocess.run(args, input=script, text=True, capture_output=True,
                                timeout=15)
        if result.returncode or result.stderr:
            raise RuntimeError(result.stderr)
        return result.stdout.strip()

    def load(path):
        xpa("xpaset", "-p", title, "frame", "new")
        xpa("xpaset", "-p", title, "asdf", str(path))

    def pixels():
        return [int(xpa("xpaget", title, "data", "image", str(x), str(y), "1", "1", "yes"))
                for y in (1, 2) for x in (1, 2)]

    def tcl(script):
        # Return Tcl errors (including widget binding failures) to the test.
        source = folder / "check.tcl"
        source.write_text(script)
        output = folder / "result"
        output.write_text("")
        xpa("xpaset", title, "tcl", script=f"""set chTest [open {{{output}}} w]
if {{[catch {{source {{{source}}}}} resultTest]}} {{puts $chTest $::errorInfo}} else {{puts $chTest $resultTest}}
close $chTest
set ::errorInfo {{}}
""")
        result = output.read_text().strip()
        assert result == "ok", result

    samples = Path(__file__).resolve().parent / "sample_data"
    for sample in sorted(samples.glob("*.asdf")):
        tcl(f"set sample {{{sample.as_posix()}}}\n" + r'''
set tree [AsdfTree $sample]
set probeWcs [AsdfExtractWcsText $tree $sample {wcs_l2 coordinate_distortion_transform}]
if {$probeWcs eq {} || [llength [fitsy asdf coefficients $probeWcs]]} {error "unresolved WCS in $sample"}
return ok
''')
    path = folder / "image.asdf"
    for order, prefix in (("big", ">"), ("little", "<")):
        for spelling in (order, f'"{order}"', f"{order} # comment"):
            fixture(path, f'''"data": &science !core/ndarray-1.1.0
  shape: [2, 2]
  byteorder: {spelling}
  datatype: int16
  source: 0''', struct.pack(prefix + "4h", 1, 2, -32768, 32767))
            load(path)
            assert pixels() == [1, 2, -32768, 32767]
            tcl(r'''
set fn $asdf(file,$current(frame))
set yaml [AsdfResolveNdarrays [AsdfTree $fn] $fn]
if {[string first {data: [[1, 2], [-32768, 32767]]} $yaml] < 0} {error $yaml}
return ok
''')

    for field in ("", "byteorder: typo, "):
        fixture(path, "data: !core/ndarray-1.1.0 {" + field +
                "datatype: int16, source: 0, shape: [2, 2]}", bytes(8))
        try:
            load(path)
        except RuntimeError as exc:
            assert "byteorder" in str(exc), exc
        else:
            raise AssertionError("invalid byte order accepted")
        tcl(f"set badFile {{{path}}}\n" + '''
if {![catch {AsdfResolveNdarrays [AsdfTree $badFile] $badFile} msg] ||
    ![string match *byteorder* $msg]} {error "expected byteorder error, got $msg"}
return ok
''')

    fixture(path, '''data: !core/ndarray-1.1.0 {source: 0, shape: [2, 2, 2], datatype: int8, byteorder: little}
info:
  nested:
    deep:
      prefix: "λ"
      note: "find me"''', bytes([128, 255, 0, 127, 1, 2, 3, 4]), True)
    load(path)
    assert xpa("xpaget", title, "fits", "bitpix") == "16"
    assert pixels() == [-128, -1, 0, 127]
    xpa("xpaset", "-p", title, "scale", "mode", "minmax")
    assert xpa("xpaget", title, "scale", "limits").split() == ["-128", "127"]
    xpa("xpaset", "-p", title, "cube", "2")
    assert xpa("xpaget", title, "scale", "limits").split() == ["1", "4"]
    path.unlink()  # The viewer must use the cached frame snapshot.
    tcl(r'''
set f $current(frame)
DisplayAsdfHeader $f
upvar #0 asdfhdr-$f hdr
set hdr(search) {find me}
AsdfHeaderTreeSearch asdfhdr-$f 0
set id [lindex [$hdr(tv) selection] 0]
if {[$hdr(tv) item $id -text] ne "note"} {error "search missed nested value"}
# Capture the command without touching the user's clipboard.
rename clipboard savedClipboard
proc clipboard {op args} {
    if {$op eq "append"} {set ::copied [lindex $args end]}
}
try {
    AsdfHeaderTreeCopy asdfhdr-$f
    if {$::copied ne {note: "find me"}} {error "incorrect source range: $::copied"}
} finally {
    rename clipboard {}
    rename savedClipboard clipboard
}
AsdfHeaderTreeOpen asdfhdr-$f 1
AsdfHeaderTreeOpen asdfhdr-$f 0
if {[SimpleTextContents asdfhdr-$f] ne [AsdfGetTree $f]} {error "wrong save contents"}
AsdfHeaderText $f
AsdfDestroyHeader $f
if {[winfo exists .asdfhdr-$f] || [winfo exists .asdf-$f]} {error "header still open"}
set entries {{roman/data/mask 1 bool8 little {2 2} {} {} 8}
             {roman/data 0 int16 big {2 2} {} {} 16}
             {roman/other 2 float32 big {3 3 3} {} {} -32}}
set rows [AsdfLoadableArrays $entries]
after 250 {.asdftree.buttons.ok invoke}
after 3000 {if {[winfo exists .asdftree]} {.asdftree.buttons.cancel invoke}}
set choice [AsdfArrayTreeDialog $entries $rows Test]
if {$choice ne "roman/data"} {error "unexpected choice $choice"}
return ok
''')

    # Inline arrays: listed, picked and loaded like block arrays.
    fixture(path, '''data: !core/ndarray-1.1.0 {source: 0, shape: [2, 2], datatype: int16, byteorder: big}
small: !core/ndarray-1.0.0
  data:
  - [1, -2]
  - [-128, 127]
  datatype: int8
  shape: [2, 2]
bare: !core/ndarray-1.0.0 [[1.5, 2], [3, .nan]]
holes: !core/ndarray-1.0.0
  data:
  - [7, null]
  - [~, 9]
  datatype: int32
  shape: [2, 2]
ragged: !core/ndarray-1.0.0 [[1, 2], [3]]
vec: !core/ndarray-1.0.0 [1, 2, 3]''', struct.pack(">4h", 10, 20, 30, 40))
    tcl(f"set inlineFile {{{path}}}\n" + r'''
set entries [AsdfArrays $inlineFile]
set got {}
foreach e $entries {lappend got [lrange $e 0 4] [lindex $e end]}
set want {{data 0 int16 big {2 2}} 16 {small -1 int8 little {2 2}} 16
          {bare -1 float64 little {2 2}} -64 {holes -1 int32 little {2 2}} 32
          {vec -1 int64 little 3} 64}
if {$got ne [list {*}$want]} {error "inline enumeration: $got"}
set rows [AsdfLoadableArrays $entries]
after 250 {
    .asdftree.ed.tree selection set small
    .asdftree.buttons.ok invoke
}
after 3000 {if {[winfo exists .asdftree]} {.asdftree.buttons.cancel invoke}}
set choice [AsdfArrayTreeDialog $entries $rows Test]
if {$choice ne "small"} {error "unexpected inline choice $choice"}
return ok
''')
    xpa("xpaset", "-p", title, "frame", "new")
    xpa("xpaset", "-p", title, "asdf", f"{path}:small")
    assert xpa("xpaget", title, "fits", "bitpix") == "16"
    assert pixels() == [1, -2, -128, 127]
    xpa("xpaset", "-p", title, "asdf", f"{path}:holes")
    values = [xpa("xpaget", title, "data", "image", str(x), str(y), "1", "1", "yes")
              for y in (1, 2) for x in (1, 2)]
    assert values == ["7", "blank", "blank", "9"], values
    xpa("xpaset", "-p", title, "asdf", f"{path}:bare")
    values = [xpa("xpaget", title, "data", "image", str(x), str(y), "1", "1", "yes")
              for y in (1, 2) for x in (1, 2)]
    assert values == ["1.5", "2", "3", "nan"], values

    # Views: offset and strides select elements of a shared block. The
    # block is int16 0..15 as a 4x4 big endian image.
    def view(shape, extra):
        return (f"!core/ndarray-1.1.0 {{source: 0, datatype: int16, byteorder: big, "
                f"shape: {shape}{extra}}}")
    fixture(path, "\n".join([
        "data: " + view("[4, 4]", ""),
        "flip: " + view("[4, 4]", ", offset: 6, strides: [8, -2]"),
        "sub: " + view("[2, 2]", ", offset: 10, strides: [8, 2]"),
        "bcast: " + view("[2, 2]", ", strides: [0, 2]"),
        "outside: " + view("[2, 2]", ", offset: 30, strides: [8, 2]"),
        "subm: !core/ndarray-1.1.0",
        "  {source: 0, datatype: int16, byteorder: big, shape: [2, 2], offset: 10, strides: [8, 2],",
        "   mask: !core/ndarray-1.1.0 {source: 0, datatype: uint8, shape: [2, 2],",
        "     byteorder: big, offset: 1, strides: [8, 2]}}",
    ]), struct.pack(">16h", *range(16)))
    for name, want in (("flip", [3, 2, 7, 6]), ("sub", [5, 6, 9, 10]),
                       ("bcast", [0, 1, 0, 1])):
        xpa("xpaset", "-p", title, "asdf", f"{path}:{name}")
        assert pixels() == want, (name, pixels())
    xpa("xpaset", "-p", title, "asdf", f"{path}:subm")
    values = [xpa("xpaget", title, "data", "image", str(x), str(y), "1", "1", "yes")
              for y in (1, 2) for x in (1, 2)]
    assert values == ["5", "blank", "blank", "blank"], values
    try:
        xpa("xpaset", "-p", title, "asdf", f"{path}:outside")
    except RuntimeError as exc:
        assert "outside its block" in str(exc), exc
    else:
        raise AssertionError("out of range view accepted")
    # A command line load of a file with no default array and several
    # loadable ones asks with the picker; XPA (above, via load()) does not.
    fixture(path, "\n".join([
        "left: " + view("[2, 2]", ""),
        "right: " + view("[2, 2]", ", offset: 8"),
    ]), struct.pack(">16h", *range(16)))
    tcl(f"set twoFile {{{path}}}\n" + r'''
after 250 {
    .asdftree.ed.tree selection set right
    .asdftree.buttons.ok invoke
}
after 3000 {if {[winfo exists .asdftree]} {.asdftree.buttons.cancel invoke}}
set got [AsdfCommandLineName $twoFile]
if {$got ne "$twoFile:right"} {error "command line pick: $got"}
after 250 {.asdftree.buttons.cancel invoke}
if {[AsdfCommandLineName $twoFile] ne {}} {error "cancel did not skip the load"}
if {[AsdfCommandLineName $twoFile:left] ne "$twoFile:left"} {error "named path prompted"}
return ok
''')
    try:
        xpa("xpaset", "-p", title, "asdf", str(path))
    except RuntimeError as exc:
        assert "no default array" in str(exc), exc
    else:
        raise AssertionError("XPA load without a default array did not fail")

    tcl(r'''
set text "c: !core/ndarray-1.1.0 {source: 0, datatype: int16, byteorder: big, shape: \[2\], strides: \[4\]}"
if {![catch {fitsy asdf coefficients $text} msg] || ![string match *view* $msg]} {
    error "expected GWCS view refusal, got $msg"
}
return ok
''')


if __name__ == "__main__":
    name = f"ASDFCheck{os.getpid()}"
    with tempfile.TemporaryDirectory() as tmp:
        app = subprocess.Popen(["ds9", "-title", name, "-prefs", "auto", "recovery", "no"])
        try:
            for _ in range(60):
                if subprocess.run(["xpaaccess", name], stdout=subprocess.PIPE).stdout.strip() == b"yes":
                    break
                time.sleep(.25)
            else:
                raise RuntimeError("DS9 failed to register")
            check(Path(tmp), name)
        finally:
            subprocess.run(["xpaset", "-p", name, "exit"], timeout=10)
            app.wait(timeout=10)
    print("ASDF reader, coefficient, header, picker, inline and view checks passed")
