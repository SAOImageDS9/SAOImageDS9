#  Copyright (C) 2026
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

# TIFF import. A TIFF loads through fitsy's FitsTiff, the frame's
# `load tiff', whenever that reader can load it: the samples at the depth
# they were stored (1-16 bit, 32 bit, float, ...). Grayscale, or RGB: an
# RGB frame takes R, G and B into its three channels, any other frame one
# luminance plane. A stack of same-size pages loads as a cube; slice mode
# loads directory 0 only.
#
# A file FitsTiff refuses (palette, YCbCr/JPEG, CMYK and similar colour
# models, multi-band grayscale) falls back to tkimg through a Tk photo
# image, as GIF/JPEG/PNG do: 8 bits per channel, colour images into an
# RGB frame, first page only. The photo path has no mask load, so a mask
# of such a file is refused.

proc TIFFNative {fn} {
    if {[catch {fitsy tiff loadable $fn} rr]} {
	return 0
    }
    return [lindex $rr 0]
}

# stdin and XPA/SAMP data arrive as bytes; libtiff wants a file
proc TIFFTempFile {data} {
    global ds9

    set dir $ds9(tmpdir)
    if {$dir == {}} {
	set dir [pwd]
    }
    set fn [file join $dir "ds9tiff[pid][clock microseconds].tif"]
    if {[catch {
	set ch [open $fn w]
	fconfigure $ch -translation binary -encoding iso8859-1
	puts -nonewline $ch $data
	close $ch
    }]} {
	return {}
    }
    return $fn
}

proc TIFFIsStdin {fn} {
    return [expr {[string range $fn 0 4] == "stdin" ||
		  [string range $fn 0 4] == "STDIN" ||
		  [string range $fn 0 0] == "-"}]
}

# Load path natively; fn is the name the frame shows (stdin, or the
# original name of XPA/SAMP data). Returns 1 on success.
proc TIFFLoadNative {path fn mode layer} {
    global loadParam

    set loadParam(file,type) tiff
    set loadParam(file,mode) $mode
    set loadParam(load,type) alloc
    set loadParam(load,layer) $layer
    set loadParam(file,name) $fn
    set loadParam(file,fn) $path

    if {![ProcessLoad]} {
	return 0
    }
    # WCS from AVM/XMP tags, as for a photo load. Not for a mask layer:
    # AVMLoadPhoto works on the frame's own image and would replace the
    # science tile's WCS and tags with the mask's.
    global current
    if {$layer != {mask}} {
	AVMLoadPhoto [AVMReadFile $path]
	MosaicWCSCheckPending $current(frame) $mode
    }
    return 1
}

proc TIFFNoMask {} {
    Error "[msgcat::mc {Unable to load}] TIFF: [msgcat::mc {a mask needs the full-depth reader, and this file can only be read as a photo}]"
}

proc ImportTIFFFile {fn mode {layer {}}} {
    if {[TIFFIsStdin $fn]} {
	fconfigure stdin -translation binary -encoding iso8859-1
	set path [TIFFTempFile [read stdin]]
	if {$path == {}} {
	    Error [msgcat::mc {An error has occurred while loading}]
	    return
	}
	ImportTIFFAlloc $path stdin $mode $layer
	file delete -force $path
	return
    }

    if {![TIFFNative $fn]} {
	if {$layer == {mask}} {
	    TIFFNoMask
	    return
	}
	ImportPhotoFile $fn $mode
	return
    }

    if {[TIFFLoadNative $fn $fn $mode $layer]} {
	RecentAdd tiff $fn mode $mode layer $layer
    }
}

# path holds the bytes; fn is the name to show (SAMP, stdin, XPA data)
proc ImportTIFFAlloc {path fn mode {layer {}}} {
    if {![TIFFNative $path]} {
	if {$layer == {mask}} {
	    TIFFNoMask
	    return 0
	}
	ImportPhotoAlloc $path $fn $mode
	return 1
    }
    return [TIFFLoadNative $path $fn $mode $layer]
}

# XPA data on a channel. Returns 0, having loaded nothing, when the
# channel is empty (`xpaset -p ds9 tiff foo.tif' names a file instead).
proc ImportTIFFSocket {ch fn mode {layer {}}} {
    fconfigure $ch -translation binary -encoding iso8859-1
    set data [read $ch]
    if {$data == {}} {
	return 0
    }
    set path [TIFFTempFile $data]
    if {$path == {}} {
	return 0
    }
    set rr [ImportTIFFAlloc $path $fn $mode $layer]
    file delete -force $path
    return $rr
}

# Process Cmds

proc ProcessTIFFCmd {varname iname ch fn} {
    upvar $varname var
    upvar $iname i

    global parse
    set parse(ch) $ch
    set parse(fn) $fn

    tiff::YY_FLUSH_BUFFER
    tiff::yy_scan_string [lrange $var $i end]
    tiff::yyparse
    incr i [expr $tiff::yycnt-1]
}

proc TIFFCmdLoad {param opts} {
    global parse

    set mode {}
    set layer {}
    foreach oo $opts {
	switch -- $oo {
	    slice {set mode slice}
	    mask {set layer mask}
	}
    }

    if {$parse(ch) != {}} {
	# xpa
	global tcl_platform
	switch $tcl_platform(os) {
	    Linux -
	    {Windows NT} -
	    Darwin {
		if {![ImportTIFFSocket $parse(ch) $param $mode $layer]} {
		    InitError xpa
		    ImportTIFFFile $param $mode $layer
		}
	    }
	}
    } else {
	# comm
	if {$parse(fn) != {}} {
	    ImportTIFFAlloc $parse(fn) $param $mode $layer
	} else {
	    ImportTIFFFile $param $mode $layer
	}
    }
    FinishLoad
}
