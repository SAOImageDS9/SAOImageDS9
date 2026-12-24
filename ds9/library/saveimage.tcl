#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc SaveImageDef {} {
    global saveimage

    set saveimage(jpeg,quality) 75
    set saveimage(tiff,compress) none
}

proc SaveImageDialog {format} {
    global saveimage
    global fitsfbox
    global epsfbox
    global pdffbox
    global giffbox
    global jpegfbox
    global tifffbox
    global pngfbox

    switch -- $format {
	fits {set fn [SaveFileDialog fitsfbox]}
	eps {set fn [SaveFileDialog epsfbox]}
	pdf {set fn [SaveFileDialog pdffbox]}
	gif {set fn [SaveFileDialog giffbox]}
	jpeg {set fn [SaveFileDialog jpegfbox]}
	tiff {set fn [SaveFileDialog tifffbox]}
	png {set fn [SaveFileDialog pngfbox]}
    }

    if {$fn != {}} {
	set ok 1
	switch -- $format {
	    fits -
	    eps -
	    pdf -
	    gif -
	    png {}
	    jpeg {set ok [JPEGExportDialog saveimage(jpeg,quality)]}
	    tiff {set ok [TIFFExportDialog saveimage(tiff,compress)]}
	}

	if {$ok} {
	    SaveImage $fn $format
	}
    }
}

proc SaveImage {fn format} {
    global ds9
    global current
    global saveimage
    global cube

    if {$fn == {}} {
	return
    }

    # besure we are on top
    raise $ds9(top)

    # and no highlite
    $current(frame) highlite off

    # render 3d frames synchronously, so we don't grab a partial render
    set synced [SaveImage3dSync]

    # and refresh screen
    RealizeDS9

    switch -- $format {
	fits {$current(frame) save fits resample file "\{$fn\}"}
	eps {EPS $fn}
	pdf {PDF $fn}
	gif -
	tiff -
	jpeg -
	png {SaveImagePhoto $fn $format}
    }

    # reset
    switch -- $ds9(display) {
	single -
	fade -
	blink {}
	reveal -
	tile {$current(frame) highlite on}
    }

    SaveImage3dSyncReset $synced

    # and refresh screen
    RealizeDS9
}

# Support

# Like MovieScript3dSync: put the visible 3d frames in sync mode so
# they finish rendering before the screen grab. Returns the frames
# changed, leaving alone any a running movie script already synced.
proc SaveImage3dSync {} {
    global ds9
    global current
    global movie

    switch -- $ds9(display) {
	single -
	blink {set frames [list $current(frame)]}
	fade -
	reveal -
	tile {set frames $ds9(active)}
    }

    set owned {}
    if {[info exists movie(3d,sync)]} {
	set owned $movie(3d,sync)
    }

    set synced {}
    foreach ff $frames {
	if {[$ff get type] == {3d} && [lsearch -exact $owned $ff] < 0} {
	    $ff 3d sync 1
	    lappend synced $ff
	}
    }
    return $synced
}

proc SaveImage3dSyncReset {frames} {
    foreach ff $frames {
	if {[llength [info commands $ff]]} {
	    $ff 3d sync 0
	}
    }
}

proc SaveImagePhoto {fn format} {
    global ds9
    global tcl_platform
    global saveimage

    set geom [MacOSPhotoFix $ds9(top) 0 1]

    TileCanvasSuspend
    HiPSDeepStatusSuspend
    set rr [catch {image create photo -format window -data $ds9(canvas)} ph]
    # AVM: the WCS of the grab, read before anything can change the view
    set avm {}
    if {!$rr} {
	set avm [AVMSaveImagePacket $ph]
    }
    HiPSDeepStatusResume
    TileCanvasResume
    if {$rr} {
	MacOSPhotoRestore $ds9(top) $geom
	Error [msgcat::mc {An error has occurred while creating}]
	return
    }

    try {
	switch -- $format {
	    gif {
		GIFWritePhoto $ph $fn
		AVMEmbedFile $fn $format $avm
	    }
	    png {
		$ph write $fn -format $format
		AVMEmbedFile $fn $format $avm
	    }
	    jpeg {
		$ph write $fn \
		    -format [list $format -quality $saveimage(jpeg,quality)]
		AVMEmbedFile $fn $format $avm
	    }
	    tiff {
		set opts [list -format \
			      [list $format -compression $saveimage(tiff,compress)]]
		if {$avm != {}} {
		    lappend opts -metadata [dict create XMP $avm]
		}
		$ph write $fn {*}$opts
	    }
	}
    } finally {
	image delete $ph

	# reset if needed
	MacOSPhotoRestore $ds9(top) $geom
    }
}

# Process Cmds

proc ProcessSaveImageCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    # we need to be realized
    # yes, really need this
    #    ProcessRealizeDS9
    UpdateDS9
    RealizeDS9

    set arg0 [lindex $var $i]
    if {[string equal -nocase $arg0 pdf]} {
	set fn [lindex $var [expr {$i+1}]]
	if {$fn eq {}} {
	    Error [msgcat::mc {An error has occurred while saving}]
	    return
	}
	SaveImageCmdLoad pdf $fn
	incr i
	return
    }

    saveimage::YY_FLUSH_BUFFER
    saveimage::yy_scan_string [lrange $var $i end]
    saveimage::yyparse
    incr i [expr $saveimage::yycnt-1]
}

proc SaveImageCmdLoad {format fn} {
    switch -- $format {
	fits {FileLast fitsfbox $fn}
	eps {FileLast epsfbox $fn}
	pdf {FileLast pdffbox $fn}
	gif {FileLast giffbox $fn}
	jpeg {FileLast jpegfbox $fn}
	tiff {FileLast tifffbox $fn}
	png {FileLast pngfbox $fn}
    }
    SaveImage $fn $format
}

proc SaveImageCmdMPEG {fn na} {
    global movie

    set movie(action) slice
    MovieCreate $fn
}
