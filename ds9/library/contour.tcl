#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc ContourDef {} {
    global contour
    global icontour
    global pcontour

    set icontour(top) .ct
    set icontour(mb) .ctmb

    set contour(view) 0
    set contour(copy) {}

    set contour(color) green
    set contour(width) 1
    set contour(dash) 0
    set contour(dashlist) {8 3}

    set contour(method) smooth
    set contour(smooth) 4
    set contour(numlevel) 5

    set contour(scale) linear
    set contour(mode) minmax
    set contour(log) 1000
    set contour(scope) local
    set contour(min) {}
    set contour(max) {}

    # used for command line options
    # example % ds9 -contour log foo.fits -zscale -contour
    # .. contour scale is log, not zscale
    set contour(init,scale) 0
    set contour(init,mode) 0
    set contour(init,scope) 0
    set contour(init,limits) 0

    set pcontour(view) $contour(view)
    set pcontour(method) $contour(method)
    set pcontour(color) $contour(color)
    set pcontour(width) $contour(width)
    set pcontour(dash) $contour(dash)
    set pcontour(dashlist) $contour(dashlist)
    set pcontour(smooth) $contour(smooth)
    set pcontour(numlevel) $contour(numlevel)
}

proc UpdateContour {} {
    global contour
    global icontour
    global dcontour
    global current

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateContour"
    }

    if {$current(frame) == {}} {
	return
    }
    if {![$current(frame) has fits]} {
	return
    }

    # the table must show this image's contours, not a loaded set
    ContourSetGenerated

    if {!$contour(view)} {
	# keep the styles with the frame, used when contours are turned on
	if {[winfo exists $icontour(top)]} {
	    ContourStyleSet $current(frame) [lindex [ContourTableRead] 1]
	}
	$current(frame) contour delete
	return
    }	

    ContourCheckParams
    if {[winfo exists $icontour(top)]} {
	lassign [ContourTableRead] levels styles

	if {$levels == {}} {
	    ContourGenerateDialog
	    lassign [ContourTableRead] levels styles
	}

	if {$levels != {} && [ContourCheckMinMax]} {
	    # styles are kept by the frame across create
	    ContourStyleSet $current(frame) $styles

	    $current(frame) contour create \
		$contour(color) $contour(width) $contour(dash) \
		$contour(method) $contour(numlevel) $contour(smooth) \
		$contour(scale) $contour(log) $contour(mode) $contour(scope) \
		$contour(min) $contour(max) \
		"\"$levels\""
	}
    } else {
	set contour(scale) [$current(frame) get colorscale]
	set contour(log) [$current(frame) get colorscale log]
	set contour(mode) [$current(frame) get clip mode]
	set contour(scope) [$current(frame) get clip scope]
	set limits [$current(frame) get clip $contour(mode) $contour(scope)]
	set contour(min) [lindex $limits 0]
	set contour(max) [lindex $limits 1]

	if {[ContourCheckMinMax]} {
	    $current(frame) contour create \
		$contour(color) $contour(width) $contour(dash) \
		$contour(method) $contour(numlevel) $contour(smooth) \
		$contour(scale) $contour(log) $contour(mode) $contour(scope) \
		$contour(min) $contour(max) \
		"{}"
	}
    }

    if {[$current(frame) has contour]} {
	ContourDashList
    }
}

proc ContourDashList {} {
    global contour
    global current

    if {$current(frame) != {} && [$current(frame) has contour]} {
	$current(frame) contour dashlist \
	    [lindex $contour(dashlist) 0] [lindex $contour(dashlist) 1]
    }
}

# Per level styles
# Each line of the levels text is a level value, optionally followed by
# the same style keywords as a level= line in a contour file:
#   value [color=c] [width=n] [dash=yes|no] [dashlist=length gap]
# Styles are keyed by level index in the frame.

# returns {color width dash length gap}, unset is {}, 0, -1, 0, 0
proc ContourStyleParse {str} {
    set color {}
    set width 0
    set dash -1
    set length 0
    set gap 0

    regexp -nocase {\mcolou?r\s*=\s*\{?\s*([^\s\}]+)} $str {} color
    regexp -nocase {\mwidth\s*=\s*(\d+)} $str {} width
    if {[regexp -nocase {\mdash\s*=\s*(\w+)} $str {} dd]} {
	if {[string is boolean -strict $dd]} {
	    set dash [expr {$dd ? 1 : 0}]
	}
    }
    regexp -nocase {\mdashlist\s*=\s*(\d+)\s+(\d+)} $str {} length gap

    return [list [string tolower $color] $width $dash $length $gap]
}

# inverse of ContourStyleParse, only the set fields
proc ContourStyleFormat {style} {
    lassign $style color width dash length gap

    set rr {}
    if {$color != {}} {
	lappend rr "color=$color"
    }
    if {$width > 0} {
	lappend rr "width=$width"
    }
    if {$dash >= 0} {
	lappend rr "dash=[expr {$dash ? {yes} : {no}}]"
    }
    if {$length > 0 && $gap > 0} {
	lappend rr "dashlist=$length $gap"
    }
    return [join $rr { }]
}

# parse lines of "value [style]" into {levels styles}
proc ContourParseLines {str} {
    set levels {}
    set styles {}
    foreach line [split $str "\n"] {
	# values come before the first keyword=
	set ss {}
	if {[regexp -indices {[A-Za-z]+\s*=} $line idx]} {
	    set ss [string trim [string range $line [lindex $idx 0] end]]
	    set line [string range $line 0 [expr {[lindex $idx 0]-1}]]
	}
	foreach vv [regexp -all -inline {\S+} $line] {
	    lappend levels $vv
	    lappend styles [ContourStyleFormat [ContourStyleParse $ss]]
	}
    }
    return [list $levels $styles]
}

proc ContourFormatLines {levels styles} {
    set rr {}
    foreach ll $levels ss $styles {
	if {$ll == {}} {
	    continue
	}
	if {$ss != {}} {
	    append rr "$ll $ss\n"
	} else {
	    append rr "$ll\n"
	}
    }
    return $rr
}

# Levels table
# one row per level: value, color, width, dash, dashlist
# 'default' (or {} for dashlist) means use the global setting

proc ContourTableCreate {f} {
    global dcontour

    set dcontour(nrow) 0
    # row whose style was last changed, for Apply Style to All
    set dcontour(last) {}

    # which contours the table shows: {} for this image's (generated)
    # contours, or the id of a loaded/pasted set. Ids are per frame and
    # channel (setkey).
    set dcontour(set) {}
    set dcontour(setsel) {}
    set dcontour(setkey) {}
    set dcontour(setlabel) [msgcat::mc {Generated}]

    ttk::frame $f.sel
    ttk::label $f.sel.title -text [msgcat::mc {Contours}]
    set dcontour(setmb) [ttk::menubutton $f.sel.mb \
			     -textvariable dcontour(setlabel) \
			     -menu $f.sel.mb.menu -width 24]
    ThemeMenu $f.sel.mb.menu
    pack $f.sel.title $f.sel.mb -side left -padx 2

    set dcontour(canvas) [canvas $f.canvas -width 0 -height 220 \
			      -highlightthickness 0 \
			      -yscrollcommand [list $f.yscroll set]]
    ttk::scrollbar $f.yscroll -command [list $dcontour(canvas) yview] \
	-orient vertical
    ThemeConfigBg $dcontour(canvas)
    bind $dcontour(canvas) <<ThemeChanged>> {ThemeConfigBg %W}
    set dcontour(tbl) [ttk::frame $dcontour(canvas).tbl]
    $dcontour(canvas) create window 0 0 -window $dcontour(tbl) -anchor nw
    bind $dcontour(tbl) <Configure> ContourTableConfigure
    bind $dcontour(canvas) <MouseWheel> {ContourTableWheel %D}
    bind ContourTable <MouseWheel> {ContourTableWheel %D}

    set dcontour(applyall) [ttk::button $f.applyall \
				-text [msgcat::mc {Apply Style to All}] \
				-command ContourStyleApplyAllDialog \
				-state disabled]

    grid $f.sel - -sticky w -pady 2
    grid $dcontour(canvas) $f.yscroll -sticky news
    grid $dcontour(applyall) - -padx 2 -pady 2
    grid rowconfigure $f 1 -weight 1
    grid columnconfigure $f 0 -weight 1
}

proc ContourTableConfigure {} {
    global dcontour

    set t $dcontour(tbl)
    $dcontour(canvas) configure -width [winfo reqwidth $t] \
	-scrollregion [list 0 0 [winfo reqwidth $t] [winfo reqheight $t]]
}

proc ContourTableBuild {} {
    global dcontour

    set t $dcontour(tbl)
    foreach ww [winfo children $t] {
	destroy $ww
    }

    ttk::label $t.tlev -text [msgcat::mc {Level}]
    ttk::label $t.tcolor -text [msgcat::mc {Color}]
    ttk::label $t.twidth -text [msgcat::mc {Width}]
    ttk::label $t.tdash -text [msgcat::mc {Dash}]
    grid $t.tlev x $t.tcolor $t.twidth $t.tdash -padx 2 -sticky w

    for {set ii 0} {$ii<$dcontour(nrow)} {incr ii} {
	ContourTableRow $ii
    }
    ContourTableSwatches
}

proc ContourTableRow {ii} {
    global dcontour

    set t $dcontour(tbl)
    set cmd [list ContourTableStyleCmd $ii]
    # a loaded set: levels are fixed, and the styles have no global
    # default to fall back to, only the style they were loaded with
    set aux [expr {$dcontour(set) != {}}]

    ttk::entry $t.lev$ii -textvariable dcontour(lev,$ii) -width 12
    if {$aux} {
	$t.lev$ii configure -state readonly
    }

    # own class, so ThemeChanged bindings leave the color alone
    frame $t.swatch$ii -class ContourSwatch -width 16 -height 16 \
	-relief sunken -borderwidth 1

    ttk::menubutton $t.color$ii -textvariable dcontour(color,$ii) \
	-menu $t.color$ii.menu -width 8
    ColorMenu $t.color$ii.menu dcontour color,$ii $cmd
    # after the tearoff entry, if any
    set first [expr {[$t.color$ii.menu cget -tearoff] ? 1 : 0}]
    if {$aux} {
	$t.color$ii.menu insert $first command \
	    -label [msgcat::mc {As Loaded}] -command [list ContourAuxResetRow $ii]
    } else {
	$t.color$ii.menu insert $first radiobutton \
	    -label [msgcat::mc {Default}] \
	    -variable dcontour(color,$ii) -value default -command $cmd
    }
    $t.color$ii.menu insert [expr {$first+1}] separator

    ttk::menubutton $t.width$ii -textvariable dcontour(width,$ii) \
	-menu $t.width$ii.menu -width 7
    ThemeMenu $t.width$ii.menu
    ContourTableDefaultEntry $t.width$ii.menu width $ii $cmd
    $t.width$ii.menu add separator
    foreach ww {1 2 3 4} {
	$t.width$ii.menu add radiobutton -label $ww \
	    -variable dcontour(width,$ii) -value $ww -command $cmd
    }

    ttk::menubutton $t.dash$ii -textvariable dcontour(dash,$ii) \
	-menu $t.dash$ii.menu -width 7
    ThemeMenu $t.dash$ii.menu
    ContourTableDefaultEntry $t.dash$ii.menu dash $ii $cmd
    $t.dash$ii.menu add separator
    $t.dash$ii.menu add radiobutton -label [msgcat::mc {Solid}] \
	-variable dcontour(dash,$ii) -value solid -command $cmd
    $t.dash$ii.menu add radiobutton -label [msgcat::mc {Dash}] \
	-variable dcontour(dash,$ii) -value dash -command $cmd
    $t.dash$ii.menu add separator
    $t.dash$ii.menu add command -label "[msgcat::mc {Dash List}]..." \
	-command [list WidthDashDialog dcontour dashlist,$ii $cmd]

    grid $t.lev$ii $t.swatch$ii $t.color$ii $t.width$ii $t.dash$ii \
	-padx 2 -pady 1 -sticky w

    foreach ww [list $t.lev$ii $t.swatch$ii $t.color$ii $t.width$ii \
		    $t.dash$ii] {
	bindtags $ww [linsert [bindtags $ww] end ContourTable]
    }
}

# first entry of a row's width/dash menu: Default for the generated
# contours, As Loaded for a loaded set
proc ContourTableDefaultEntry {m kk ii cmd} {
    global dcontour

    if {$dcontour(set) != {}} {
	$m add command -label [msgcat::mc {As Loaded}] \
	    -command [list ContourAuxResetRow $ii]
    } else {
	$m add radiobutton -label [msgcat::mc {Default}] \
	    -variable dcontour($kk,$ii) -value default -command $cmd
    }
}

proc ContourTableWheel {delta} {
    global dcontour

    if {![info exists dcontour(canvas)]} {
	return
    }
    # don't scroll when the whole table already fits: with the view
    # taller than the scrollregion, the canvas's -confine doesn't stop
    # the content from drifting
    lassign [$dcontour(canvas) yview] y0 y1
    if {$y0 <= 0 && $y1 >= 1} {
	return
    }
    $dcontour(canvas) yview scroll [expr {$delta > 0 ? -1 : 1}] units
}

proc ContourTableSetRow {ii level style} {
    global dcontour

    lassign [ContourStyleParse $style] color width dash length gap
    set dcontour(lev,$ii) $level
    set dcontour(color,$ii) [expr {$color != {} ? $color : {default}}]
    set dcontour(width,$ii) [expr {$width > 0 ? $width : {default}}]
    switch -- $dash {
	-1 {set dcontour(dash,$ii) default}
	0 {set dcontour(dash,$ii) solid}
	default {set dcontour(dash,$ii) dash}
    }
    if {$length > 0 && $gap > 0} {
	set dcontour(dashlist,$ii) [list $length $gap]
    } else {
	set dcontour(dashlist,$ii) {}
    }
}

proc ContourTableGetStyle {ii} {
    global dcontour

    set color $dcontour(color,$ii)
    if {$color == {default}} {
	set color {}
    }
    set width $dcontour(width,$ii)
    if {![string is integer -strict $width]} {
	set width 0
    }
    switch -- $dcontour(dash,$ii) {
	solid {set dash 0}
	dash {set dash 1}
	default {set dash -1}
    }
    lassign $dcontour(dashlist,$ii) length gap
    if {![string is integer -strict $length] ||
	![string is integer -strict $gap]} {
	set length 0
	set gap 0
    }
    return [ContourStyleFormat [list $color $width $dash $length $gap]]
}

# returns {levels styles}, one style string per level
proc ContourTableRead {} {
    global dcontour

    set levels {}
    set styles {}
    for {set ii 0} {$ii<$dcontour(nrow)} {incr ii} {
	set ss [ContourTableGetStyle $ii]
	foreach vv [regexp -all -inline {\S+} $dcontour(lev,$ii)] {
	    lappend levels $vv
	    lappend styles $ss
	}
    }
    return [list $levels $styles]
}

proc ContourTableWrite {levels styles} {
    global dcontour

    for {set ii 0} {$ii<$dcontour(nrow)} {incr ii} {
	foreach kk {lev color width dash dashlist} {
	    unset -nocomplain dcontour($kk,$ii)
	}
    }

    set dcontour(nrow) [llength $levels]
    set ii 0
    foreach ll $levels {
	ContourTableSetRow $ii $ll [lindex $styles $ii]
	incr ii
    }
    if {$dcontour(last) != {} && $dcontour(last) >= $dcontour(nrow)} {
	ContourTableSetLast {}
    }
    ContourTableBuild
}

proc ContourTableSetLast {ii} {
    global dcontour

    set dcontour(last) $ii
    $dcontour(applyall) configure \
	-state [expr {$ii != {} ? {normal} : {disabled}}]
}

# new level values, keep the styles by index, extra styles are dropped
proc ContourTableSetLevels {levels} {
    lassign [ContourTableRead] old styles
    ContourTableWrite $levels $styles
}

proc ContourTableSwatches {} {
    global dcontour
    global contour

    for {set ii 0} {$ii<$dcontour(nrow)} {incr ii} {
	set cc $dcontour(color,$ii)
	if {$cc == {default}} {
	    set cc $contour(color)
	}
	if {[catch {$dcontour(tbl).swatch$ii configure -background $cc}]} {
	    $dcontour(tbl).swatch$ii configure -background white
	}
    }
}

# restyle the displayed contours, no regeneration
proc ContourTableStyleCmd {ii} {
    global current
    global dcontour

    ContourTableSetLast $ii
    ContourTableSwatches
    if {$dcontour(set) != {}} {
	ContourAuxStyleSend $ii $ii
	return
    }
    if {$current(frame) != {} && [$current(frame) has contour]} {
	lassign [ContourTableRead] levels styles
	ContourStyleSet $current(frame) $styles
    }
}

# frame overrides as one style string per index
proc ContourStyleGet {frame} {
    set styles {}
    foreach ss [$frame get contour style] {
	set idx [lindex $ss 0]
	while {[llength $styles] < $idx} {
	    lappend styles {}
	}
	lappend styles [ContourStyleFormat [lrange $ss 1 end]]
    }
    return $styles
}

# all or nothing, on error the frame keeps its previous styles
proc ContourStyleSet {frame styles} {
    global icontour

    set old [$frame get contour style]
    $frame contour style clear
    set ii 0
    foreach ss $styles {
	if {$ss != {}} {
	    lassign [ContourStyleParse $ss] color width dash length gap
	    if {$color == {}} {
		set color "{}"
	    }
	    if {[catch {$frame contour style $ii $color $width $dash \
			    $length $gap}]} {
		$frame contour style clear
		foreach oo $old {
		    lassign $oo idx color width dash length gap
		    if {$color == {}} {
			set color "{}"
		    }
		    $frame contour style $idx $color $width $dash $length $gap
		}
		# and the table shows what the frame has
		if {[winfo exists $icontour(top)]} {
		    lassign [ContourTableRead] levels
		    ContourTableWrite $levels [ContourStyleGet $frame]
		}
		Error "[msgcat::mc {Invalid contour level style}]: $ss"
		return
	    }
	}
	incr ii
    }
}

# copy the last changed row's style to every row
proc ContourStyleApplyAllDialog {} {
    global dcontour

    set src $dcontour(last)
    if {$src == {}} {
	return
    }
    for {set ii 0} {$ii<$dcontour(nrow)} {incr ii} {
	foreach kk {color width dash dashlist} {
	    set dcontour($kk,$ii) $dcontour($kk,$src)
	}
    }
    if {$dcontour(set) != {}} {
	ContourTableSwatches
	ContourAuxStyleSend $src all
	return
    }
    ContourTableStyleCmd $src
}

proc ContourStyleClearDialog {} {
    global icontour
    global dcontour
    global current

    # a loaded set: back to the styles it was loaded with
    if {[winfo exists $icontour(top)] && $dcontour(set) != {}} {
	$current(frame) contour aux reset $dcontour(set)
	ContourAuxTableRefresh
	return
    }

    if {[winfo exists $icontour(top)]} {
	lassign [ContourTableRead] levels styles
	ContourTableWrite $levels {}
    }
    if {$current(frame) != {}} {
	$current(frame) contour style clear
    }
}

proc ContourCheckParams {} {
    global contour

    if {$contour(smooth) < 1} {
	set contour(smooth) 1
    }
    if {$contour(numlevel) < 1} {
	set contour(numlevel) 1
    }
}

proc ContourCheckMinMax {} {
    global contour

    if {$contour(min) != {} &&
	$contour(max) != {} &&
	!($contour(min) eq "nan") &&
	!($contour(max) eq "nan") &&
	[string is double $contour(min)] && 
	[string is double $contour(max)]
    } {
	return 1
    } else {
	return 0
    }
}

proc ContourDialog {} {
    global contour
    global icontour
    global dcontour
    global current
    global ds9

    # see if we already have a ctr window visible
    if {[winfo exists $icontour(top)]} {
	DialogRaise $icontour(top)
	return
    }

    # create the contour window
    set w $icontour(top)
    set mb $icontour(mb)

    Toplevel $w $mb 6 [msgcat::mc {Contour Parameters}] ContourDestroyDialog

    # local variables
    $mb add cascade -label [msgcat::mc {File}] -menu $mb.file
    $mb add cascade -label [msgcat::mc {Edit}] -menu $mb.edit
    $mb add cascade -label [msgcat::mc {Color}] -menu $mb.color
    $mb add cascade -label [msgcat::mc {Width}] -menu $mb.width
    $mb add cascade -label [msgcat::mc {Scale}] -menu $mb.scale
    $mb add cascade -label [msgcat::mc {Limits}] -menu $mb.limit
    $mb add cascade -label [msgcat::mc {Scope}] -menu $mb.scope
    $mb add cascade -label [msgcat::mc {Method}] -menu $mb.method

    ThemeMenu $mb.file
    $mb.file add command -label [msgcat::mc {Open}] \
	-command ContourLoadDialog -accelerator "${ds9(ctrl)}O"
    $mb.file add command -label [msgcat::mc {Save}] \
	-command ContourSaveDialog -accelerator "${ds9(ctrl)}S"
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Apply}] \
	-command ContourApplyDialog
    $mb.file add command -label [msgcat::mc {Generate}] \
	-command ContourGenerateDialog
    $mb.file add command -label [msgcat::mc {Clear}] \
	-command ContourOffDialog
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Copy Contours}] \
	-command ContourCCopyDialog
    $mb.file add command -label [msgcat::mc {Paste Contours}] \
	-command ContourCPasteDialog
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Load Contour Levels}] \
	-command ContourLoadLevels
    $mb.file add command -label [msgcat::mc {Save Contour Levels}] \
	-command ContourSaveLevels
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Convert to Polygons}] \
	-command Contour2Polygons
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Close}] \
	-command ContourDestroyDialog -accelerator "${ds9(ctrl)}W"

    ThemeMenu $mb.edit
    $mb.edit add command -label [msgcat::mc {Cut}] \
	-command ContourCutDialog -accelerator "${ds9(ctrl)}X"
    $mb.edit add command -label [msgcat::mc {Copy}] \
	-command ContourCopyDialog -accelerator "${ds9(ctrl)}C"
    $mb.edit add command -label [msgcat::mc {Paste}] \
	-command ContourPasteDialog -accelerator "${ds9(ctrl)}V"

    ColorMenu $mb.color contour color ContourTableSwatches
    $mb.color add separator
    $mb.color add command -label [msgcat::mc {Reset Level Styles}] \
	-command ContourStyleClearDialog
    WidthDashMenu $mb.width contour width dash {} {} dashlist ContourDashList

    ThemeMenu $mb.scale
    $mb.scale add radiobutton -label [msgcat::mc {Linear}] \
	-variable contour(scale) -value linear
    $mb.scale add radiobutton -label [msgcat::mc {Log}] \
	-variable contour(scale) -value log
    $mb.scale add radiobutton -label [msgcat::mc {Power}] \
	-variable contour(scale) -value pow
    $mb.scale add radiobutton -label [msgcat::mc {Square Root}] \
	-variable contour(scale) -value sqrt
    $mb.scale add radiobutton -label [msgcat::mc {Squared}] \
	-variable contour(scale) -value squared
    $mb.scale add radiobutton -label {ASINH} \
	-variable contour(scale) -value asinh
    $mb.scale add radiobutton -label {SINH} \
	-variable contour(scale) -value sinh
    $mb.scale add radiobutton \
	-label [msgcat::mc {Histogram Equalization}] \
	-variable contour(scale) -value histequ
    $mb.scale add radiobutton -label {GHS} \
	-variable contour(scale) -value ghs
    $mb.scale add separator
    $mb.scale add command -label [msgcat::mc {Log Exponent}] \
	-command ContourLogDialog

    ThemeMenu $mb.limit
    $mb.limit add radiobutton -label [msgcat::mc {Min Max}] \
	-variable contour(mode) -value minmax -command ContourModeDialog
    $mb.limit add separator
    $mb.limit add radiobutton -label {99.5%} \
	-variable contour(mode) -value 99.5 -command ContourModeDialog
    $mb.limit add radiobutton -label {99%} \
	-variable contour(mode) -value 99 -command ContourModeDialog
    $mb.limit add radiobutton -label {98%} \
	-variable contour(mode) -value 98 -command ContourModeDialog
    $mb.limit add radiobutton -label {95%} \
	-variable contour(mode) -value 95 -command ContourModeDialog
    $mb.limit add radiobutton -label {90%} \
	-variable contour(mode) -value 90 -command ContourModeDialog
    $mb.limit add separator
    $mb.limit add radiobutton -label {ZScale} \
	-variable contour(mode) -value zscale -command ContourModeDialog
    $mb.limit add radiobutton -label {ZMax} \
	-variable contour(mode) -value zmax -command ContourModeDialog
    $mb.limit add radiobutton -label [msgcat::mc {User}] \
	-variable contour(mode) -value user -command ContourModeDialog

    ThemeMenu $mb.scope 
    $mb.scope add radiobutton -label [msgcat::mc {Global}] \
	-variable contour(scope) -value global -command ContourModeDialog
    $mb.scope add radiobutton -label [msgcat::mc {Local}] \
	-variable contour(scope) -value local -command ContourModeDialog

    ThemeMenu $mb.method
    $mb.method add radiobutton -label [msgcat::mc {Block}] \
	-variable contour(method) -value block
    $mb.method add radiobutton -label [msgcat::mc {Smooth}] \
	-variable contour(method) -value smooth

    # Param
    set f [ttk::labelframe $w.param -text [msgcat::mc {Contour}] -padding 2]

    slider $f.nslider 0 50 [msgcat::mc {Levels}] contour(numlevel) {}
    slider $f.rslider 0 32 [msgcat::mc {Smoothness}] contour(smooth) {}

    ttk::label $f.title -text [msgcat::mc {Limits}]
    ttk::label $f.ltitle -text [msgcat::mc {Low}]
    ttk::entry $f.low -textvariable contour(min) -width 10
    ttk::label $f.htitle -text [msgcat::mc {High}]
    ttk::entry $f.high -textvariable contour(max) -width 10

    grid $f.nslider -columnspan 6 -padx 2 -pady 2
    grid $f.rslider -columnspan 6 -padx 2 -pady 2
    grid $f.title $f.ltitle $f.low $f.htitle $f.high -padx 2 -pady 2

    # Levels
    set f [ttk::labelframe $w.levels -text [msgcat::mc {Levels}] -padding 2]

    ContourTableCreate $f

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.apply -text [msgcat::mc {Apply}] \
	-command ContourApplyDialog
    ttk::button $f.generate -text [msgcat::mc {Generate}] \
	-command ContourGenerateDialog
    ttk::button $f.clear -text [msgcat::mc {Clear}] \
	-command ContourOffDialog
    ttk::button $f.close -text [msgcat::mc {Close}] \
	-command ContourDestroyDialog
    pack $f.apply $f.generate $f.clear $f.close \
	-side left -expand true -padx 2 -pady 4

    # Fini
    grid $w.param $w.levels -sticky news
    grid $w.buttons - -sticky ew
    grid rowconfigure $w 0 -weight 1
    grid columnconfigure $w 1 -weight 1

    bind $w <<Open>> ContourLoadDialog
    bind $w <<Save>> ContourSaveDialog
    bind $w <<Close>> ContourDestroyDialog

    UpdateContourDialog
}

proc ContourApplyDialog {} {
    global contour

    set contour(view) 1
    UpdateContour
}

proc ContourDestroyDialog {} {
    global contour
    global icontour
    global dcontour

    if {[winfo exists $icontour(top)]} {
	destroy $icontour(top)
	destroy $icontour(mb)
	unset dcontour
    }
}

proc ContourGenerateDialog {} {
    global contour

    ContourSetGenerated
    ContourCheckParams
    ContourTableSetLevels [ContourGenerateLevels $contour(numlevel)]
}

# evenly spaced (in the contour scale) level values, or {}
proc ContourGenerateLevels {num} {
    global contour
    global current

    if {$current(frame) != {}} {
	if {([$current(frame) has fits]) && [ContourCheckMinMax]} {
	    return [$current(frame) get colorscale level $num \
			$contour(min) $contour(max) \
			$contour(scale) $contour(log)]
	}
    }
    return {}
}

proc ContourOffDialog {} {
    global contour
    global icontour
    global dcontour
    global current

    # a loaded set is selected: delete just that set
    if {[winfo exists $icontour(top)] && $dcontour(set) != {}} {
	if {$current(frame) != {}} {
	    $current(frame) contour delete aux $dcontour(set)
	}
	UpdateContourDialog
	return
    }

    set contour(view) 0
    if {$current(frame) != {}} {
	$current(frame) contour delete
	$current(frame) contour delete aux
    }
    UpdateContourScale
    UpdateContourDialog
}

proc ContourCutDialog {} {
    global icontour

    if {[winfo exists $icontour(top)]} {
	EntryCut $icontour(top)
    }
}

proc ContourCopyDialog {} {
    global icontour

    if {[winfo exists $icontour(top)]} {
	EntryCopy $icontour(top)
    }
}

proc ContourPasteDialog {} {
    global icontour

    if {[winfo exists $icontour(top)]} {
	EntryPaste $icontour(top)
    }
}

proc ContourCCopyDialog {} {
    global contour
    global current

    set contour(copy) $current(frame)
    UpdateContourDialog
}

proc ContourCPasteDialog {} {
    global ds9
    global current
    global contour
    global ed2

    if {$current(frame) == {} || $contour(copy) == {}} {
	return
    }

    set w {.ctld}

    set ed2(ok) 0
    set ed2(system) wcs
    set ed2(sky) fk5
    set ed2(color) green
    set ed2(width) 1
    set ed2(dash) 0
    set ed2(dashlist) {8 3}
    set ed2(frame) $current(frame)
    set ed2(original) 0

    SetCoordSystem ed2 system sky {}
    AdjustCoordSystem ed2 system

    DialogCreate $w [msgcat::mc {Contour Paste}] ed2(ok)

    # Param
    set f [ttk::frame $w.param1]

    ttk::checkbutton $f.original \
	-text [msgcat::mc {Use Original Color/Width/Dash}] \
	-variable ed2(original)
    grid $f.original -padx 2 -pady 2 -sticky w

    set f [ttk::frame $w.param]

    ttk::label $f.coordtitle -text [msgcat::mc {Coordinate System}]

    CoordMenuButton $f.coordbutton ed2 system 1 {} {} {}
    CoordMenuEnable $f.coordbutton.menu ed2 system {} {}

    ttk::label $f.colortitle -text [msgcat::mc {Color}]
    ColorMenuButton $f.colorbutton ed2 color {}

    ttk::label $f.widthtitle -text [msgcat::mc {Width}]
    ttk::menubutton $f.widthbutton -textvariable ed2(width) \
	-menu $f.widthbutton.menu
    WidthMenu $f.widthbutton.menu ed2 width {}

    ttk::label $f.dashtitle -text [msgcat::mc {Dash}]
    ttk::checkbutton $f.dashbutton -variable ed2(dash)

    ttk::label $f.dashlisttitle -text [msgcat::mc {Dash List}]
    ttk::button $f.dashlistbutton -textvariable ed2(dashlist) \
	-command [list WidthDashDialog ed2 dashlist {}]

    grid $f.coordtitle $f.coordbutton -padx 2 -pady 2 -sticky w
    grid $f.colortitle $f.colorbutton -padx 2 -pady 2 -sticky w
    grid $f.widthtitle $f.widthbutton -padx 2 -pady 2 -sticky w
    grid $f.dashtitle $f.dashbutton -padx 2 -pady 2 -sticky w
    grid $f.dashlisttitle $f.dashlistbutton -padx 2 -pady 2 -sticky w

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed2(ok) 1} \
	-default active 
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] -command {set ed2(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> {set ed2(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    ttk::separator $w.sep2 -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param1 $w.sep2 $w.param -side top -fill both -expand true
#    pack $w.param -side top -fill both -expand true

    DialogWait $w ed2(ok)
    destroy $w

    if {$ed2(ok)} {
	set ed2(color) [string tolower $ed2(color)]

	if {$current(frame) == $contour(copy)} {
	    set ed2(system) physical
	}

	set cc [$contour(copy) get contour $ed2(system) fk5]
	set before [ContourAuxIds]
	if {$ed2(original)} {
	    $current(frame) contour paste cc
	} else {
	    $current(frame) contour paste cc $ed2(color) $ed2(width) $ed2(dash) \
		[lindex $ed2(dashlist) 0] [lindex $ed2(dashlist) 1]
	}
	set id [ContourAuxNew $before]
	if {$id != {}} {
	    $current(frame) contour aux name $id "\{paste $contour(copy)\}"
	}
	UpdateContourDialog
	ContourAuxSelect $id
    }

    set rr $ed2(ok)
    unset ed2
    return $rr
}

proc ContourModeDialog {} {
    global current
    global contour

    if {$current(frame) != {}} {
	set limits [$current(frame) get clip $contour(mode) $contour(scope)]
	set contour(min) [lindex $limits 0]
	set contour(max) [lindex $limits 1]
    }
}

proc ContourLoadLevels {} {
    global icontour
    
    set fn [OpenFileDialog contourlevlfbox $icontour(top)]
    ContourLoadLevelsNow $fn
}

proc ContourLoadLevelsNow {fn} {
    global dcontour

    if {$fn == {}} {
	return
    }

    if {[catch {DecompressOpen $fn} ch]} {
	Error "[msgcat::mc {Unable to open file}] $fn\n$ch"
	return
    }
    if {[file extension [DecompressStrip $fn]] == {.lev}} {
	lassign [ContourParseLines [read $ch]] levels styles
    } else {
	lassign [ContourLoadLevelsNew $ch] levels styles
    }
    close $ch
    ContourTableWrite $levels $styles
}

proc ContourLoadLevelsNew {ch} {
    set levels {}
    set styles {}
    while {[gets $ch line] != -1} {
	set aa [split $line {= }]
	regsub -all {[{}]} $aa {} aa
	regsub -all { +} $aa { } aa
	set aa [string trim $aa]

	if {![string compare -nocase [lindex $aa 0] {level}]} {
	    set value [string trim [lindex $aa 1]]
	    if {[string is double $value]} {
		set ss {}
		regexp -nocase {^\s*level\s*=\s*\{?\s*[^\s\}]+\s*\}?\s*(.*)$} \
		    $line {} ss
		lappend levels $value
		lappend styles [ContourStyleFormat [ContourStyleParse $ss]]
	    }
	}
    }
    return [list $levels $styles]
}

proc ContourSaveLevels {} {
    global icontour

    set fn [SaveFileDialog contourlevsfbox $icontour(top)]
    if {$fn != {}} {
	ContourSaveLevelsNow $fn
    }
}

proc ContourSaveLevelsNow {fn} {
    global dcontour

    if {$fn == {}} {
	return
    }

    set id [open $fn w]
    lassign [ContourTableRead] levels styles
    puts -nonewline $id [ContourFormatLines $levels $styles]
    close $id
}

proc ContourSaveDialog {} {
    global ds9
    global current
    global icontour
    global contour
    global ed
    global wcs

    set fn [SaveFileDialog contoursfbox $icontour(top)]

    if {$fn == {} || $current(frame) == {}} {
	return
    }

    set w {.ctld}

    set ed(ok) 0
    set ed(system) wcs
    set ed(sky) fk5
    set ed(skyformat) degrees
    set ed(frame) $current(frame)

    SetCoordSystem ed system sky {}
    AdjustCoordSystem ed system

    DialogCreate $w [msgcat::mc {Contour Save}] ed(ok)

    # Param
    set f [ttk::frame $w.param]

    ttk::label $f.coordtitle -text [msgcat::mc {Coordinate System}]

    CoordMenuButton $f.coordbutton ed system 1 sky skyformat {}
    CoordMenuEnable $f.coordbutton.menu ed system sky skyformat
    grid $f.coordtitle $f.coordbutton -padx 2 -pady 2 -sticky w

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed(ok) 1} \
	-default active 
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] -command {set ed(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> {set ed(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param -side top -fill both -expand true

    DialogWait $w ed(ok)
    destroy $w

    if {$ed(ok)} {
	switch -- $ed(system) {
	    image -
	    physical -
	    detector -
	    amplifier {}
	    default {
		if {![$current(frame) has wcs $ed(system)]} {
		    Error "[msgcat::mc {Invalid WCS}] $ed(system)"
		    return $ed(ok)
		}
	    }
	}

	global dcontour
	if {[info exists dcontour(set)] && $dcontour(set) != {}} {
	    # a loaded set is selected: save just that set
	    $current(frame) contour save aux $dcontour(set) "\{$fn\}" \
		$ed(system) $ed(sky)
	} else {
	    $current(frame) contour save "\{$fn\}" $ed(system) $ed(sky)
	}
	UpdateContourDialog
    }

    set rr $ed(ok)
    unset ed
    return $rr
}

proc ContourLoadDialog {} {
    global ds9
    global current
    global icontour
    global contour
    global ed

    set fn [OpenFileDialog contourlfbox $icontour(top)]

    if {$fn=={} || $current(frame)=={}} {
	return
    }

    set w {.ctld}

    set ed(ok) 0
    set ed(color) green
    set ed(width) 1
    set ed(dash) 0
    set ed(frame) $current(frame)
    set ed(original) 0
    if {[file extension [DecompressStrip $fn]] == {.con}} {
	ContourLoadOldDialog $fn
    } else {
	ContourLoadNewDialog $fn
    }
}

proc ContourLoadOldDialog {fn} {
    global ds9
    global current
    global contour
    global ed

    set w {.ctld}

    set ed(ok) 0
    set ed(system) wcs
    set ed(sky) fk5
    set ed(color) green
    set ed(width) 1
    set ed(dash) 0
    set ed(frame) $current(frame)

    SetCoordSystem ed system sky {}
    AdjustCoordSystem ed system

    DialogCreate $w [msgcat::mc {Contour Paste}] ed(ok)

    # Param
    set f [ttk::frame $w.param]

    ttk::label $f.coordtitle -text [msgcat::mc {Coordinate System}]

    CoordMenuButton $f.coordbutton ed system 1 {} {} {}
    CoordMenuEnable $f.coordbutton.menu ed system {} {}

    ttk::label $f.colortitle -text [msgcat::mc {Color}]
    ColorMenuButton $f.colorbutton ed color {}

    ttk::label $f.widthtitle -text [msgcat::mc {Width}]
    ttk::menubutton $f.widthbutton -textvariable ed(width) \
	-menu $f.widthbutton.menu
    WidthDashMenu $f.widthbutton.menu ed width dash {} {}

    grid $f.coordtitle $f.coordbutton -padx 2 -pady 2 -sticky w
    grid $f.colortitle $f.colorbutton -padx 2 -pady 2 -sticky w
    grid $f.widthtitle $f.widthbutton -padx 2 -pady 2 -sticky w

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed(ok) 1} \
	-default active 
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] -command {set ed(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> {set ed(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param -side top -fill both -expand true

    DialogWait $w ed(ok)
    destroy $w

    if {$ed(ok)} {
	set ed(color) [string tolower $ed(color)]
	set before [ContourAuxIds]
	ContourLoadFn $fn [list $ed(color) $ed(width) $ed(dash)] \
	    [list $ed(system) $ed(sky)]
	UpdateContourDialog
	ContourAuxSelect [ContourAuxNew $before]
    }

    set rr $ed(ok)
    unset ed
    return $rr
}

proc ContourLoadNewDialog {fn} {
    global ds9
    global current
    global contour
    global ed

    set w {.ctld}

    set ed(ok) 0
    set ed(color) green
    set ed(width) 1
    set ed(dash) 0
    set ed(frame) $current(frame)
    set ed(original) 0

    DialogCreate $w [msgcat::mc {Contour Paste}] ed(ok)

    # Param
    set f [ttk::frame $w.param1]

    ttk::checkbutton $f.original -text [msgcat::mc {Use Original Color/Width}] \
	-variable ed(original)

    grid $f.original -padx 2 -pady 2 -sticky w

    set f [ttk::frame $w.param2]

    ttk::label $f.colortitle -text [msgcat::mc {Color}]
    ColorMenuButton $f.colorbutton ed color {}

    ttk::label $f.widthtitle -text [msgcat::mc {Width}]
    ttk::menubutton $f.widthbutton -textvariable ed(width) \
	-menu $f.widthbutton.menu
    WidthDashMenu $f.widthbutton.menu ed width dash {} {}

    grid $f.colortitle $f.colorbutton -padx 2 -pady 2 -sticky w
    grid $f.widthtitle $f.widthbutton -padx 2 -pady 2 -sticky w

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed(ok) 1} \
	-default active 
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] -command {set ed(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> {set ed(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    ttk::separator $w.sep2 -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param1 $w.sep2 $w.param2 -side top -fill both -expand true

    DialogWait $w ed(ok)
    destroy $w

    if {$ed(ok)} {
	set ed(color) [string tolower $ed(color)]

	set before [ContourAuxIds]
	if {$ed(original)} {
	    ContourLoadFn $fn {} {}
	} else {
	    ContourLoadFn $fn {} [list $ed(color) $ed(width) $ed(dash)]
	}
	UpdateContourDialog
	ContourAuxSelect [ContourAuxNew $before]
    }

    set rr $ed(ok)
    unset ed
    return $rr
}

proc Contour2Polygons {} {
    global current

    if {$current(frame) != {}} {
	$current(frame) contour create polygon
	$current(frame) contour delete
    }    
}

proc UpdateContourMenu {} {
    global contour
    global current

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateContourMenu"
    }

    if {$current(frame) == {}} {
	return
    }
    if {![$current(frame) has fits]} {
	return
    }

    set contour(view) [$current(frame) has contour]

    if {[$current(frame) has contour]} {
	set contour(color) [$current(frame) get contour color]
	set contour(width) [$current(frame) get contour width]
	set contour(dash) [$current(frame) get contour dash]
	set contour(dashlist) [$current(frame) get contour dashlist]
	set contour(method) [$current(frame) get contour method]
	set contour(smooth) [$current(frame) get contour smooth]
	set contour(numlevel) [$current(frame) get contour number level]
    }

    UpdateContourScale
}

proc UpdateContourScale {} {
    global contour
    global current
    global ds9

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateContourScale"
    }

    if {$current(frame) == {}} {
	return
    }
    if {![$current(frame) has fits]} {
	return
    }

    if {[$current(frame) has contour]} {
	set contour(scale) [$current(frame) get contour colorscale]
	set contour(mode) [$current(frame) get contour clip mode]
	set contour(scope) [$current(frame) get contour clip scope]
	set contour(log) [$current(frame) get contour colorscale log]
	set limits [$current(frame) get contour clip]
	set contour(min) [lindex $limits 0]
	set contour(max) [lindex $limits 1]
    } else {
	if {!($ds9(init) && $contour(init,scale))} {
	    set contour(scale) [$current(frame) get colorscale]
	    set contour(log) [$current(frame) get colorscale log]
	}
	if {!($ds9(init) && $contour(init,mode))} {
	    set contour(mode) [$current(frame) get clip mode]
	}
	if {!($ds9(init) && $contour(init,scope))} {
	    set contour(scope) [$current(frame) get clip scope]
	}
	if {!($ds9(init) && $contour(init,limits))} {
	    set limits [$current(frame) get clip $contour(mode) $contour(scope)]
	    set contour(min) [lindex $limits 0]
	    set contour(max) [lindex $limits 1]
	}
    }
}

proc UpdateContourDialog {} {
    global contour
    global icontour
    global dcontour
    global current

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateContourDialog"
    }

    if {![winfo exists $icontour(top)]} {
	return
    }

    set shown $dcontour(set)
    if {$current(frame) == {}} {
	# no frame: nothing to show a loaded set from
	if {$shown != {}} {
	    set dcontour(set) {}
	    set dcontour(setsel) {}
	    set dcontour(setkey) {}
	    set dcontour(setlabel) [msgcat::mc {Generated}]
	    $dcontour(setmb).menu delete 0 end
	    ContourTableWrite {} {}
	    ContourSetMode
	}
	return
    }

    # set ids belong to one frame and channel
    set key [ContourSetKey]
    if {$key != $dcontour(setkey)} {
	set dcontour(set) {}
	set dcontour(setkey) $key
    }
    set ids [ContourSetMenuBuild]
    if {$dcontour(set) != {} && [lsearch -exact $ids $dcontour(set)] < 0} {
	# deleted
	set dcontour(set) {}
    }
    set dcontour(setsel) $dcontour(set)

    if {![$current(frame) has fits]} {
	# e.g. an empty rgb channel: at least stop showing another
	# channel's set
	if {$shown != {} && $dcontour(set) == {}} {
	    ContourTableWrite {} {}
	    ContourSetMode
	}
	return
    }

    if {$dcontour(set) != {}} {
	ContourAuxTableLoad
    } else {
	ContourFVTableLoad
    }
    ContourSetMode
}

# the generated contours' levels and styles into the table: what the
# table held before a loaded set was shown, if that was for this frame,
# else from the frame
proc ContourFVTableLoad {} {
    global contour
    global dcontour
    global current

    if {[info exists dcontour(fvstash)]} {
	lassign $dcontour(fvstash) key levels styles
	unset dcontour(fvstash)
	if {$key == [ContourSetKey]} {
	    ContourTableWrite $levels $styles
	    return
	}
    }

    if {[$current(frame) has contour]} {
	set levels [$current(frame) get contour level]
	regsub -all "\n" "$levels" " " levels
	if {$levels != {}} {
	    ContourTableWrite $levels [ContourStyleGet $current(frame)]
	    return
	}
    }

    # no contours, show generated levels with this frame's styles
    ContourCheckParams
    ContourTableWrite [ContourGenerateLevels $contour(numlevel)] \
	[ContourStyleGet $current(frame)]
}

# Loaded (aux) contour sets
# Each contour file loaded, or each paste, is a set in the frame
# (get contour aux). The dialog shows either this image's generated
# contours or one set. A set's level values are fixed; its styles can be
# changed per row (one row per distinct level value) and reset to how
# they were loaded.

# frame, plus the channel for rgb/hsv/hls: sets are per channel
proc ContourSetKey {} {
    global current

    set key $current(frame)
    set type [$current(frame) get type]
    switch -- $type {
	rgb - hsv - hls {lappend key [$current(frame) get $type channel]}
    }
    return $key
}

proc ContourAuxIds {} {
    global current

    set ids {}
    if {$current(frame) != {}} {
	foreach ss [$current(frame) get contour aux] {
	    lappend ids [lindex $ss 0]
	}
    }
    return $ids
}

# the id of a set added since the ids were 'before', or {}
proc ContourAuxNew {before} {
    set id [lindex [ContourAuxIds] end]
    if {$id != {} && [lsearch -exact $before $id] < 0} {
	return $id
    }
    return {}
}

# show a set in the dialog, if the dialog is up
proc ContourAuxSelect {id} {
    global icontour

    if {$id != {} && [winfo exists $icontour(top)]} {
	ContourSetSelect $id
    }
}

# rebuild the contour set menu, returns the set ids
proc ContourSetMenuBuild {} {
    global dcontour
    global current

    set m $dcontour(setmb).menu
    $m delete 0 end
    $m add radiobutton -label [msgcat::mc {Generated}] \
	-variable dcontour(setsel) -value {} -command [list ContourSetSelect {}]
    set dcontour(setlabel) [msgcat::mc {Generated}]

    set ids {}
    set sets [$current(frame) get contour aux]
    if {$sets != {}} {
	$m add separator
    }
    foreach ss $sets {
	lassign $ss id name
	lappend ids $id
	set label "$id: $name"
	$m add radiobutton -label $label -variable dcontour(setsel) -value $id \
	    -command [list ContourSetSelect $id]
	if {$id == $dcontour(set)} {
	    set dcontour(setlabel) $label
	}
    }
    return $ids
}

proc ContourSetSelect {id} {
    global icontour
    global dcontour

    if {![winfo exists $icontour(top)]} {
	return
    }
    if {$id != $dcontour(set) && $dcontour(set) == {}} {
	# leaving the generated contours: keep the table, with any edits
	# not applied yet, for when they're shown again
	set dcontour(fvstash) [list [ContourSetKey] {*}[ContourTableRead]]
    }
    set dcontour(set) $id
    UpdateContourDialog
}

# back to the generated contours, before anything uses the table as theirs
proc ContourSetGenerated {} {
    global icontour
    global dcontour

    if {[winfo exists $icontour(top)] && $dcontour(set) != {}} {
	ContourSetSelect {}
    }
}

# the selected set's rows into the table
proc ContourAuxTableLoad {} {
    global dcontour
    global current

    for {set ii 0} {$ii<$dcontour(nrow)} {incr ii} {
	foreach kk {lev color width dash dashlist} {
	    unset -nocomplain dcontour($kk,$ii)
	}
    }

    set rows [$current(frame) get contour aux style $dcontour(set)]
    set dcontour(nrow) [llength $rows]
    set ii 0
    foreach rr $rows {
	ContourAuxTableSetRow $ii $rr
	incr ii
    }
    ContourTableSetLast {}
    ContourTableBuild
}

proc ContourAuxTableSetRow {ii row} {
    global dcontour

    lassign $row level color width dash length gap
    set dcontour(lev,$ii) $level
    set dcontour(color,$ii) $color
    set dcontour(width,$ii) $width
    set dcontour(dash,$ii) [expr {$dash ? {dash} : {solid}}]
    set dcontour(dashlist,$ii) [list $length $gap]
}

# the selected set's styles into the table, rows kept (no rebuild, so it
# is safe from a row's own menu)
proc ContourAuxTableRefresh {} {
    global dcontour
    global current

    set rows [$current(frame) get contour aux style $dcontour(set)]
    if {[llength $rows] != $dcontour(nrow)} {
	ContourAuxTableLoad
	return
    }
    set ii 0
    foreach rr $rows {
	ContourAuxTableSetRow $ii $rr
	incr ii
    }
    ContourTableSwatches
}

# send row src's style to row dst (a row number or 'all') of the set
proc ContourAuxStyleSend {src dst} {
    global dcontour
    global current

    if {$current(frame) == {}} {
	return
    }
    set color $dcontour(color,$src)
    set width $dcontour(width,$src)
    set dash [expr {$dcontour(dash,$src) == {dash} ? 1 : 0}]
    lassign $dcontour(dashlist,$src) length gap
    if {[catch {$current(frame) contour aux style $dcontour(set) $dst \
		    $color $width $dash $length $gap}]} {
	Error "[msgcat::mc {Invalid contour level style}]: $color $width $dash $length $gap"
    }
    # the table shows what the frame has
    ContourAuxTableRefresh
}

proc ContourAuxResetRow {ii} {
    global dcontour
    global current

    $current(frame) contour aux reset $dcontour(set) $ii
    ContourTableSetLast $ii
    ContourAuxTableRefresh
}

# enable what applies to the selected contours: a loaded set's levels,
# and so everything that makes levels, are fixed
proc ContourSetMode {} {
    global icontour
    global dcontour

    set w $icontour(top)
    set mb $icontour(mb)
    set aux [expr {$dcontour(set) != {}}]
    set st [expr {$aux ? {disabled} : {normal}}]

    ContourWidgetState $w.param $aux
    $w.buttons.apply configure -state $st
    $w.buttons.generate configure -state $st

    # menubar cascades that only make levels
    for {set ii 0} {$ii <= [$mb index end]} {incr ii} {
	if {[$mb type $ii] == {cascade} &&
	    [lsearch -exact [list $mb.width $mb.scale $mb.limit \
				 $mb.scope $mb.method] \
		 [$mb entrycget $ii -menu]] >= 0} {
	    $mb entryconfigure $ii -state $st
	}
    }
    ContourMenuState $mb.file $st \
	{ContourApplyDialog ContourGenerateDialog ContourLoadLevels \
	     ContourSaveLevels}
    # the global color is the generated contours', but Reset Level Styles
    # applies to a set too
    ContourMenuState $mb.color $st {} ContourStyleClearDialog
}

# the ttk widgets under w (the parameter panel is all ttk)
proc ContourWidgetState {w disabled} {
    foreach cc [winfo children $w] {
	if {[string match {T*} [winfo class $cc]]} {
	    $cc state [expr {$disabled ? {disabled} : {!disabled}}]
	}
	ContourWidgetState $cc $disabled
    }
}

# set the state of a menu's entries whose command is in 'only' (all if
# 'only' is {}), except those whose command is in 'except'
proc ContourMenuState {m st only {except {}}} {
    for {set ii 0} {$ii <= [$m index end]} {incr ii} {
	switch -- [$m type $ii] {
	    separator - tearoff {continue}
	}
	set cmd [$m entrycget $ii -command]
	if {$only != {} && [lsearch -exact $only $cmd] < 0} {
	    continue
	}
	if {[lsearch -exact $except $cmd] >= 0} {
	    continue
	}
	$m entryconfigure $ii -state $st
    }
}

proc ContourLogDialog {} {
    EntryDialogGlobal [msgcat::mc {Scale}] [msgcat::mc {Log Exponent}] 10 contour log
}

proc ContourBackup {ch which fdir rdir} {
    # delete old contours, once per frame: the channels of an rgb/hsv/hls
    # frame share fdir
    foreach ff [glob -directory $fdir -nocomplain "aux*.ctr"] {
	catch {file delete -force $ff}
    }

    switch [$which get type] {
	base -
	3d {ContourBackupBase $ch $which $fdir $rdir}
	rgb {ContourBackupRGB $ch $which $fdir $rdir}
	hsv {ContourBackupHSV $ch $which $fdir $rdir}
	hls {ContourBackupHLS $ch $which $fdir $rdir}
    }
}

# tag: the channel, for rgb/hsv/hls, so their files don't collide
proc ContourBackupBase {ch which fdir rdir {tag {}}} {
    if {[$which has contour]} {
	set color [$which get contour color]
	set width [$which get contour width]
	set dash [$which get contour dash]
	set dashlist [$which get contour dashlist]
	set method [$which get contour method]
	set numlevel [$which get contour number level]
	set smooth [$which get contour smooth]
	set scale [$which get contour colorscale]
	set log [$which get contour colorscale log]
	set mode [$which get contour clip mode]
	set scope [$which get contour clip scope]
	set limits [$which get contour clip]
	set levels [$which get contour level]

	puts $ch "$which contour create $color $width $dash $method $numlevel $smooth $scale $log $mode $scope $limits \{\"$levels\"\}"
	puts $ch "$which contour dashlist [lindex $dashlist 0] [lindex $dashlist 1]"
    }

    # kept by the frame even with contours off
    # only when used, so older versions can still read the backup
    set styles [$which get contour style]
    if {$styles != {}} {
	puts $ch "$which contour style clear"
	foreach ss $styles {
	    lassign $ss idx color width dash length gap
	    # eval'd on restore, the frame needs a literal {}
	    if {$color == {}} {
		set color "{{}}"
	    }
	    puts $ch "$which contour style $idx $color $width $dash $length $gap"
	}
    }

    # loaded contours: a file per set, so each restores as its own set.
    # The name line is caught so older versions can still read the backup.
    # A HEALPix projection window is rebuilt to fit the frame and zoom,
    # so its pixels at restore aren't those at backup: save on the sky
    set sys physical
    if {[HPXFrameIsWindow $which]} {
	set sys wcs
    }
    foreach ss [$which get contour aux] {
	lassign $ss id name
	set ff "aux$tag$id.ctr"
	$which contour save aux $id \"$fdir/$ff\" $sys fk5
	puts $ch "$which contour load \{\"$rdir/$ff\"\}"
	set getid "\[lindex \[lindex \[$which get contour aux\] end\] 0\]"
	puts $ch "catch {$which contour aux name $getid [list "{$name}"]}"
    }
}

proc ContourBackupRGB {ch which fdir rdir} {
    set sav [$which get rgb channel]
    foreach cc {red green blue} {
	$which rgb channel $cc
	puts $ch "$which rgb channel $cc"
	ContourBackupBase $ch $which $fdir $rdir "${cc}_"
    }
    $which rgb channel $sav
    puts $ch "$which rgb channel $sav"
}

proc ContourBackupHSV {ch which fdir rdir} {
    set sav [$which get hsv channel]
    foreach cc {hue saturation value} {
	$which hsv channel $cc
	puts $ch "$which hsv channel $cc"
	ContourBackupBase $ch $which $fdir $rdir "${cc}_"
    }
    $which hsv channel $sav
    puts $ch "$which hsv channel $sav"
}

proc ContourBackupHLS {ch which fdir rdir} {
    set sav [$which get hls channel]
    foreach cc {hue lightness saturation} {
	$which hls channel $cc
	puts $ch "$which hls channel $cc"
	ContourBackupBase $ch $which $fdir $rdir "${cc}_"
    }
    $which hls channel $sav
    puts $ch "$which hls channel $sav"
}

proc PrefsDialogContour {} {
    global dprefs

    set w $dprefs(tab)

    $dprefs(listbox) insert {} end -id [ttk::frame $w.contour] \
	-text [msgcat::mc {Contours}]

    set f [ttk::labelframe $w.contour.param -text [msgcat::mc {Contours}]]

    ttk::label $f.mtitle -text [msgcat::mc {Method}]
    ttk::menubutton $f.method -textvariable pcontour(method) \
	-menu $f.method.menu

    global pcontour
    ttk::label $f.ctitle -text [msgcat::mc {Color}]
    ColorMenuButton $f.color pcontour color {}

    ttk::label $f.wtitle -text [msgcat::mc {Width}]
    ttk::menubutton $f.width -textvariable pcontour(width) -menu $f.width.menu
    WidthDashMenu $f.width.menu pcontour width dash {} {} dashlist {}

    grid $f.mtitle $f.method -padx 2 -pady 2 -sticky w
    grid $f.ctitle $f.color -padx 2 -pady 2 -sticky w
    grid $f.wtitle $f.width -padx 2 -pady 2 -sticky w

    set m $f.method.menu 
    ThemeMenu $m
    $m add radiobutton -label [msgcat::mc {Block}] \
	-variable pcontour(method) -value block
    $m add radiobutton -label [msgcat::mc {Smooth}] \
	-variable pcontour(method) -value smooth

    pack $f -side top -fill both -expand true
}

proc ProcessContourCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    # we need to be realized
    ProcessRealizeDS9

    contour::YY_FLUSH_BUFFER
    contour::yy_scan_string [lrange $var $i end]
    contour::yyparse
    incr i [expr $contour::yycnt-1]
}

# frame contour load, decompressing fn first if needed
proc ContourLoadFn {fn pre post} {
    global current

    if {[catch {DecompressToTmp $fn} tmp]} {
	Error "[msgcat::mc {Unable to load contour file}] $fn\n$tmp"
	return
    }

    try {
	$current(frame) contour load {*}$pre "\{$tmp\}" {*}$post
    } finally {
	DecompressCleanup $tmp
    }
}

proc ContourCmdLoad {fn} {
    global current

    if {$current(frame)=={} || $fn=={}} {
	return
    }

    if {![file exists $fn]} {
	Error "[msgcat::mc {File not found}]: $fn"
	return
    }
    
    ContourLoadFn $fn {} {}
    FileLast contourlfbox $fn
    UpdateContourDialog
}

proc ContourCmdLoadOrg {fn sys sky color width dash} {
    global current

    if {$current(frame)=={} || $fn=={}} {
	return
    }

    if {![file exists $fn]} {
	Error "[msgcat::mc {File not found}]: $fn"
	return
    }
    
    ContourLoadFn $fn [list $color $width $dash] [list $sys $sky]
    FileLast contourlfbox $fn
    UpdateContourDialog
}

proc ContourCmdSave {fn sys sky} {
    global current

    if {$current(frame)=={} || $fn=={}} {
	return
    }

    $current(frame) contour save $fn $sys $sky
    FileLast contoursfbox $fn
}

proc ContourCmdLoadLevels {fn} {
    global current

    if {$current(frame)=={} || $fn=={}} {
	return
    }

    if {![file exists $fn]} {
	Error "[msgcat::mc {File not found}]: $fn"
	return
    }

    ContourDialog
    ContourSetGenerated
    ContourLoadLevelsNow $fn
    UpdateContour
}

proc ContourCmdSaveLevels {fn} {
    global current

    if {$current(frame)=={} || $fn=={}} {
	return
    }

    ContourDialog
    ContourSetGenerated
    ContourSaveLevelsNow $fn
}

proc ContourCmdPaste {sys sky color width dash} {
    global current
    global contour

    if {$current(frame) != {} && $contour(copy) != {}} {
	set cc [$contour(copy) get contour $sys $sky]
	$current(frame) contour paste cc $color $width $dash
    }
}

proc ContourCmdGenerateDialog {which value} {
    global contour

    ContourDialog
    set contour($which) $value
    ContourGenerateDialog
    UpdateContour
}

proc ContourCmdScale {which value} {
    global contour

    set contour(init,scale) 1
    ContourDialog

    set contour($which) $value
    ContourGenerateDialog
    UpdateContour
}

proc ContourCmdMode {which value} {
    global contour

    set contour(init,$which) 1
    ContourDialog

    set contour($which) $value
    ContourModeDialog
    ContourGenerateDialog
    UpdateContour
}

proc ContourCmdLimits {min max} {
    global contour

    set contour(init,limits) 1
    ContourDialog

    set contour(min) $min
    set contour(max) $max
    set contour(mode) user
    ContourGenerateDialog
    UpdateContour
}

proc ContourCmdLevels {str} {
    global dcontour

    ContourDialog
    ContourSetGenerated
    if {[string first {=} $str] != -1} {
	lassign [ContourParseLines $str] levels styles
	ContourTableWrite $levels $styles
    } else {
	ContourTableSetLevels [regexp -all -inline {\S+} $str]
    }
    UpdateContour
}

proc ContourCmdStyle {idx str} {
    global dcontour

    ContourDialog
    ContourSetGenerated
    lassign [ContourTableRead] levels styles
    if {![string is integer -strict $idx] ||
	$idx < 0 || $idx >= [llength $levels]} {
	Error "[msgcat::mc {Invalid contour level}]: $idx"
	return
    }
    ContourTableWrite $levels [lreplace $styles $idx $idx \
				  [ContourStyleFormat [ContourStyleParse $str]]]
    UpdateContour
}

proc ContourCmdStyleArgs {idx color {width 0} {dash -1} {length 0} {gap 0}} {
    # keyword form, 'color=red width=2 ...'
    if {[string first {=} $color] != -1} {
	ContourCmdStyle $idx $color
	return
    }
    ContourCmdStyle $idx \
	[ContourStyleFormat [list $color $width $dash $length $gap]]
}

proc ContourCmdStyleClear {} {
    ContourDialog
    ContourSetGenerated
    ContourStyleClearDialog
}

proc ContourCmdGenerate {} {
    ContourDialog
    ContourGenerateDialog
    UpdateContour
}

# loaded (aux) contour sets from the command line / XPA / SAMP

# a frame aux command (reset, name, delete), errors reported
proc ContourCmdAux {cmd id args} {
    global current

    if {$current(frame) == {}} {
	return
    }
    switch -- $cmd {
	delete {set rr [catch {$current(frame) contour delete aux $id} msg]}
	default {set rr [catch {$current(frame) contour aux $cmd $id {*}$args} msg]}
    }
    if {$rr} {
	Error $msg
	return
    }
    UpdateContourDialog
}

proc ContourCmdAuxSave {id fn sys sky} {
    global current

    if {$current(frame) == {} || $fn == {}} {
	return
    }
    if {[catch {$current(frame) contour save aux $id "\{$fn\}" $sys $sky} msg]} {
	Error $msg
	return
    }
    FileLast contoursfbox $fn
}

# style of one row (or all) of a set. Either keywords, as one string
# 'color=red width=2 dash=yes dashlist=4 2', or positional
# color [width [dash [length gap]]]. What isn't given is kept, per row.
proc ContourCmdAuxStyle {id row color {width 0} {dash -1} {length 0} {gap 0}} {
    global current

    if {$current(frame) == {}} {
	return
    }
    if {[string first {=} $color] != -1} {
	set new [ContourStyleParse $color]
    } else {
	set new [list [string tolower $color] $width $dash $length $gap]
    }

    if {[catch {$current(frame) get contour aux style $id} rows]} {
	Error $rows
	return
    }
    if {$row == {all}} {
	set which {}
	for {set ii 0} {$ii<[llength $rows]} {incr ii} {
	    lappend which $ii
	}
    } else {
	if {$row >= [llength $rows]} {
	    Error "[msgcat::mc {Invalid contour level}]: $row"
	    return
	}
	set which $row
    }

    foreach ii $which {
	lassign [lrange [lindex $rows $ii] 1 end] cc ww dd ll gg
	lassign $new nc nw nd nl ng
	if {$nc != {}} {set cc $nc}
	if {$nw > 0} {set ww $nw}
	if {$nd >= 0} {set dd $nd}
	if {$nl > 0 && $ng > 0} {
	    set ll $nl
	    set gg $ng
	}
	# the first row's error stops before any row has changed
	if {[catch {$current(frame) contour aux style $id $ii \
			$cc $ww $dd $ll $gg} msg]} {
	    Error $msg
	    break
	}
    }
    UpdateContourDialog
}

proc ProcessSendContourCmd {proc id param sock fn} {
    global parse
    set parse(proc) $proc
    set parse(id) $id
    set parse(sock) $sock
    set parse(fn) $fn

    contoursend::YY_FLUSH_BUFFER
    contoursend::yy_scan_string $param
    contoursend::yyparse
}

proc ContourSendCmdLimits {} {
    global parse
    global contour

    $parse(proc) $parse(id) "$contour(min) $contour(max)\n"
}

proc ContourSendCmdLevels {} {
    global parse
    global dcontour

    ContourDialog
    ContourSetGenerated
    lassign [ContourTableRead] levels styles
    # same output as the old levels text box, which ended with a blank line
    $parse(proc) $parse(id) "[join $levels \n]\n\n"
}

proc ContourSendCmdStyle {} {
    global parse

    ContourDialog
    ContourSetGenerated
    lassign [ContourTableRead] levels styles
    set rr {}
    set ii 0
    foreach ss $styles {
	if {$ss != {}} {
	    append rr "$ii $ss\n"
	}
	incr ii
    }
    $parse(proc) $parse(id) $rr
}

# one line per set: id name rows, as a Tcl list
proc ContourSendCmdAux {} {
    global parse
    global current

    set rr {}
    if {$current(frame) != {}} {
	foreach ss [$current(frame) get contour aux] {
	    append rr "$ss\n"
	}
    }
    $parse(proc) $parse(id) $rr
}

# one line per row: row level and the style as keywords
proc ContourSendCmdAuxStyle {id} {
    global parse
    global current

    if {$current(frame) == {}} {
	return
    }
    if {[catch {$current(frame) get contour aux style $id} rows]} {
	Error $rows
	return
    }
    set rr {}
    set ii 0
    foreach row $rows {
	lassign $row level color width dash length gap
	append rr "$ii $level [ContourStyleFormat \
		[list $color $width $dash $length $gap]]\n"
	incr ii
    }
    $parse(proc) $parse(id) $rr
}
