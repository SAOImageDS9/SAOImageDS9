#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

# Writing Astronomy Visualization Metadata (AVM) into saveimage output.
# The read half is avm.tcl; the plan is TODO_avm_write.md.
#
# saveimage grabs the whole canvas (frame, colorbar, graphs), so the WCS
# written must be that of the canvas pixel grid: the current frame's
# WCS, as 'save fits resample' gives it for the frame's own widget grid,
# moved to where the frame sits on the canvas.

# The FITS WCS of the photo ph, just grabbed from the canvas with
# 'image create photo -format window -data $ds9(canvas)', as a dict of
# FITS keyword -> value (strings unquoted), with NAXIS1/NAXIS2 the photo
# size. {} when no WCS can be written: not exactly one frame on screen,
# no celestial WCS, or a layout this can't place. Call it right after
# the grab, with no event processing in between, so the frame and view
# it describes are the ones in the photo (blink switches frames from an
# after event).
proc AVMSaveImageWCS {ph} {
    global ds9
    global current
    global debug

    if {![AVMSaveImageOneFrame]} {
	AVMWriteDebug "not one frame on screen ($ds9(display))"
	return {}
    }

    set ff $current(frame)
    set cards [AVMParseCards [$ff get fits header resample]]
    if {![dict exists $cards CTYPE1] || ![dict exists $cards CRPIX1]} {
	AVMWriteDebug "frame has no FITS-WCS"
	return {}
    }

    # canvas coordinates must be window pixels: no border or
    # highlight inset, not scrolled
    set cc $ds9(canvas)
    if {[$cc canvasx 0] != 0 || [$cc canvasy 0] != 0} {
	AVMWriteDebug "canvas origin is not window origin"
	return {}
    }

    # frame position (top left) and size, in canvas pixels
    set fw [$cc itemcget $ff -width]
    set fh [$cc itemcget $ff -height]
    if {$fw != [dict get $cards NAXIS1] || $fh != [dict get $cards NAXIS2]} {
	AVMWriteDebug "frame ${fw}x${fh} does not match its header"
	return {}
    }
    set fx [$cc itemcget $ff -x]
    set fy [$cc itemcget $ff -y]
    switch -- [$cc itemcget $ff -anchor] {
	nw {}
	n {set fx [expr {$fx-$fw/2.}]}
	ne {set fx [expr {$fx-$fw}]}
	w {set fy [expr {$fy-$fh/2.}]}
	center {set fx [expr {$fx-$fw/2.}]; set fy [expr {$fy-$fh/2.}]}
	e {set fx [expr {$fx-$fw}]; set fy [expr {$fy-$fh/2.}]}
	sw {set fy [expr {$fy-$fh}]}
	s {set fx [expr {$fx-$fw/2.}]; set fy [expr {$fy-$fh}]}
	se {set fx [expr {$fx-$fw}]; set fy [expr {$fy-$fh}]}
    }

    # the grab may be in device pixels (HiDPI): scale s photo/canvas
    set cw [winfo width $cc]
    set ch [winfo height $cc]
    set pw [image width $ph]
    set phh [image height $ph]
    if {$cw <= 0 || $ch <= 0 || $pw <= 0 || $phh <= 0} {
	AVMWriteDebug "empty canvas or photo"
	return {}
    }
    set sx [expr {double($pw)/$cw}]
    set sy [expr {double($phh)/$ch}]
    if {abs($sx-$sy) > 1e-6*($sx+$sy)} {
	AVMWriteDebug "photo ${pw}x${phh} is not canvas ${cw}x${ch} scaled"
	return {}
    }

    # frame FITS pixel (i,j), j up, to canvas FITS pixel: x moves by the
    # frame's left edge, y by the distance from the frame's bottom edge
    # to the canvas bottom (FITS rows run bottom up)
    set crpix1 [expr {[dict get $cards CRPIX1]+$fx}]
    set crpix2 [expr {[dict get $cards CRPIX2]+($ch-$fy-$fh)}]

    # then scale about the pixel edge, as AVMToWCS does on read
    dict set cards CRPIX1 [expr {($crpix1-.5)*$sx+.5}]
    dict set cards CRPIX2 [expr {($crpix2-.5)*$sy+.5}]
    if {$sx != 1} {
	foreach key [dict keys $cards] {
	    if {[regexp {^(CDELT[12]|CD[12]_[12])$} $key]} {
		dict set cards $key [expr {[dict get $cards $key]/$sx}]
	    }
	}
    }
    dict set cards NAXIS1 $pw
    dict set cards NAXIS2 $phh

    if {$debug(tcl,avm)} {
	puts stderr "AVMSaveImageWCS: frame ${fw}x${fh}+$fx+$fy canvas ${cw}x${ch} photo ${pw}x${phh}: $cards"
    }
    return $cards
}

# Is exactly one frame on the canvas? (the layout LayoutFrameOne makes)
proc AVMSaveImageOneFrame {} {
    global ds9
    global current

    if {$current(frame) == {}} {
	return 0
    }
    switch -- $ds9(display) {
	single -
	blink -
	fade {return 1}
	tile {
	    # a lone tile is laid out as a single frame
	    return [expr {[llength $ds9(active)] == 1 && ![TileSpanActive]}]
	}
	default {return 0}
    }
}

# FITS header text (80-char cards, one per line) -> dict of keyword ->
# value. String values are unquoted and right-trimmed; comments and
# SIMPLE/BITPIX/NAXIS/END are dropped.
proc AVMParseCards {hh} {
    set rr {}
    foreach card [split $hh \n] {
	set key [string trim [string range $card 0 7]]
	if {$key == {} || [string range $card 8 9] != {= }} {
	    continue
	}
	if {$key in {SIMPLE BITPIX NAXIS}} {
	    continue
	}
	set val [string trim [string range $card 10 end]]
	if {[string index $val 0] == {'}} {
	    # quoted string, '' is an embedded quote
	    if {![regexp {^'((?:[^']|'')*)'} $val -> str]} {
		continue
	    }
	    set val [string trimright [string map {'' '} $str]]
	} else {
	    set val [string trim [lindex [split $val /] 0]]
	}
	dict set rr $key $val
    }
    return $rr
}

proc AVMWriteDebug {msg} {
    global debug

    if {$debug(tcl,avm)} {
	puts stderr "AVMSaveImageWCS: $msg"
    }
}
