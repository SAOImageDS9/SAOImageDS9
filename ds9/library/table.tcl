#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc TBLGetURL {varname url query get_or_post} {
    upvar #0 $varname var
    global $varname
    global ihttp

    # save just in case of redirection
    set var(qq) $query

    ARStatus $varname [msgcat::mc {Loading}]


    if {$get_or_post == "POST" } {
        set get_cmd [list http::geturl $url -query $query -timeout $ihttp(timeout) -headers "[ProxyHTTP]" ]
    } else {
        set get_cmd [list http::geturl $url?$query -timeout $ihttp(timeout) -headers "[ProxyHTTP]" ]
    }

    if {$var(sync)} {
	if {![catch {set var(token) [eval $get_cmd]}]} {
	    global errorInfo
	    set errorInfo {}

	    set var(active) 1
	    TBLGetURLFinish $varname $var(token)
	} else {
	    eval [list $var(proc,error) $varname "[msgcat::mc {Unable to locate URL}] $url"]
	}
    } else {
        lappend get_cmd -command "[list TBLGetURLFinish $varname ]"
	if {![catch {set var(token) [eval $get_cmd]}]} {
	    global errorInfo
	    set errorInfo {}

	    set var(active) 1
	} else {
	    eval [list $var(proc,error) $varname "[msgcat::mc {Unable to locate URL}] $url"]
	}
    }
}

proc TBLGetURLFinish {varname token} {
    upvar #0 $varname var
    global $varname

    set nn [HTTPRedirectTake $varname]

    if {!($var(active))} {
	ARCancelled $varname
	return
    }

    upvar #0 $token t

    # Log it
    HTTPLog $token

    # no reply at all: there is no code to report, say why
    set status [http::status $token]
    if {$status != {ok}} {
	global ihttp
	set host [lindex [split $t(url) /] 2]
	switch -- $status {
	    timeout {set why "[msgcat::mc {no response after}] [expr {$ihttp(timeout)/1000}] [msgcat::mc {seconds}]"}
	    eof {set why [msgcat::mc {connection closed without a reply}]}
	    default {set why [http::error $token]}
	}
	TBLError $varname "[msgcat::mc {Unable to load from}] $host: $why"
	return
    }

    # Code
    set code [http::ncode $token]

    # Result?
    switch -- $code {
	200 -
	203 -
	404 -
	503 {eval [list $var(proc,exec) $varname]}

	201 -
	300 -
	301 -
	302 -
	303 -
	305 -
	307 {
	    foreach {name value} $t(meta) {
		if {[regexp -nocase ^location$ $name]} {
		    # clean up and resubmit
		    http::cleanup $token
		    unset var(token)

		    if {![HTTPRedirectOK $varname $nn]} {
			TBLError $varname [HTTPRedirectMsg $value]
			return
		    }
		    eval [list $var(proc,load) $varname $value $var(qq)]
		}
	    }
	}

	default {
	    eval [list $var(proc,error) $varname "[msgcat::mc {Error code was returned}] $code"]
	}
    }
}

# show an error in the dialog's status, and report it to the caller of
# a synchronous (XPA, SAMP, command line) request
proc TBLError {varname msg} {
    upvar #0 $varname var
    global $varname
    global errorInfo

    set errorInfo {}
    eval [list $var(proc,error) $varname $msg]
    if {$var(sync)} {
	Error $msg
    }
}

proc TBLClearFrame {layer} {
    global current

    if {$current(frame) != {}} {
	$current(frame) marker $layer delete all
    }
}

proc TBLValidDB {varname} {
    upvar #0 $varname var
    global $varname

    if {[info exists var(Nrows)] &&
	[info exists var(Ncols)] &&
	[info exists var(Header)]} {
	return 1
    } else {
	return 0
    }
}

proc TBLStatusRows {varname rowlist} {
    upvar #0 $varname var
    global $varname

    # rowlist start at 1
    if {[llength $rowlist]>0} {
	ARStatus $varname "[msgcat::mc {Row}] [join $rowlist {,}]"
    } else {
	ARStatus $varname {}
    }
}

proc TBLSelectTimer {varname layer} {
    upvar #0 $varname var
    global $varname

    switch -- $var(blink) {
	0 {
	    set var(blink) 0
	    set var(blink,count) 0
	    set var(blink,marker) {}
	    set var(blink,marker,color) {}
	}
	1 {
	    for {set ii 0} {$ii<[llength $var(blink,marker)]} {incr ii} {
		set mm [lindex $var(blink,marker) $ii]
		set clr [lindex $var(blink,marker,color) $ii]

		if {[info commands $var(frame)] != {}} {
		    if {[$var(frame) has fits]} {
			if {$var(blink,count) < 4} {
			    switch $clr {
				red {$var(frame) marker $layer $mm color green}
				default {$var(frame) marker $layer $mm color red}
			    }
			}
			$var(frame) marker $layer $mm highlite
		    }
		}
	    }

	    incr ${varname}(blink,count)
	    if {$var(blink,count) < 5} {
		set var(blink) 2
	    } else {
		set var(blink) 0
	    }

	    after 250 [list TBLSelectTimer $varname $layer]
	}
	2 {
	    for {set ii 0} {$ii<[llength $var(blink,marker)]} {incr ii} {
		set mm [lindex $var(blink,marker) $ii]
		set clr [lindex $var(blink,marker,color) $ii]

		if {[info commands $var(frame)] != {}} {
		    if {[$var(frame) has fits]} {
			$var(frame) marker $layer $mm color $clr
			$var(frame) marker $layer $mm unhighlite
		    }
		}
	    }
	    set var(blink) 1

	    after 250 [list TBLSelectTimer $varname $layer]
	}
    }
}

proc TBLSelectTimerCancel {varname layer} {
    upvar #0 $varname var
    global $varname

    if {$var(blink)} {
	# cancel our pending blink, not everyone's afters
	set cmd [list TBLSelectTimer $varname $layer]
	foreach id [after info] {
	    if {[lindex [after info $id] 0] == $cmd} {
		after cancel $id
	    }
	}

	for {set ii 0} {$ii<[llength $var(blink,marker)]} {incr ii} {
	    set mm [lindex $var(blink,marker) $ii]
	    set clr [lindex $var(blink,marker,color) $ii]

	    if {[info commands $var(frame)] != {}} {
		if {[$var(frame) has fits]} {
		    $var(frame) marker $layer $mm color $clr
		}
	    }
	}
    }

    # the table selection is driving this, keep it
    set var(quiet) 1
    $var(frame) marker $layer $varname unhighlite
    set var(quiet) 0

    # init timer vars
    set var(blink) 0
    set var(blink,count) 0
    set var(blink,marker) {}
    set var(blink,marker,color) {}
}

proc TBLCrosshair {varname} {
    upvar #0 $varname var
    global $varname

    if {[info commands $var(frame)] == {}} {
	return
    }

    if {![$var(frame) has fits]} {
	return
    }

    set var(name) {}
    set var(x) {}
    set var(y) {}

    if {[$var(frame) has wcs celestial $var(system)]} {
	set coord [$var(frame) get crosshair \
		       $var(system) $var(sky) $var(skyformat)]
	set var(x) [lindex $coord 0]
	set var(y) [lindex $coord 1]
    }
}

proc TBLPanTo {varname mk layer} {
    upvar #0 $varname var
    global $varname

    if {[info commands $var(frame)] == {}} {
	return
    }

    if {![$var(frame) has fits]} {
	return
    }

    # pan to first region
    if {$var(panto) && $mk != {}} {
	set tt [$var(frame) get marker $layer $mk tag]
	if {$tt!={}} {
	    set cc [$var(frame) get marker $layer $tt center \
			$var(psystem) $var(psky)]
	    PanToFrame $var(frame) [lindex $cc 0] [lindex $cc 1] \
		$var(psystem) $var(psky)
	}
    }
}

proc TBLUpdate {varname} {
    upvar #0 $varname var
    global $varname

    if {[info commands $var(frame)] == {}} {
	return
    }

    if {![$var(frame) has fits]} {
	return
    }

    set var(name) {}
    set var(x) {}
    set var(y) {}
    set var(radius) {}

    if {[$var(frame) has wcs celestial $var(system)]} {
	set coord [$var(frame) get fits center \
		       $var(system) $var(sky) $var(skyformat)]
	set var(x) [lindex $coord 0]
	set var(y) [lindex $coord 1]

	set size [$var(frame) get fits size \
		      $var(system) $var(sky) $var(rformat)]
	set ww [lindex $size 0]
	set hh [lindex $size 1]
	set var(radius) [expr ($ww+$hh)/4]
    }
}

proc TBLWCSMenuUpdate {varname} {
    upvar #0 $varname var
    global $varname

    ARCoord $varname

    set var(psystem) $var(system)
    set var(psky) $var(sky)
    CoordMenuButtonCmd $varname psystem psky {}
}

proc TBLUpdateFont {ll} {
    foreach varname $ll {
	upvar #0 $varname var
	global $varname

	$var(tbl) configure -font [font actual TkDefaultFont]
    }
}

# Scroll

proc TBLBindMouseWheel {varname} {
    upvar #0 $varname var
    global $varname
    global ds9

    # break keeps the Table class bindings from scrolling a second time
    switch $ds9(wm) {
	x11 {
	    bind $var(tbl) <Button-4> "[list TBLYScroll $varname 120]; break"
	    bind $var(tbl) <Button-5> "[list TBLYScroll $varname -120]; break"
	    bind $var(tbl) <Shift-Button-4> \
		"[list TBLXScroll $varname 120]; break"
	    bind $var(tbl) <Shift-Button-5> \
		"[list TBLXScroll $varname -120]; break"
	    bind $var(tbl) <MouseWheel> "[list TBLYScroll $varname %D]; break"
	    bind $var(tbl) <Shift-MouseWheel> \
		"[list TBLXScroll $varname %D]; break"
	}
	aqua -
	win32 {
	    bind $var(tbl) <MouseWheel> "[list TBLYScroll $varname %D]; break"
	}
    }
}

# Tk reports 120 per wheel notch; scroll 3 rows/cols per notch, as the
# Tk listbox does. Smaller deltas from high resolution wheels still
# move at least one.
proc TBLWheelUnits {delta} {
    set nn [expr {round(-$delta*3.0/120)}]
    if {$nn == 0 && $delta != 0} {
	set nn [expr {$delta > 0 ? -1 : 1}]
    }
    return $nn
}

proc TBLXScroll {varname delta} {
    upvar #0 $varname var
    global $varname

    $var(tbl) xview scroll [TBLWheelUnits $delta] units
}

proc TBLYScroll {varname delta} {
    upvar #0 $varname var
    global $varname

    $var(tbl) yview scroll [TBLWheelUnits $delta] units
}

# Cut/Copy

proc TBLCopy {varname} {
    upvar #0 $varname var
    global $varname

    set w [focus -displayof $var(top)]
    if {$w == $var(tbl)} {
	TBLCopyTable $varname
    } else {
	EntryCopy $var(top)
    }
}

proc TBLCut {varname} {
    upvar #0 $varname var
    global $varname

    set w [focus -displayof $var(top)]
    if {$w == $var(tbl)} {
	TBLCopyTable $varname
    } else {
	EntryCut $var(top)
    }
}

proc TBLCopyTable {varname} {
    upvar #0 $varname var
    global $varname

    set w [focus -displayof $var(top)]

    set sel [$var(tbl) curselection]
    set data {}
    set row [lindex [split [lindex $sel 0] ,] 0]
    foreach ss $sel {
	set rr [lindex [split $ss ,] 0]
	if {$rr != $row} {
	    append data "\n"
	    set row $rr
	} else {
	    if {$data != {}} {
		append data "\t"
	    }
	}
	append data "[$var(tbl) get $ss]"
    }
    append data "\n"
    clipboard clear -displayof $w
    clipboard append -displayof $w $data
}

# Copy Cell
#   tables select whole rows (or columns), so track the clicked cell
#   ourselves and draw it unselected inside the selection, like a
#   spreadsheet. tktable only draws its active tag when -state normal
#
#   TBLCellInit varname ?-select row|none? ?-mark 1|0?
#     -select row   right-click selects the row, like a left click
#     -select none  right-click leaves the selection alone
#     -mark 0       no cell mark, only the right-click menu

proc TBLCellInit {varname args} {
    upvar #0 $varname var
    global $varname
    global ds9

    array set opts {-select row -mark 1}
    array set opts $args

    set var(cell) {}
    set var(cell,menu) {}
    set var(cell,select) $opts(-select)
    set var(cell,mark) $opts(-mark)
    set var(cell,sync) {}

    set m $var(tbl).menu
    ThemeMenu $m
    $m configure -tearoff 0
    $m add command -label [msgcat::mc {Copy Value}] \
	-command [list TBLCellMenuCopy $varname value]
    $m add command -label [msgcat::mc {Copy Row}] \
	-command [list TBLCellMenuCopy $varname row]
    $m add command -label [msgcat::mc {Copy Column Name}] \
	-command [list TBLCellMenuCopy $varname col]

    switch $ds9(wm) {
	x11 -
	win32 {
	    bind $var(tbl) <Button-3> [list TBLCellMenu $varname %x %y %X %Y]
	}
	aqua {
	    if {[package vcompare [package provide Tk] 9.0] >= 0} {
		bind $var(tbl) <Button-3> \
		    [list TBLCellMenu $varname %x %y %X %Y]
	    } else {
		bind $var(tbl) <Button-2> \
		    [list TBLCellMenu $varname %x %y %X %Y]
	    }
	}
    }

    if {!$var(cell,mark)} {
	return
    }

    $var(tbl) tag configure cell -relief solid -borderwidth 2 \
	-fg [ThemeTreeForeground] -bg [ThemeTreeBackground]
    $var(tbl) tag raise cell

    bind $var(tbl) <${ds9(shiftctrl)}C> [list TBLCopyCell $varname]

    # after the Table class bindings, so the selection and the
    # browsecommand are done
    set bt TBLCell$varname
    bind $bt <ButtonRelease-1> [list TBLCellRelease $varname %x %y]
    set tags [bindtags $var(tbl)]
    set ii [lsearch $tags Table]
    bindtags $var(tbl) [linsert $tags [expr $ii+1] $bt]

    # drop the mark when its cell leaves the selection
    trace add execution $var(tbl) leave [list TBLCellTrace $varname]
}

# is rc a data cell, not a title or a blank cell past the data
proc TBLCellData {varname rr cc} {
    upvar #0 $varname var
    global $varname

    if {![string is integer -strict $rr] || ![string is integer -strict $cc]} {
	return 0
    }
    set r0 [expr [$var(tbl) cget -roworigin]+[$var(tbl) cget -titlerows]]
    set c0 [expr [$var(tbl) cget -colorigin]+[$var(tbl) cget -titlecols]]
    if {$rr < $r0 || $cc < $c0} {
	return 0
    }

    upvar #0 [$var(tbl) cget -variable] db
    return [info exists db($rr,$cc)]
}

proc TBLCellSet {varname rc} {
    upvar #0 $varname var
    global $varname

    TBLCellClear $varname

    set rr [lindex [split $rc ,] 0]
    set cc [lindex [split $rc ,] 1]
    if {![TBLCellData $varname $rr $cc]} {
	return
    }
    # control-click can unselect it
    if {![$var(tbl) selection includes $rr,$cc]} {
	return
    }

    set var(cell) $rr,$cc
    $var(tbl) tag cell cell $var(cell)
}

proc TBLCellClear {varname} {
    upvar #0 $varname var
    global $varname

    if {![info exists ${varname}(cell)]} {
	return
    }
    if {$var(cell) != {}} {
	$var(tbl) tag cell {} $var(cell)
	set var(cell) {}
    }
}

proc TBLCellRelease {varname x y} {
    upvar #0 $varname var
    global $varname

    # not after a column border drag
    if {$::tktable::Priv(borderInfo) != {}} {
	return
    }
    TBLCellSet $varname [$var(tbl) index @$x,$y]
}

# selection set/clear: check the mark once the dust settles
proc TBLCellTrace {varname cmd code result op} {
    upvar #0 $varname var
    global $varname

    if {[lindex $cmd 1] != {selection}} {
	return
    }
    if {[lindex $cmd 2] != {set} && [lindex $cmd 2] != {clear}} {
	return
    }
    if {![info exists ${varname}(cell,sync)]} {
	return
    }
    # already pending
    if {$var(cell,sync) != {} && [lsearch [after info] $var(cell,sync)] != -1} {
	return
    }
    set var(cell,sync) [after idle [list TBLCellSync $varname]]
}

proc TBLCellSync {varname} {
    upvar #0 $varname var
    global $varname

    if {![info exists ${varname}(cell,sync)]} {
	return
    }
    set var(cell,sync) {}
    if {![winfo exists $var(tbl)] || $var(cell) == {}} {
	return
    }
    if {![$var(tbl) selection includes $var(cell)]} {
	TBLCellClear $varname
    }
}

proc TBLCellMenu {varname x y X Y} {
    upvar #0 $varname var
    global $varname

    # leave column border drags to the resize binding
    set bb [$var(tbl) border mark $x $y]
    if {[lindex $bb 1] != {}} {
	return
    }

    set rc [$var(tbl) index @$x,$y]
    set rr [lindex [split $rc ,] 0]
    set cc [lindex [split $rc ,] 1]

    set ro [$var(tbl) cget -roworigin]
    set r0 [expr $ro+[$var(tbl) cget -titlerows]]
    set c0 [expr [$var(tbl) cget -colorigin]+[$var(tbl) cget -titlecols]]

    if {[TBLCellData $varname $rr $cc]} {
	switch -- $var(cell,select) {
	    row {TBLCellSelectRow $varname $rr $cc}
	    none {}
	}
	if {$var(cell,mark) && [$var(tbl) selection includes $rr,$cc]} {
	    TBLCellSet $varname $rr,$cc
	}
	set state normal
    } elseif {$rr < $r0 && $cc >= $c0} {
	# column header
	set state disabled
    } else {
	return
    }

    set var(cell,menu) $rr,$cc
    if {$r0 > $ro} {
	set colstate normal
    } else {
	set colstate disabled
    }

    set m $var(tbl).menu
    $m entryconfigure [msgcat::mc {Copy Value}] -state $state
    $m entryconfigure [msgcat::mc {Copy Row}] -state $state
    $m entryconfigure [msgcat::mc {Copy Column Name}] -state $colstate

    focus $var(tbl)
    tk_popup $m $X $Y
}

# act like a left click if the row is not already selected,
# so the table and whatever follows its selection agree
proc TBLCellSelectRow {varname rr cc} {
    upvar #0 $varname var
    global $varname

    set browse 0
    if {![$var(tbl) selection includes $rr,$cc]} {
	$var(tbl) selection clear all
	$var(tbl) selection set $rr,$cc
	set browse 1
    }
    # activate only runs the browsecommand if the active cell moves
    if {[$var(tbl) index active] != "$rr,$cc"} {
	$var(tbl) activate $rr,$cc
    } elseif {$browse} {
	set cmd [$var(tbl) cget -browsecommand]
	if {$cmd != {}} {
	    uplevel #0 [string map [list %s $rr,$cc %S $rr,$cc] $cmd]
	}
    }
}

proc TBLCellMenuCopy {varname which} {
    upvar #0 $varname var
    global $varname

    set rr [lindex [split $var(cell,menu) ,] 0]
    set cc [lindex [split $var(cell,menu) ,] 1]
    switch -- $which {
	value {TBLClipboard $varname [$var(tbl) get $rr,$cc]}
	row {TBLCopyRow $varname $rr}
	col {
	    set ro [$var(tbl) cget -roworigin]
	    TBLClipboard $varname [$var(tbl) get $ro,$cc]
	}
    }
}

proc TBLCopyCell {varname} {
    upvar #0 $varname var
    global $varname

    if {![info exists ${varname}(cell)] || $var(cell) == {}} {
	return
    }
    TBLClipboard $varname [$var(tbl) get $var(cell)]
}

# data columns only, tab separated
proc TBLCopyRow {varname rr} {
    upvar #0 $varname var
    global $varname

    set c0 [expr [$var(tbl) cget -colorigin]+[$var(tbl) cget -titlecols]]
    set db [$var(tbl) cget -variable]
    global $db
    if {[TBLValidDB $db]} {
	set c1 [expr $c0+[starbase_ncols $db]-1]
    } else {
	set c1 [expr [$var(tbl) cget -colorigin]+[$var(tbl) cget -cols]-1]
    }
    TBLClipboard $varname "[join [$var(tbl) get $rr,$c0 $rr,$c1] \t]\n"
}

proc TBLClipboard {varname data} {
    upvar #0 $varname var
    global $varname

    clipboard clear -displayof $var(tbl)
    clipboard append -displayof $var(tbl) $data
}

# Copy Cell, for a ttk::treeview of rows (no tree column)
#   as TBLCellInit: a click marks its cell within the selected row,
#   Shift-Ctrl-C copies it, and right-click opens Copy Value/Row/Column
#   Name. Inside a selected row the theme's selection colours win over
#   a cell tag's, so the mark is a bold underlined font.
#
#   TVCellInit varname tree

proc TVCellInit {varname tree} {
    upvar #0 $varname var
    global $varname
    global ds9

    set var(tvcell,tree) $tree
    set var(tvcell) {}
    set var(tvcell,menu) {}

    set font [ttk::style lookup Treeview -font]
    if {$font == {}} {
	set font TkDefaultFont
    }
    $tree tag configure tvcell \
	-font [concat [font actual $font] -weight bold -underline 1]

    set m $tree.menu
    ThemeMenu $m
    $m configure -tearoff 0
    $m add command -label [msgcat::mc {Copy Value}] \
	-command [list TVCellMenuCopy $varname value]
    $m add command -label [msgcat::mc {Copy Row}] \
	-command [list TVCellMenuCopy $varname row]
    $m add command -label [msgcat::mc {Copy Column Name}] \
	-command [list TVCellMenuCopy $varname col]

    switch $ds9(wm) {
	x11 -
	win32 {
	    bind $tree <Button-3> [list TVCellMenu $varname %x %y %X %Y]
	}
	aqua {
	    if {[package vcompare [package provide Tk] 9.0] >= 0} {
		bind $tree <Button-3> [list TVCellMenu $varname %x %y %X %Y]
	    } else {
		bind $tree <Button-2> [list TVCellMenu $varname %x %y %X %Y]
	    }
	}
    }

    bind $tree <${ds9(shiftctrl)}C> [list TVCopyCell $varname]
    bind $tree <<TreeviewSelect>> +[list TVCellSync $varname]

    # after the Treeview class bindings, so the selection is done
    set bt TVCell$varname
    bind $bt <ButtonRelease-1> [list TVCellRelease $varname %x %y]
    set tags [bindtags $tree]
    set ii [lsearch $tags Treeview]
    bindtags $tree [linsert $tags [expr $ii+1] $bt]
}

# the {item column} of the data cell at x,y, or {}
proc TVCellAt {varname x y} {
    upvar #0 $varname var
    global $varname

    set tree $var(tvcell,tree)
    if {[$tree identify region $x $y] != {cell}} {
	return {}
    }
    set item [$tree identify item $x $y]
    set col [$tree identify column $x $y]
    if {$item == {} || $col == {}} {
	return {}
    }
    return [list $item [$tree column $col -id]]
}

proc TVCellSet {varname cell} {
    upvar #0 $varname var
    global $varname

    TVCellClear $varname
    set tree $var(tvcell,tree)
    if {$cell == {} || ![$tree exists [lindex $cell 0]]} {
	return
    }
    # control-click can unselect it
    if {[lsearch [$tree selection] [lindex $cell 0]] == -1} {
	return
    }
    set var(tvcell) $cell
    $tree tag cell add tvcell [list $cell]
}

proc TVCellClear {varname} {
    upvar #0 $varname var
    global $varname

    if {![info exists ${varname}(tvcell)]} {
	return
    }
    set tree $var(tvcell,tree)
    if {$var(tvcell) != {} && [winfo exists $tree] && \
	    [$tree exists [lindex $var(tvcell) 0]]} {
	$tree tag cell remove tvcell [list $var(tvcell)]
    }
    set var(tvcell) {}
}

proc TVCellRelease {varname x y} {
    TVCellSet $varname [TVCellAt $varname $x $y]
}

# drop the mark when its row leaves the selection, or is gone
proc TVCellSync {varname} {
    upvar #0 $varname var
    global $varname

    if {![info exists ${varname}(tvcell)] || $var(tvcell) == {}} {
	return
    }
    set tree $var(tvcell,tree)
    set item [lindex $var(tvcell) 0]
    if {![$tree exists $item] || [lsearch [$tree selection] $item] == -1} {
	TVCellClear $varname
    }
}

proc TVCellMenu {varname x y X Y} {
    upvar #0 $varname var
    global $varname

    set tree $var(tvcell,tree)
    switch [$tree identify region $x $y] {
	cell {
	    set cell [TVCellAt $varname $x $y]
	    if {$cell == {}} {
		return
	    }
	    # act like a left click, so the selection and the mark agree
	    set item [lindex $cell 0]
	    if {[lsearch [$tree selection] $item] == -1} {
		$tree selection set [list $item]
	    }
	    $tree focus $item
	    TVCellSet $varname $cell
	    set state normal
	}
	heading {
	    set cell [list {} [$tree column [$tree identify column $x $y] -id]]
	    set state disabled
	}
	default {
	    return
	}
    }
    set var(tvcell,menu) $cell

    set m $tree.menu
    $m entryconfigure [msgcat::mc {Copy Value}] -state $state
    $m entryconfigure [msgcat::mc {Copy Row}] -state $state

    focus $tree
    tk_popup $m $X $Y
}

proc TVCellMenuCopy {varname which} {
    upvar #0 $varname var
    global $varname

    set tree $var(tvcell,tree)
    lassign $var(tvcell,menu) item col
    switch -- $which {
	value {
	    if {[$tree exists $item]} {
		TVClipboard $tree [$tree set $item $col]
	    }
	}
	row {
	    if {[$tree exists $item]} {
		TVClipboard $tree "[join [$tree item $item -values] \t]\n"
	    }
	}
	col {TVClipboard $tree [$tree heading $col -text]}
    }
}

proc TVCopyCell {varname} {
    upvar #0 $varname var
    global $varname

    if {![info exists ${varname}(tvcell)] || $var(tvcell) == {}} {
	return
    }
    set tree $var(tvcell,tree)
    lassign $var(tvcell) item col
    if {[$tree exists $item]} {
	TVClipboard $tree [$tree set $item $col]
    }
}

proc TVClipboard {w data} {
    clipboard clear -displayof $w
    clipboard append -displayof $w $data
}

# Save via File

proc TBLSaveVOTFile {varname} {
    upvar #0 $varname var
    global $varname

    set fn [SaveFileDialog votfbox $var(top)]
    TBLSaveFn $varname $fn VOTWrite
}

proc TBLSaveRDBFile {varname} {
    upvar #0 $varname var
    global $varname

    set fn [SaveFileDialog rdbfbox $var(top)]
    TBLSaveFn $varname $fn starbase_write
}

proc TBLSaveTSVFile {varname} {
    upvar #0 $varname var
    global $varname

    set fn [SaveFileDialog tsvfbox $var(top)]
    TBLSaveFn $varname $fn TSVWrite
}

proc TBLSaveFn {varname fn writer} {
    upvar #0 $varname var
    global $varname
    global $var(tbldb)

    if {$fn == {}} {
	return
    }

    # do we have a db?
    if {![TBLValidDB $var(tbldb)]} {
	return
    }

    if {[info exists var(offset)]} {
	$writer $var(tbldb) $fn $var(offset)
    } else {
	$writer $var(tbldb) $fn
    }
}

# Sort

proc TBLSortMenu {varname} {
    upvar #0 $varname var
    global $varname
    global $var(catdb)

    global ds9

    set m $var(sortmenu).menu
    catch {destroy $m}

    ThemeMenu $m
    $m configure -tearoff 0
    $m add command -label {} -command "TBLSortCmd $varname {}"
    if {[TBLValidDB $var(catdb)]} {
	set cnt -1
	foreach col [starbase_columns $var(catdb)] {
	    $m add command -label $col -command "TBLSortCmd $varname \{$col\}"

	    # wrap if needed
	    incr cnt
	    if {$cnt>=$ds9(menu,size,wrap)} {
		set cnt 0
		$m entryconfig $col -columnbreak 1
	    }
	}
    }
}

proc TBLSortCmd {varname val} {
    upvar #0 $varname var
    global $varname

    set ${varname}(sort) $val
    $var(proc,table) $varname
}

proc TBLTable {varname} {
    upvar #0 $varname var
    global $varname

    eval [list $var(proc,table) $varname]
}

# Edit Dialog

proc TBLEditDialog {varname which db} {
    upvar #0 $varname var
    global $varname
    global ds9
    global ed

    set w ".${varname}edit"
    set mb ".${varname}editmb"

    set ed(ok) 0
    set ed(text) $w.param.txt

    DialogCreate $w [msgcat::mc {Edit}] ed(ok)

    $w configure -menu $mb
    ThemeMenu $mb

    # file
    $mb add cascade -label [msgcat::mc {File}] -menu $mb.file
    ThemeMenu $mb.file
    $mb.file add command -label [msgcat::mc {Open}] \
	-command [list TBLEditDialogLoad $w]
    $mb.file add command -label [msgcat::mc {Save}] \
	-command [list TBLEditDialogSave $w]
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Apply}] \
	-command {set ed(ok) 1}
    $mb.file add command -label [msgcat::mc {Clear}] \
	-command TBLEditDialogClear
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Cancel}] \
	-command {set ed(ok) 0}

    # edit
    $mb add cascade -label [msgcat::mc {Edit}] -menu $mb.edit
    ThemeMenu $mb.edit
    $mb.edit add command -label [msgcat::mc {Undo}] \
	-command "$ed(text) edit undo"
    $mb.edit add command -label [msgcat::mc {Redo}] \
	-command "$ed(text) edit redo"
    $mb.edit add separator
    $mb.edit add command -label [msgcat::mc {Cut}] \
	-command "tk_textCut $ed(text)" -accelerator "${ds9(ctrl)}X"
    $mb.edit add command -label [msgcat::mc {Copy}] \
	-command "tk_textCopy $ed(text)" -accelerator "${ds9(ctrl)}C"
    $mb.edit add command -label [msgcat::mc {Paste}] \
	-command "tk_textPaste $ed(text)" -accelerator "${ds9(ctrl)}V"

    global $db
    # column
    $mb add cascade -label [msgcat::mc {Column}] -menu $mb.col
    if {[info exists $mb.col]} {
	destroy $mb.col
    }
    ThemeMenu $mb.col
    if {[TBLValidDB $db]} {
	set cnt -1
	foreach col [starbase_columns $db] {
	    $mb.col add command -label "$col" \
		-command "$ed(text) insert insert \{\$$col\}"

	    # wrap if needed
	    incr cnt
	    if {$cnt>=$ds9(menu,size,wrap)} {
		set cnt 0
		$mb.col entryconfig $col -columnbreak 1
	    }
	}
    }

    # operator
    $mb add cascade -label [msgcat::mc {Operator}] -menu $mb.op
    ThemeMenu $mb.op
    $mb.op add command -label {-} \
	-command "$ed(text) insert insert {-}"
    $mb.op add command -label {!} \
	-command "$ed(text) insert insert {!}"
    $mb.op add command -label {(} \
				   -command "$ed(text) insert insert {(}"
	$mb.op add command -label {)} \
	-command "$ed(text) insert insert {)}"
    $mb.op add separator
    $mb.op add command -label {*} \
	-command "$ed(text) insert insert {*}"
    $mb.op add command -label {/} \
	-command "$ed(text) insert insert {/}"
    $mb.op add command -label {%} \
	-command "$ed(text) insert insert {%}"
    $mb.op add command -label {+} \
	-command "$ed(text) insert insert {+}"
    $mb.op add command -label {-} \
	-command "$ed(text) insert insert {-}"
    $mb.op add separator
    $mb.op add command -label {<} \
	-command "$ed(text) insert insert {<}"
    $mb.op add command -label {>} \
	-command "$ed(text) insert insert {>}"
    $mb.op add command -label {<=} \
	-command "$ed(text) insert insert {<=}"
    $mb.op add command -label {>=} \
	-command "$ed(text) insert insert {>=}"
    $mb.op add command -label {==} \
	-command "$ed(text) insert insert {==}"
    $mb.op add command -label {!=} \
	-command "$ed(text) insert insert {!=}"
    $mb.op add separator
    $mb.op add command -label {&&} \
	-command "$ed(text) insert insert {&&}"
    $mb.op add command -label {||} \
	-command "$ed(text) insert insert {||}"

    # operator
    $mb add cascade -label [msgcat::mc {Math Function}] -menu $mb.math
    ThemeMenu $mb.math
    $mb.math add command -label {acos} \
	-command "$ed(text) insert insert {acos()}"
    $mb.math add command -label {asin} \
	-command "$ed(text) insert insert {asin()}"
    $mb.math add command -label {atan} \
	-command "$ed(text) insert insert {atan()}"
    $mb.math add command -label {atan2} \
	-command "$ed(text) insert insert {atan2(,)}"
    $mb.math add command -label {ceil} \
	-command "$ed(text) insert insert {ceil()}"
    $mb.math add command -label {cos} \
	-command "$ed(text) insert insert {cos()}"
    $mb.math add command -label {cosh} \
	-command "$ed(text) insert insert {cosh()}"
    $mb.math add command -label {exp} \
	-command "$ed(text) insert insert {exp()}"
    $mb.math add command -label {floor} \
	-command "$ed(text) insert insert {floor()}"
    $mb.math add command -label {fmod} \
	-command "$ed(text) insert insert {fmod(,)}"
    $mb.math add command -label {hypot} \
	-command "$ed(text) insert insert {hypot(,)}"
    $mb.math add command -label {log} \
	-command "$ed(text) insert insert {log()}"
    $mb.math add command -label {log10} \
	-command "$ed(text) insert insert {log10()}"
    $mb.math add command -label {pow} \
        -command "$ed(text) insert insert {pow(,)}"
    $mb.math add command -label {sin} \
	-command "$ed(text) insert insert {sin()}"
    $mb.math add command -label {sinh} \
	-command "$ed(text) insert insert {sinh()}"
    $mb.math add command -label {sqrt} \
	-command "$ed(text) insert insert {sqrt()}"
    $mb.math add command -label {tan} \
	-command "$ed(text) insert insert {tan()}"
    $mb.math add command -label {tanh} \
	-command "$ed(text) insert insert {tanh()}"
    $mb.math add command -label {abs} \
	-command "$ed(text) insert insert {abs()}"
    $mb.math add command -label {double} \
	-command "$ed(text) insert insert {double()}"
    $mb.math add command -label {int} \
	-command "$ed(text) insert insert {int()}"
    $mb.math add command -label {round} \
	-command "$ed(text) insert insert {round()}"

    # Text
    set f [ttk::frame $w.param]

    text $f.txt \
	-height 10 \
	-width 60 \
	-yscrollcommand "$f.yscroll set" \
	-xscrollcommand "$f.xscroll set" \
	-undo true \
	-wrap none
    ttk::scrollbar $f.yscroll -command [list $ed(text) yview] \
	-orient vertical
    ttk::scrollbar $f.xscroll -command [list $ed(text) xview] \
	-orient horizontal

    grid $ed(text) $f.yscroll -sticky news
    grid $f.xscroll -stick news
    grid rowconfigure $f 0 -weight 1
    grid columnconfigure $f 0 -weight 1

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed(ok) 1} \
        -default active
    ttk::button $f.clear -text [msgcat::mc {Clear}] -command TBLEditDialogClear
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] -command {set ed(ok) 0}
    pack $f.ok $f.clear $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> {set ed(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.param -side top -fill both -expand true
    pack $w.buttons $w.sep -side bottom -fill x

    $ed(text) insert end $var($which)
    $ed(text) see end

    DialogWait $w ed(ok) $w.buttons.ok

    if {$ed(ok)} {
	set flt [$ed(text) get 1.0 end]
	catch {regsub {\n} $flt " " flt}
	set var($which) [string trim $flt]
    }

    # must wait until now
    destroy $w
    destroy $mb
    set rr $ed(ok)
    unset ed
    return $rr
}

proc TBLEditDialogClear {} {
    global ed

    $ed(text) delete 1.0 end
}

proc TBLEditDialogSave {parent} {
    global ed

    set fn [SaveFileDialog catfltfbox $parent]
    if {$fn != {}} {
	if {[catch {open $fn w} fp]} {
	    Error "[msgcat::mc {Unable to open file}] $fn: $fp"
	    return
	}
	set flt [$ed(text) get 1.0 end]
	catch {regsub {\n} $flt " " flt}
	puts $fp [string trim $flt]
	close $fp
    }
}

proc TBLEditDialogLoad {parent} {
    global ed

    set fn [OpenFileDialog catfltfbox $parent]
    if {$fn != {}} {
	if {[catch {open $fn r} fp]} {
	    Error "[msgcat::mc {Unable to open file}] $fn: $fp"
	    return
	}
	$ed(text) delete 1.0 end
	$ed(text) insert end [read -nonewline $fp]
	$ed(text) see end
	close $fp
    }
}

proc TBLGetHeader {varname} {
    upvar #0 $varname var
    global $varname
    global $var(tbldb)

    set t $var(tbldb)
    upvar #0 $t T

    if {![TBLValidDB $var(tbldb)]} {
	return {}
    }

    # last 2 lines are cols and dashes, ignore
    set hdr {}
    set nl [expr $T(HLines)-2]
    for {set ll 1} {$ll <= $nl} {incr ll} {
	append hdr "$T(H_$ll)\n"
    }
    return $hdr
}

# Cmd

proc TBLCmdSave {fn writer} {
    global cvarname
    if {$cvarname == {}} {
	return
    }

    if {$fn != {}} {
	TBLSaveFn $cvarname $fn $writer
	FileLast votbox $fn
    }
}

proc TBLCmdCoord {xx yy sky} {
    global cvarname
    if {$cvarname == {}} {
	return
    }
    upvar #0 $cvarname cvar

    set cvar(x) $xx
    set cvar(y) $yy
    set cvar(sky) $sky
}

proc TBLCmdSize {radius rformat} {
    global cvarname
    if {$cvarname == {}} {
	return
    }
    upvar #0 $cvarname cvar

    set cvar(radius) $radius
    set cvar(rformat) $rformat
    set cvar(rformat,msg) $rformat
}

proc TBLCmdSkyframe {skyframe} {
    global cvarname
    if {$cvarname == {}} {
	return
    }
    upvar #0 $cvarname cvar

    set cvar(sky) $skyframe
    CoordMenuButtonCmd $cvarname system sky [list TBLWCSMenuUpdate $cvarname]
}

proc TBLCmdSystem {sys} {
    global cvarname
    if {$cvarname == {}} {
	return
    }
    upvar #0 $cvarname cvar

    set cvar(system) $sys
    CoordMenuButtonCmd $cvarname system sky [list TBLWCSMenuUpdate $cvarname]
}

proc TBLCmdFilterLoad {fn} {
    global cvarname
    if {$cvarname == {}} {
	return
    }
    upvar #0 $cvarname cvar

    if {$fn != {}} {
	if {[catch {open $fn r} fp]} {
	    Error "[msgcat::mc {Unable to open file}] $fn: $fp"
	    yyerror
	}
	set flt [read -nonewline $fp]
	catch {regsub {\n} $flt " " $flt}
	set cvar(filter) [string trim $flt]
	close $fp
    }
}

# print

proc TBLPrint {varname} {
    upvar #0 $varname var
    global $varname

    if {[PRPrintDialog]} {
	if {[catch {TBLPostScript $varname} printError]} {
	    Error "[msgcat::mc {An error has occurred while printing}] $printError"
	}
    }
}

proc TBLPostScript {varname} {
    upvar #0 $varname var
    global $varname
    global $var(tbldb)

    global ps

    if {$ps(dest) == "file"} {
	if {[catch {set ch [open "$ps(filename,txt)" w]}]} {
	    Error [msgcat::mc {An error has occurred while saving}]
	    return
	}
    } else {
	if {[catch {set ch [open "| $ps(cmd)" w]}]} {
	    Error [msgcat::mc {An error has occurred while saving}]
	    return
	}
    }
    starbase_writefp $var(tbldb) $ch
    close $ch
}

proc TBLCmdPrint {varname} {
    upvar #0 $varname var
    global $varname
    global $var(tbldb)

    global ps

    set ch [open "| $ps(cmd)" w]
    starbase_writefp $var(tbldb) $ch
    close $ch
}

