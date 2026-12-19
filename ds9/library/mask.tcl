#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc ColorBlendModes {} {
    return {
	source multiply screen overlay darken lighten color-dodge color-burn
	hard-light soft-light difference exclusion hue saturation color
	luminosity
    }
}

proc MaskDef {} {
    global mask
    global imask
    global pmask

    set imask(top) .msk
    set imask(mb) .mskmb
    set imask(rowcount) 0
    set imask(updating) 0

    set mask(transparency) 0
    set mask(system) physical

    set mask(color) red
    set mask(mark) nonzero
    set mask(low) 0
    set mask(high) 0
    set mask(bits) 1
    set mask(blend) screen

    array set pmask [array get mask]
}

proc MaskMark {} {
    global mask
    global current

    if {$current(frame) != {}} {
	$current(frame) mask mark {*}[MaskMarkArgs $mask(mark) $mask(bits)]
	# for backward compatibility
	set mask(mark) [lindex [$current(frame) get mask mark] 0]
    }
}

# logicaland carries its bit pattern: the mark is "logicaland <bits>"
proc MaskMarkArgs {mark bits} {
    if {$mark == {logicaland}} {
	return [list $mark $bits]
    }
    return [list $mark]
}

# a bit pattern as an integer, decimal or 0x hex; {} if not one
proc MaskBitsValue {bits} {
    set bits [string trim $bits]
    if {![string is entier -strict $bits]} {
	return {}
    }
    return [expr {$bits + 0}]
}

# mask mark <mark> | mask mark logicaland [<bits>]
proc MaskSetMark {value} {
    global mask

    if {[llength $value] > 1} {
	set bits [MaskBitsValue [lindex $value 1]]
	if {$bits == {}} {
	    Error "[msgcat::mc {Invalid bit pattern}]: [lindex $value 1]"
	    return
	}
	set mask(bits) $bits
    }
    set mask(mark) [lindex $value 0]
    MaskMark
}

proc ProcessSendMaskMark {} {
    global mask
    global parse

    $parse(proc) $parse(id) "[MaskMarkArgs $mask(mark) $mask(bits)]\n"
}

proc MaskBlend {} {
    global mask
    global current

    if {$current(frame) != {}} {
	$current(frame) mask blend $mask(blend)
    }
}

proc MaskRange {} {
    global mask
    global current

    if {$current(frame) != {}} {
	$current(frame) mask range $mask(low) $mask(high)
    }
}

proc MaskColor {} {
    global mask
    global current

    if {$current(frame) != {}} {
	$current(frame) mask color $mask(color)
    }
}

proc MaskTransparency {} {
    global mask
    global current

    if {$current(frame) != {}} {
	$current(frame) mask transparency $mask(transparency)
    }
}

proc MaskSystem {} {
    global mask
    global current

    if {$current(frame) != {}} {
	$current(frame) mask system $mask(system)
    }
}

proc MaskClear {} {
    global current

    if {$current(frame) != {}} {
	$current(frame) mask clear
	MaskRecordsClear $current(frame)
    }
    UpdateMaskDialog
}

# Each mask's loadParam record is the global array ${frame}.m<n>
# (ProcessLoadSaveParams), which backup walks 1..count. Keep the records
# numbered like the masks when masks are cleared, deleted or moved.

proc MaskRecordsClear {which} {
    foreach vv [info globals "$which.m\[0-9\]*"] {
	global $vv
	unset $vv
    }
}

# copy record $from to $to; a missing $from leaves no $to
proc MaskRecordCopy {which from to} {
    upvar #0 $which.m$from src
    upvar #0 $which.m$to dst

    if {[info exists dst]} {
	unset dst
    }
    if {[info exists src]} {
	array set dst [array get src]
    }
}

proc MaskRecordsDelete {which nn cnt} {
    for {set ii $nn} {$ii < $cnt} {incr ii} {
	MaskRecordCopy $which [expr {$ii+1}] $ii
    }
    upvar #0 $which.m$cnt last
    if {[info exists last]} {
	unset last
    }
}

proc MaskRecordsSwap {which aa bb} {
    upvar #0 $which.m$aa ra
    set tmp {}
    set had [info exists ra]
    if {$had} {
	set tmp [array get ra]
    }
    MaskRecordCopy $which $bb $aa
    upvar #0 $which.m$bb rb
    if {[info exists rb]} {
	unset rb
    }
    if {$had} {
	array set rb $tmp
    }
}

# Per-mask properties. Masks are numbered 1..count in load order, which
# is also blend order. The unindexed mask color/mark/range set the
# defaults for the next mask loaded; these change one already loaded.

proc MaskCurrentFrame {} {
    global current

    if {$current(frame) == {}} {
	return {}
    }
    if {[$current(frame) get type] != {base}} {
	return {}
    }
    return $current(frame)
}

proc MaskCheckIndex {which nn} {
    if {$which == {}} {
	Error [msgcat::mc {Current frame has no masks}]
	return 0
    }
    set cnt [$which get mask count]
    if {![string is integer -strict $nn] || $nn < 1 || $nn > $cnt} {
	Error "[msgcat::mc {No such mask}]: $nn ($cnt [msgcat::mc {loaded}])"
	return 0
    }
    return 1
}

# command line, XPA and SAMP: mask <n> color|mark|range|view ...,
# mask <n> delete|up|down
proc MaskIndexedCmd {nn key value} {
    set which [MaskCurrentFrame]
    if {![MaskCheckIndex $which $nn]} {
	return
    }

    set cnt [$which get mask count]
    switch -- $key {
	range {$which mask $nn range [lindex $value 0] [lindex $value 1]}
	mark {
	    if {[llength $value] > 1} {
		set bits [MaskBitsValue [lindex $value 1]]
		if {$bits == {}} {
		    Error "[msgcat::mc {Invalid bit pattern}]: [lindex $value 1]"
		    return
		}
		$which mask $nn mark [lindex $value 0] $bits
	    } else {
		$which mask $nn mark $value
	    }
	}
	view {$which mask $nn view [expr {$value ? {yes} : {no}}]}
	delete {
	    $which mask $nn delete
	    MaskRecordsDelete $which $nn $cnt
	}
	up {
	    if {$nn > 1} {
		$which mask $nn up
		MaskRecordsSwap $which $nn [expr {$nn-1}]
	    }
	}
	down {
	    if {$nn < $cnt} {
		$which mask $nn down
		MaskRecordsSwap $which $nn [expr {$nn+1}]
	    }
	}
	default {$which mask $nn $key $value}
    }
    UpdateMaskDialog
}

# xpaget/SAMP get: mask count, mask color|mark|range|view|file <n>
proc ProcessSendMaskIndexed {key nn} {
    global parse

    set which [MaskCurrentFrame]
    if {$key == {count}} {
	if {$which == {}} {
	    $parse(proc) $parse(id) "0\n"
	} else {
	    $parse(proc) $parse(id) "[$which get mask count]\n"
	}
	return
    }

    if {![MaskCheckIndex $which $nn]} {
	return
    }

    switch -- $key {
	view {$parse(proc) $parse(id) [ToYesNo [$which get mask view $nn]]}
	file {
	    $parse(proc) $parse(id) "[$which get mask file name full $nn]\n"
	}
	default {$parse(proc) $parse(id) "[$which get mask $key $nn]\n"}
    }
}

# used in Backup
proc MaskDialog {} {
    global mask
    global imask
    global current
    global ds9

    # see if we already have a ctr window visible
    if {[winfo exists $imask(top)]} {
	raise $imask(top)
	return
    }

    # create the mask window
    set w $imask(top)
    set mb $imask(mb)

    Toplevel $w $mb 6 [msgcat::mc {Mask Parameters}] MaskDestroyDialog

    $mb add cascade -label [msgcat::mc {File}] -menu $mb.file
    $mb add cascade -label [msgcat::mc {Edit}] -menu $mb.edit
    $mb add cascade -label [msgcat::mc {Align}] -menu $mb.align
    $mb add cascade -label [msgcat::mc {Blend}] -menu $mb.blend

    ThemeMenu $mb.file
    $mb.file add command -label [msgcat::mc {Open}] \
	-command [list OpenDialog fits mask] -accelerator "${ds9(ctrl)}O"
    $mb.file add cascade -label [msgcat::mc {Open as}] \
	-menu $mb.file.open
    $mb.file add separator
    $mb.file add cascade -label [msgcat::mc {Import}] \
	-menu $mb.file.import
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Apply}] -command MaskApplyDialog
    $mb.file add command -label [msgcat::mc {Clear}] -command MaskClear
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Close}] \
	-command MaskDestroyDialog -accelerator "${ds9(ctrl)}W"

    ThemeMenu $mb.file.open
    $mb.file.open add command -label [msgcat::mc {ASDF}] \
	-command [list OpenDialog asdf mask]
    $mb.file.open add command -label [msgcat::mc {XISF}] \
	-command [list OpenDialog xisf mask]
    $mb.file.open add separator
    $mb.file.open add command -label [msgcat::mc {Mosaic WCS}] \
	-command [list OpenDialog mosaicimagewcs mask]
    $mb.file.open add command -label [msgcat::mc {Mosaic WCS Segment}] \
	-command [list OpenDialog mosaicwcs mask]
    $mb.file.open add command -label [msgcat::mc {Mosaic IRAF}] \
	-command [list OpenDialog mosaicimageiraf mask]
    $mb.file.open add command -label [msgcat::mc {Mosaic IRAF Segment}] \
	-command [list OpenDialog mosaiciraf mask]
    $mb.file.open add command -label [msgcat::mc {Mosaic WFPC2}] \
	-command [list OpenDialog mosaicimagewfpc2 mask]

    ThemeMenu $mb.file.import
    $mb.file.import add command -label [msgcat::mc {Array}] \
	-command [list ImportDialog array mask]
    $mb.file.import add command -label {NRRD} \
	-command [list ImportDialog nrrd mask]

    EditMenu $mb imask

    CoordMenu $mb.align mask system 1 {} {} MaskSystem

    ThemeMenu $mb.blend
    foreach mode [ColorBlendModes] {
	set label [string totitle [string map {- { }} $mode]]
	$mb.blend add radiobutton -label [msgcat::mc $label] \
	    -variable mask(blend) -value $mode -command MaskBlend
    }

    # Param
    set f [ttk::frame $w.param]

    slider $f.slider 0 100 [msgcat::mc {Transparency}] \
	mask(transparency) [list MaskTransparency]

    grid $f.slider -padx 2 -pady 2 -sticky ew
    grid columnconfigure $f 0 -weight 1

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.apply -text [msgcat::mc {Apply}] -command MaskApplyDialog
    ttk::button $f.clear -text [msgcat::mc {Clear}] -command MaskClear
    ttk::button $f.close -text [msgcat::mc {Close}] -command MaskDestroyDialog
    pack $f.apply $f.clear $f.close -side left -expand true -padx 2 -pady 4

    # Masks: one row per loaded mask, see MaskMakeRow
    set f [ttk::labelframe $w.masks -text [msgcat::mc {Masks}]]

    ttk::label $f.tnum -text {#}
    ttk::label $f.tfile -text [msgcat::mc {File}]
    ttk::label $f.tview -text [msgcat::mc {View}]
    ttk::label $f.tcolor -text [msgcat::mc {Color}]
    ttk::label $f.tmark -text [msgcat::mc {Block Pixel}]
    ttk::label $f.tlow -text [msgcat::mc {Low}]
    ttk::label $f.thigh -text [msgcat::mc {High}]
    ttk::label $f.tbits -text [msgcat::mc {Bits}]
    ttk::label $f.tmove -text [msgcat::mc {Move}]
    ttk::label $f.tdelete -text [msgcat::mc {Delete}]
    ttk::label $f.none -text [msgcat::mc {No masks loaded}]

    grid $f.tnum $f.tfile $f.tview $f.tcolor $f.tmark $f.tlow $f.thigh \
	$f.tbits $f.tmove $f.tdelete -padx 2 -pady 2 -sticky w
    grid $f.none -columnspan 10 -padx 2 -pady 2 -sticky w
    grid columnconfigure $f 1 -weight 1

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param -side top -fill x
    pack $w.masks -side top -fill both -expand true -padx 2 -pady 2

    bind $w <<Open>> [list OpenDialog fits mask]
    bind $w <<Close>> MaskDestroyDialog

    UpdateMaskDialog
}

proc MaskMakeRow {f nn} {
    global maskrow

    ttk::label $f.num$nn -text $nn
    ttk::label $f.file$nn -textvariable maskrow(file,$nn)

    ttk::checkbutton $f.view$nn -variable maskrow(view,$nn) \
	-command [list MaskRowView $nn]

    ColorMenuButton $f.color$nn maskrow color,$nn [list MaskRowColor $nn]

    ttk::combobox $f.mark$nn -textvariable maskrow(mark,$nn) \
	-values {zero nonzero nan nonnan range logicaland} -state readonly \
	-width 10
    bind $f.mark$nn <<ComboboxSelected>> [list MaskRowMark $nn]

    ttk::entry $f.low$nn -textvariable maskrow(low,$nn) -width 10
    ttk::entry $f.high$nn -textvariable maskrow(high,$nn) -width 10
    foreach ww [list $f.low$nn $f.high$nn] {
	bind $ww <Return> [list MaskRowRange $nn]
	bind $ww <FocusOut> [list MaskRowRange $nn]
    }
    ttk::entry $f.bits$nn -textvariable maskrow(bits,$nn) -width 10
    bind $f.bits$nn <Return> [list MaskRowBits $nn]
    bind $f.bits$nn <FocusOut> [list MaskRowBits $nn]

    # as the multicolor layer rows: < toward mask 1, > away from it
    ttk::frame $f.move$nn
    ttk::button $f.move$nn.up -text {<} -width 2 \
	-command [list MaskIndexedCmd $nn up {}]
    ttk::button $f.move$nn.down -text {>} -width 2 \
	-command [list MaskIndexedCmd $nn down {}]
    pack $f.move$nn.up $f.move$nn.down -side left

    ttk::button $f.delete$nn -text {-} -width 2 \
	-command [list MaskIndexedCmd $nn delete {}]

    grid $f.num$nn $f.file$nn $f.view$nn $f.color$nn $f.mark$nn \
	$f.low$nn $f.high$nn $f.bits$nn $f.move$nn $f.delete$nn \
	-padx 2 -pady 2 -sticky w
}

proc MaskClearRows {f} {
    foreach child [winfo children $f] {
	if {[regexp {^(num|file|view|color|mark|low|high|bits|move|delete)[0-9]+$} \
		 [winfo name $child]]} {
	    destroy $child
	}
    }
}

proc MaskRowRangeState {nn} {
    global imask
    global maskrow

    set f $imask(top).masks
    if {![winfo exists $f.low$nn]} {
	return
    }
    if {$maskrow(mark,$nn) == {range}} {
	set state normal
    } else {
	set state disabled
    }
    $f.low$nn configure -state $state
    $f.high$nn configure -state $state
    if {$maskrow(mark,$nn) == {logicaland}} {
	$f.bits$nn configure -state normal
    } else {
	$f.bits$nn configure -state disabled
    }
}

proc MaskRowView {nn} {
    global imask
    global maskrow

    if {$imask(updating)} {
	return
    }
    set which [MaskCurrentFrame]
    if {$which == {}} {
	return
    }
    $which mask $nn view [expr {$maskrow(view,$nn) ? {yes} : {no}}]
}

proc MaskRowColor {nn} {
    global imask
    global maskrow

    if {$imask(updating)} {
	return
    }
    set which [MaskCurrentFrame]
    if {$which == {}} {
	return
    }
    set color [string tolower $maskrow(color,$nn)]
    if {[catch {$which mask $nn color $color}]} {
	Error "[msgcat::mc {Invalid color}]: $color"
	set maskrow(color,$nn) [$which get mask color $nn]
    }
}

proc MaskRowMark {nn} {
    global imask
    global maskrow

    if {$imask(updating)} {
	return
    }
    set which [MaskCurrentFrame]
    if {$which == {}} {
	return
    }
    if {$maskrow(mark,$nn) == {logicaland}} {
	set bits [MaskBitsValue $maskrow(bits,$nn)]
	if {$bits == {}} {
	    set bits 1
	}
	set maskrow(bits,$nn) $bits
	$which mask $nn mark logicaland $bits
    } else {
	$which mask $nn mark $maskrow(mark,$nn)
    }
    MaskRowRangeState $nn
}

proc MaskRowBits {nn} {
    global imask
    global maskrow

    if {$imask(updating)} {
	return
    }
    set which [MaskCurrentFrame]
    if {$which == {}} {
	return
    }
    # nothing to do if the row went away with its mask (FocusOut)
    if {$nn > [$which get mask count] || ![info exists maskrow(bits,$nn)]} {
	return
    }
    set cur [$which get mask mark $nn]
    if {[lindex $cur 0] != {logicaland}} {
	return
    }
    set bits [MaskBitsValue $maskrow(bits,$nn)]
    if {$bits == {}} {
	set maskrow(bits,$nn) [lindex $cur 1]
	return
    }
    set maskrow(bits,$nn) $bits
    if {$bits == [lindex $cur 1]} {
	return
    }
    $which mask $nn mark logicaland $bits
}

proc MaskRowRange {nn} {
    global imask
    global maskrow

    if {$imask(updating)} {
	return
    }
    set which [MaskCurrentFrame]
    if {$which == {}} {
	return
    }
    # nothing to do if the row went away with its mask (FocusOut)
    if {$nn > [$which get mask count] || ![info exists maskrow(low,$nn)]} {
	return
    }

    set cur [$which get mask range $nn]
    if {![string is double -strict $maskrow(low,$nn)] ||
	![string is double -strict $maskrow(high,$nn)]} {
	set maskrow(low,$nn) [lindex $cur 0]
	set maskrow(high,$nn) [lindex $cur 1]
	return
    }
    if {$maskrow(low,$nn) == [lindex $cur 0] &&
	$maskrow(high,$nn) == [lindex $cur 1]} {
	return
    }
    $which mask $nn range $maskrow(low,$nn) $maskrow(high,$nn)
}

proc UpdateMaskDialog {} {
    global imask
    global maskrow

    if {![winfo exists $imask(top)]} {
	return
    }

    set f $imask(top).masks
    set which [MaskCurrentFrame]
    if {$which == {}} {
	set count 0
    } else {
	set count [$which get mask count]
    }

    if {$imask(rowcount) != $count} {
	MaskClearRows $f
	array unset maskrow
	for {set ii 1} {$ii <= $count} {incr ii} {
	    MaskMakeRow $f $ii
	}
	set imask(rowcount) $count
    }

    if {$count == 0} {
	grid $f.none
    } else {
	grid remove $f.none
    }

    set imask(updating) 1
    for {set ii 1} {$ii <= $count} {incr ii} {
	set maskrow(file,$ii) [$which get mask file name $ii]
	set maskrow(view,$ii) [$which get mask view $ii]
	set maskrow(color,$ii) [$which get mask color $ii]
	set mark [$which get mask mark $ii]
	set maskrow(mark,$ii) [lindex $mark 0]
	if {[llength $mark] > 1} {
	    set maskrow(bits,$ii) [lindex $mark 1]
	} elseif {![info exists maskrow(bits,$ii)]} {
	    set maskrow(bits,$ii) {}
	}
	set range [$which get mask range $ii]
	set maskrow(low,$ii) [lindex $range 0]
	set maskrow(high,$ii) [lindex $range 1]
	MaskRowRangeState $ii
    }
    set imask(updating) 0
}

proc MaskApplyDialog {} {
    global mask

    MaskTransparency
}

proc MaskDestroyDialog {} {
    global imask

    if {[winfo exists $imask(top)]} {
	destroy $imask(top)
	destroy $imask(mb)
    }
    set imask(rowcount) 0
}

proc UpdateMaskMenu {} {
    global mask
    global current
    global ds9

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateMaskMenu"
    }

    if {$current(frame) == {}} {
	return
    }

    set mask(transparency) [$current(frame) get mask transparency]
    set mask(system) [$current(frame) get mask system]

    set mask(color) [$current(frame) get mask color]
    set mark [$current(frame) get mask mark]
    set mask(mark) [lindex $mark 0]
    if {[llength $mark] > 1} {
	set mask(bits) [lindex $mark 1]
    }
    set mask(blend) [$current(frame) get mask blend]
    set range [$current(frame) get mask range]
    set mask(low) [lindex $range 0]
    set mask(high) [lindex $range 1]

    switch -- [$current(frame) get type] {
	base {
	    $ds9(mb).analysis entryconfig \
		[msgcat::mc {Mask Parameters}] -state normal
	}
	3d -
	rgb {
	    $ds9(mb).analysis entryconfig \
		[msgcat::mc {Mask Parameters}] -state disabled
	}
    }
}

proc MaskLoad {} {
    global current
    global mask

    set rr [MaskParamsDialog]
    if {$current(frame) != {}} {
	if {$rr} {
	    $current(frame) mask color $mask(color)
	    $current(frame) mask mark \
		{*}[MaskMarkArgs $mask(mark) $mask(bits)]
	    $current(frame) mask range $mask(low) $mask(high)
	}
    }
    return $rr
}

proc MaskParamsDialog {} {
    global mask
    global ed2

    set w {.mskd}

    set ed2(ok) 0
    set ed2(color) $mask(color)
    set ed2(mark) $mask(mark)
    set ed2(low) $mask(low)
    set ed2(high) $mask(high)
    set ed2(bits) $mask(bits)

    DialogCreate $w [msgcat::mc {Mask Parameters}] ed2(ok)

    # Param
    set f [ttk::frame $w.param]

    ttk::label $f.colortitle -text [msgcat::mc {Color}]
    ColorMenuButton $f.colorbutton ed2 color {}

    ttk::label $f.marktitle -text [msgcat::mc {Block Pixel}]
    set mb $f.markbutton.menu
    ttk::menubutton $f.markbutton -textvariable ed2(mark) -menu $mb
    ThemeMenu $mb
    $mb add radiobutton -label [msgcat::mc {Zero}] \
	-variable ed2(mark) -value zero
    $mb add radiobutton -label [msgcat::mc {Non-Zero}] \
	-variable ed2(mark) -value nonzero
    $mb add radiobutton -label [msgcat::mc {NAN}] \
	-variable ed2(mark) -value nan
    $mb add radiobutton -label [msgcat::mc {Non-NAN}] \
	-variable ed2(mark) -value nonnan
    $mb add radiobutton -label [msgcat::mc {Range}] \
	-variable ed2(mark) -value range
    $mb add radiobutton -label [msgcat::mc {Logical AND}] \
	-variable ed2(mark) -value logicaland

    ttk::label $f.rangetitle -text [msgcat::mc {Range}]
    ttk::entry $f.low -textvariable ed2(low) -width 13
    ttk::entry $f.high -textvariable ed2(high) -width 13

    grid $f.colortitle $f.colorbutton -padx 2 -pady 2 -sticky w
    grid $f.marktitle $f.markbutton -padx 2 -pady 2 -sticky w
    ttk::label $f.bitstitle -text [msgcat::mc {Bits}]
    ttk::entry $f.bits -textvariable ed2(bits) -width 13

    grid $f.rangetitle $f.low $f.high -padx 2 -pady 2 -sticky w
    grid $f.bitstitle $f.bits -padx 2 -pady 2 -sticky w

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed2(ok) 1} \
	-default active 
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] -command {set ed2(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> {set ed2(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param -side top -fill both -expand true

    DialogWait $w ed2(ok)
    destroy $w

    if {$ed2(ok)} {
	set mask(color) [string tolower $ed2(color)]
	set mask(mark) $ed2(mark)
	set mask(low) $ed2(low)
	set mask(high) $ed2(high)
	set bits [MaskBitsValue $ed2(bits)]
	if {$bits != {}} {
	    set mask(bits) $bits
	}
    }

    set rr $ed2(ok)
    unset ed2
    return $rr
}

proc MaskBackup {ch which} {
    puts $ch "$which mask transparency [$which get mask transparency]"
    puts $ch "$which mask system [$which get mask system]"

    puts $ch "$which mask color [$which get mask color]"
    puts $ch "$which mask mark [$which get mask mark]"
    puts $ch "$which mask range [$which get mask range]"
}

proc ProcessMaskCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    global mask
    global parse
    set parse(result) {}

    MaskDialog

    mask::YY_FLUSH_BUFFER
    mask::yy_scan_string [lrange $var $i end]
    mask::yyparse
    incr i [expr $mask::yycnt-1]

    return $parse(result)
}

proc ProcessSendMaskCmd {proc id param {sock {}} {fn {}}} {
    global parse
    set parse(proc) $proc
    set parse(id) $id

    masksend::YY_FLUSH_BUFFER
    masksend::yy_scan_string $param
    masksend::yyparse
}
