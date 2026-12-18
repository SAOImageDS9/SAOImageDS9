#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc DisplayHeaderMenu {} {
    global current

    # An ASDF tile has no FITS header worth showing: FitsAsdf
    # (fitsy/asdf.C) builds it, so it carries only the dimensions, BITPIX
    # and BLANK the array itself implied. The file's real metadata is its
    # YAML tree, cached per tile by ds9/library/asdf.tcl; DisplayHeaderTile
    # shows that instead. A WCS mosaic can mix ASDF, XISF, photo and FITS
    # tiles, so the choice is made per tile.

    # possible cases
    #  image primary
    #  image xtension
    #  compressed primary
    #  compressed xtension
    #  bin table xtension
    #  hpx xtension
    #  cube primary
    #  cube xtension
    #  multiple xtension cube
    #  multiple file cube
    #  mosaic extension
    #  mosaic image xtension
    #  mosaic cube xtension
    #  mosaic image cube xtension

    set cnt [$current(frame) get fits count]
    set ll {}

    if {$cnt > 0} {
	# check for primary
	set fn [$current(frame) get fits file name 1]
	set xten [string trim [$current(frame) get fits header 1 keyword {XTENSION}]]
	if {$xten != {}} {
	    set bb [string first {[} $fn]
	    if {$bb>0} {
		set pn [string range $fn 0 [expr $bb-1]]
	    } else {
		set pn "primary"
	    }
	    lappend ll [list -1 $pn]
	}

	set last {}
	for {set ii 1} {$ii <= $cnt} {incr ii} {
	    set fn [$current(frame) get fits file name $ii]
	    set bb [string first {[} $fn]
	    if {$bb<0} {
		set nn [$current(frame) get fits ext $ii]
		if {$nn > 0} {
		  set fn "$fn\[\]"
		}
	    }
	    
	    if {$fn != $last} {
		lappend ll [list $ii $fn]
		set last $fn
	    }
	}

	if {[llength $ll] <= 1} {
	    DisplayHeaderTile 1 $fn
	} else {
	    set rr [DisplayHeaderListDialog $ll {Select Header} 40]
	    if {$rr != {}} {
		set ss [lindex $rr 0]
		DisplayHeaderTile [lindex $ss 0] [lindex $ss 1]
	    }
	}
    }
}

# One tile's header: its ASDF tree if it came from ASDF, else the FITS
# header (with an XISF file's XML and AVM tags appended by DisplayHeader).
proc DisplayHeaderTile {id title} {
    global current

    set tid [AsdfTreeIdFor $current(frame) $id]
    if {$tid ne {}} {
	DisplayAsdfHeader $current(frame) $tid
	return
    }
    DisplayHeader $id $title
}

# The tile whose ASDF tree answers a header request for tile `id': that
# tile, if it has a tree. A plain (non-mosaic) ASDF frame has one tree,
# and the `header' command's id - a FITS extension number - has no ASDF
# counterpart, so there any id means that tree, as it always has.
proc AsdfTreeIdFor {frame id} {
    if {$frame == {}} {
	return {}
    }
    if {$id ne {} && $id > 0 && [AsdfHasTree $frame $id]} {
	return $id
    }
    if {[AsdfHasTree $frame] && ![$frame has fits mosaic]} {
	return [lindex [AsdfTreeIds $frame] 0]
    }
    return {}
}

proc DisplayHeaderListDialog {ll title width} {
    global ed

    set w {.slb}

    set ed(ok) 0

    DialogCreate $w $title ed(ok)

    # Lists
    set f [ttk::frame $w.ed]

    ttk::scrollbar $f.scroll -command "$f.box yview"
    set ed(listbox) [ttk::treeview $f.box \
			 -yscroll "$f.scroll set" \
			 -selectmode browse \
			 -show tree \
			]

    foreach ii $ll {
	$ed(listbox) insert {} end -id $ii -text [lindex $ii 1]
    }
    $ed(listbox) selection set [list [lindex $ll 0]]

    grid $f.box $f.scroll -sticky news
    grid rowconfigure $f 0 -weight 1
    grid columnconfigure $f 0 -weight 1

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] \
	-command {set ed(ok) 1}
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] \
	-command {set ed(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.ed -side top -fill both -expand true

    bind $w <Double-1> {set ed(ok) 1}
    bind $w <Return> {set ed(ok) 1}

    DialogWait $w ed(ok) $w.buttons.ok

    set rr {}
    if {$ed(ok)} {
	set rr [$ed(listbox) selection]
    }

    # must wait until now
    destroy $w
    return $rr
}

proc DisplayHeader {id title} {
    global current
    global ds9

    set frame $current(frame)
    set varname "hd-$current(frame)-$id"
    global $varname

    set hh {}
    if {[$frame has fits]} {
	set hh [$frame get fits header $id]
    }

    # An XISF frame's FITS header is real - FitsXisf builds it from the
    # file's keywords, properties and WCS - so it is shown as for FITS,
    # and the file's own XML header follows it, since only part of it has
    # a FITS form. Only the FITS lines get keyword colouring.
    set fitslines [llength [split $hh \n]]
    set xml [XisfHeaderText $frame $id]
    if {$xml ne {}} {
	append hh "\n\nXISF header\n-----------\n" $xml
    }

    SimpleTextDialog $varname $title 80 40 insert top $hh

    # create a special text tag for keywords
    upvar #0 $varname var
    $var(text) tag configure keyword -foreground [ThemeBold]
    
    # color tag keywords
    set stop [$var(text) index end]
    if {$xml ne {}} {
	set stop [expr {min($stop, $fitslines + 1.0)}]
    }
    for {set ii 1.0} {$ii<$stop} {set ii [expr $ii+1]} {
	$var(text) tag add keyword $ii "$ii +8 chars"
    }

    AVMHeaderInsert $frame $id $var(text)
}

proc UpdateHeaderDialog {} {
    global current

    set frame $current(frame)
    set cnt 1
    if {[$frame has fits mosaic]} {
	set cnt [$frame get fits count]
    }

    for {set id 1} {$id <= $cnt} {incr id} {
	set varname "hd-$frame-$id"
	global $varname
	if {![info exists $varname]} {
	    continue
	}

	upvar #0 $varname var
	$var(text) delete 1.0 end
	$var(text) insert end [$frame get fits header $id]

	# color tag keywords
	set stop [$var(text) index end]
	for {set ii 1.0} {$ii<$stop} {set ii [expr $ii+1]} {
	    $var(text) tag add keyword $ii "$ii +8 chars"
	}    

	AVMHeaderInsert $frame $id $var(text)
    }
}

proc DestroyHeader {frame} {
    set cnt 1
    if {[$frame has fits mosaic]} {
	set cnt [$frame get fits count]
    }

    for {set id 1} {$id <= $cnt} {incr id} {
	DestroyHeaderOne $frame $id
    }
}

proc DestroyHeaderOne {frame id} {
    set varname "hd-$frame-$id"
    global $varname
    if {[info exists $varname]} {
	SimpleTextDestroy $varname
    }
}

proc ProcessHeaderCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    header::YY_FLUSH_BUFFER
    header::yy_scan_string [lrange $var $i end]
    header::yyparse
    incr i [expr $header::yycnt-1]
}

# The three below back the `header` XPA/SAMP command (see
# ds9/parsers/headerparser.tac). Each routes to the ASDF YAML tree when
# the frame holds one, for the same reason DisplayHeaderMenu does - there
# is no meaningful FITS header on an ASDF-loaded frame. The `id` argument
# is a FITS extension number and has no ASDF counterpart, so it is ignored
# on that path rather than given an invented meaning.

proc DisplayHeaderCmd {id} {
    global current

    set tid [AsdfTreeIdFor $current(frame) $id]
    if {$tid ne {}} {
	DisplayAsdfHeader $current(frame) $tid
	return
    }

    DisplayHeader $id [$current(frame) get fits file name $id]
}

proc CloseHeaderCmd {id} {
    global current

    set tid [AsdfTreeIdFor $current(frame) $id]
    if {$tid ne {}} {
	AsdfDestroyHeader $current(frame) $tid
	return
    }

    DestroyHeaderOne $current(frame) $id
}

proc SaveHeaderCmd {id fn} {
    global current

    if {$fn == {}} {
	return
    }

    set tid [AsdfTreeIdFor $current(frame) $id]
    if {$tid ne {}} {
	set hh [AsdfGetTree $current(frame) $tid]
    } else {
	set hh [$current(frame) get fits header $id]
    }

    if {[catch {set ch [open "$fn" w]}]} {
	Error [msgcat::mc {An error has occurred while saving}]
	return
    }
    puts -nonewline $ch $hh
    close $ch
}
