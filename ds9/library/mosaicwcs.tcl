#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

# The `which' to give `wcs replace/append/reset' for the tile loaded last:
# its first slice. Those commands count slices across every tile
# (Base::findAllFits), not tiles, so this is the frame's image count less
# the slices per tile, plus one - 1 for a plain image or cube, the tile
# count for a mosaic of 2-D tiles. A WCS attached after the load (ASDF,
# AVM) has to go to this tile: a fixed 1 would overwrite tile 1's WCS.
proc LoadedTileWhich {frame} {
    set slices 1
    for {set ii 2} {$ii < 9} {incr ii} {
	set dd [$frame get fits depth $ii]
	if {$dd > 1} {
	    set slices [expr {$slices*$dd}]
	}
    }
    set which [expr {[$frame get fits count] - $slices + 1}]
    if {$which < 1} {
	set which 1
    }
    return $which
}

# A WCS mosaic tile with no WCS in the mosaic's system is no longer a
# failed load - which used to unload every tile - but is placed unaligned
# and left pending until a WCS arrives (Context::processMosaicKeywords).
# Say so, since it is drawn in the wrong place. mode is loadParam's
# file,mode: {mosaic <sys>} or {mosaic image <sys>}; iraf and wfpc2
# mosaics are placed by keywords, not WCS, and are left alone.
proc MosaicWCSCheckPending {frame mode} {
    if {$frame == {} || [lindex $mode 0] != {mosaic}} {
	return
    }
    set sys [lindex $mode end]
    if {![string match wcs* $sys]} {
	return
    }
    if {![$frame has wcs mosaic]} {
	Warning "[msgcat::mc {Mosaic: a tile has no WCS in}] $sys [msgcat::mc {and is shown unaligned}]"
	return
    }

    # A tile placed only approximately: its distortion mesh hit the size
    # cap above tolerance (approx, error in pixels), or no mesh could be
    # built and its single best affine is used (fallback).
    if {[catch {$frame get wcs mosaic} places]} {
	return
    }
    set msg {}
    set ii 0
    foreach pp $places {
	incr ii
	lassign $pp kind err
	switch $kind {
	    approx {
		lappend msg "[msgcat::mc {tile}] $ii: [msgcat::mc {placed to within}] [format %.2g $err] [msgcat::mc {pixels}]"
	    }
	    fallback {
		lappend msg "[msgcat::mc {tile}] $ii: [msgcat::mc {distortion not modeled, placed by a single affine}]"
	    }
	}
    }
    if {$msg != {}} {
	Warning "[msgcat::mc {Mosaic: a tile is placed only approximately}]\n[join $msg \n]"
    }
}

# `mosaic <sys>' when mode is a mosaic mode, else nothing: what the asdf
# and xisf frame commands take between `load <type>' and the name. Their
# loadParam(file,mode) can also hold modes that only backup reads.
proc LoadMosaicMode {mode} {
    if {[lindex $mode 0] == {mosaic}} {
	return $mode
    }
    return {}
}

# The format of a file named as a WCS mosaic tile, from its first bytes:
# asdf, xisf, tiff, photo (PNG, JPEG, GIF) or fits. FITS is the default,
# and covers anything that is not a plain readable file - FITS's own
# file[ext] syntax, stdin, a URL - since that is what `mosaic wcs' has
# always read. ASDF and XISF names may carry a `:<array>' or `:<image>'
# selector (AsdfSplitPath).
proc MosaicWCSFileType {fn} {
    if {![file isfile $fn]} {
	lassign [AsdfSplitPath $fn] base key
	if {$key eq {} || ![file isfile $base]} {
	    return fits
	}
	set fn $base
    }
    if {[catch {open $fn rb} ch]} {
	return fits
    }
    set magic [read $ch 8]
    close $ch

    if {[string range $magic 0 4] eq {#ASDF}} {
	return asdf
    }
    if {$magic eq {XISF0100}} {
	return xisf
    }
    set m4 [string range $magic 0 3]
    if {$m4 eq "II*\x00" || $m4 eq "MM\x00*"} {
	return tiff
    }
    if {$m4 eq "\x89PNG" || [string range $magic 0 1] eq "\xff\xd8" ||
	[string range $magic 0 3] eq {GIF8}} {
	return photo
    }
    return fits
}

# Loads a WCS mosaic tile that is not FITS through its own format's
# loader, with mode {mosaic <sys>}. Returns 1 if it was one (loaded or
# not), 0 for FITS, which the caller loads. path is the file to read, fn
# the name to show (they differ for SAMP and XPA data).
proc LoadMosaicWCSOther {path fn layer sys} {
    set mode [list mosaic $sys]
    switch -- [MosaicWCSFileType $path] {
	asdf {LoadAsdfFile $path $layer $mode}
	xisf {LoadXisfFile $path $layer $mode}
	tiff {
	    if {$path eq $fn} {
		ImportTIFFFile $path $mode $layer
	    } else {
		ImportTIFFAlloc $path $fn $mode $layer
	    }
	}
	photo {
	    if {$layer == {mask}} {
		Error "[msgcat::mc {Unable to load}] $fn: [msgcat::mc {a photo cannot be a mask}]"
	    } elseif {$path eq $fn} {
		ImportPhotoFile $path $mode
	    } else {
		ImportPhotoAlloc $path $fn $mode
	    }
	}
	default {return 0}
    }
    return 1
}

proc LoadMosaicWCSFile {fn layer sys} {
    global loadParam

    if {[LoadMosaicWCSOther $fn $fn $layer $sys]} {
	return
    }

    set loadParam(file,type) fits
    set loadParam(file,mode) [list mosaic $sys]
    set loadParam(load,type) mmapincr
    set loadParam(file,name) $fn
    set loadParam(load,layer) $layer

    ConvertFitsFile
    if {[ProcessLoad]} {
	RecentAdd mosaicwcs $fn layer $layer sys $sys
    }
}

proc LoadMosaicWCSAlloc {path fn layer sys} {
    global loadParam

    if {[LoadMosaicWCSOther $path $fn $layer $sys]} {
	return
    }

    set loadParam(file,type) fits
    set loadParam(file,mode) [list mosaic $sys]
    set loadParam(load,type) allocgz
    set loadParam(file,name) $fn
    set loadParam(file,fn) $path
    set loadParam(load,layer) $layer

    ProcessLoad
}

proc LoadMosaicWCSSocket {sock fn layer sys} {
    global loadParam

    set loadParam(file,type) fits
    set loadParam(file,mode) [list mosaic $sys]
    set loadParam(load,type) socketgz
    set loadParam(file,name) $fn
    set loadParam(socket,id) $sock
    set loadParam(load,layer) $layer

    return [ProcessLoad 0]
}

proc SaveMosaicWCSFile {fn opt} {
    global current

    if {$fn == {} || $current(frame) == {}} {
	return
    }
    if {![$current(frame) has fits]} {
	return
    }
 
    if {$opt == {}} {
	set opt 1
    }

    $current(frame) save fits mosaic file "\{$fn\}" $opt
}

proc SaveMosaicWCSSocket {sock opt} {
    global current

    if {$current(frame) == {}} {
	return
    }
    if {![$current(frame) has fits]} {
	return
    }

    if {$opt == {}} {
	set opt 1
    }

    $current(frame) save fits mosaic socket $sock $opt
}

proc ProcessMosaicWCSCmd {varname iname sock fn} {
    upvar $varname var
    upvar $iname i

    global parse
    set parse(sock) $sock
    set parse(fn) $fn

    mosaicwcs::YY_FLUSH_BUFFER
    mosaicwcs::yy_scan_string [lrange $var $i end]
    mosaicwcs::yyparse
    incr i [expr $mosaicwcs::yycnt-1]
}

proc MosaicWCSCmdLoad {param layer sys} {
    global parse

    if {$parse(sock) != {}} {
	# xpa
	if {![LoadMosaicWCSSocket $parse(sock) $param $layer $sys]} {
	    InitError xpa
	    LoadMosaicWCSFile $param $layer $sys
	}
    } else {
	# comm
	if {$parse(fn) != {}} {
	    LoadMosaicWCSAlloc $parse(fn) $param $layer $sys
	} else {
	    LoadMosaicWCSFile $param $layer $sys
	}
    }
    FinishLoad
}

proc ProcessSendMosaicWCSCmd {proc id param sock fn} {
    global current

    if {$current(frame) == {}} {
	return
    }

    set opt [lindex $param 0]
    if {$sock != {}} {
	# xpa
	SaveMosaicWCSSocket $sock $opt
    } elseif {$fn != {}} {
	# comm
	SaveMosaicWCSFile $fn $opt
	$proc $id {} $fn
    }
}
