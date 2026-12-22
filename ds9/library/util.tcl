#  Copyright (C) 1999-2025
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc CurrentDef {} {
    global current
    global pcurrent
    global ds9

    set current(frame) {}
    set current(colorbar) {}
    set current(ext) {}
    set current(cursor) {}
    set current(rgb) red
    set current(hsv) hue
    set current(hls) hue

    set current(display) single
    set current(mode) none
    set current(mode,illustrate) 0
    set current(mode,layout) 0
    set current(zoom) {1 1}
    set current(rotate) 0
    set current(orient) none
    set current(align) 0

    set pcurrent(display) $current(display)
    set pcurrent(mode) $current(mode)
    set pcurrent(zoom) $current(zoom)
    set pcurrent(rotate) $current(rotate)
    set pcurrent(orient) $current(orient)
    set pcurrent(align) $current(align)
}

proc CursorDef {} {
    global icursor

    set icursor(save) {}
    set icursor(id) {}
    set icursor(timer) 0
    set icursor(timer,abort) 0
}

proc GetNumCores {} {
    global tcl_platform
    global env

    switch $tcl_platform(os) {
	Linux {
            if {![catch {open "/proc/cpuinfo"} f]} {
                set cores [regexp -all -line {^processor\s} [read $f]]
                close $f
                if {$cores > 0} {
                    return $cores
                }
            }
	}
	Darwin {
            if {![catch {exec sysctl -n "hw.ncpu"} cores]} {
                return $cores
            }
	}
	{Windows NT} {
	    return $env(NUMBER_OF_PROCESSORS)
	}
    }

    return 1
}

proc EvalLockCurrent {var cmd} {
    global current

    EvalLock $var $current(frame) $cmd
}

proc EvalLock {var which cmd} {
    global rgb
    global hsv
    global hls
    global multicolor

    switch [$which get type] {
	base -
	3d {eval $cmd}
	multicolor {
	    if {$multicolor($var)} {
		set layer [$which get layer layerno]
		set count [$which get layer count]
		for {set ii 1} {$ii <= $count} {incr ii} {
		    $which layer layerno $ii
		    eval $cmd
		}
		$which layer layerno $layer
	    } else {
		eval $cmd
	    }
	}
	rgb {
	    if {$rgb($var)} {
		set ch [$which get rgb channel]
		foreach cc {red green blue} {
		    $which rgb channel $cc
		    eval $cmd
		}
		$which rgb channel $ch
	    } else {
		eval $cmd
	    }
	}
	hsv {
	    if {$hsv($var)} {
		set ch [$which get hsv channel]
		foreach cc {hue saturation value} {
		    $which hsv channel $cc
		    eval $cmd
		}
		$which hsv channel $ch
	    } else {
		eval $cmd
	    }
	}
	hls {
	    if {$hls($var)} {
		set ch [$which get hls channel]
		foreach cc {hue lightness saturation} {
		    $which hls channel $cc
		    eval $cmd
		}
		$which hls channel $ch
	    } else {
		eval $cmd
	    }
	}
    }
}

proc EvalLockColorbarCurrent {cmd} {
    global current

    EvalLockColorbar $current(frame) $cmd
}

proc EvalLockColorbar {which cmd} {
    global rgb
    global hsv
    global hls
    global multicolor

    set cb ${which}cb
    switch [$which get type] {
	base -
	3d {eval $cmd}
	multicolor {
	    if {$multicolor(lock,colorbar)} {
		set layer [$which get layer layerno]
		set count [$which get layer count]
		for {set ii 1} {$ii <= $count} {incr ii} {
		    $which layer layerno $ii
		    eval $cmd
		}
		$which layer layerno $layer
	    } else {
		eval $cmd
	    }
	}
	rgb {
	    if {$rgb(lock,colorbar)} {
		set ch [$which get rgb channel]
		foreach cc {red green blue} {
		    $which rgb channel $cc
		    $cb rgb channel $cc
		    eval $cmd
		}
		$which rgb channel $ch
		$cb rgb channel $ch
	    } else {
		eval $cmd
	    }
	}
	hsv {
	    if {$hsv(lock,colorbar)} {
		set ch [$which get hsv channel]
		foreach cc {hue saturation value} {
		    $which hsv channel $cc
		    $cb hsv channel $cc
		    eval $cmd
		}
		$which hsv channel $ch
		$cb hsv channel $ch
	    } else {
		eval $cmd
	    }
	}
	hls {
	    if {$hls(lock,colorbar)} {
		set ch [$which get hls channel]
		foreach cc {hue lightness value} {
		    $which hls channel $cc
		    $cb hls channel $cc
		    eval $cmd
		}
		$which hls channel $ch
		$cb hls channel $ch
	    } else {
		eval $cmd
	    }
	}
    }
}

proc UpdateDS9 {} {
    global ds9
    global current

    # This routine is called when ever there is a state change within ds9
    # for example, a image is loaded, current(frame) is changed, etc

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateDS9 begin"
    }

    UpdateFileMenu
    UpdateEditMenu
    UpdateFrameMenu
    UpdateBinMenu
    UpdateZoomMenu
    UpdateScaleMenu
    UpdateColorMenu
    UpdateRegionMenu
    # wcs(system) set here
    UpdateWCSMenu
    UpdateIllustrateMenu
    UpdateAnalysisMenu
    UpdateAnalysisButtonbar

    UpdateMaskMenu
    UpdateContourMenu
    UpdateGridMenu
    UpdateBlockMenu
    UpdateSmoothMenu
    UpdateCubeMenu
    UpdateRGBMenu
    UpdateMultiColorMenu
    UpdatePanZoomMenu

    UpdateBinDialog
    UpdatePanZoomDialog
    UpdateCrosshairDialog
    UpdateCropDialog
    UpdateTileDialog
    TileCanvasUpdate
    UpdateScaleDialog
    UpdateColorDialog
    UpdateWCSDialog

    UpdateGroupDialog
    UpdateCATDialog
    UpdateCentroidDialog
    UpdateCubeDialog
    UpdateRGBDialog
    UpdateMultiColorDialog
    UpdateMaskDialog
    UpdateHSVDialog
    UpdateHLSDialog
    Update3DDialog
    UpdateContourDialog
    UpdateGridDialog

    RefreshInfoBox $current(frame)
    UpdateColormapLevel

    if {$debug(tcl,update)} {
	puts stderr "UpdateDS9 end\n"
    }
}

# changes to other dialogs can affect the infobox and pixeltable
proc UpdateMain {} {
    global current

    global debug
    if {$debug(tcl,update)} {
	puts stderr "UpdateMain"
    }

    RefreshInfoBox $current(frame)
    UpdateColormapLevel
    switch -- $current(mode) {
	crosshair {
	    if {$current(frame) != {}} {
		set coord [$current(frame) get crosshair canvas]
		set x [lindex $coord 0]
		set y [lindex $coord 1]

		# just in case we have a mosaic
		UpdateColormapLevelMosaic $current(frame) $x $y canvas
		UpdatePixelTableDialog $current(frame) $x $y canvas
		UpdateGraphsData $current(frame) $x $y canvas
	    }
	}
	none -
	pointer -
	region -
	catalog -
	footprint -
	colorbar -
	pan -
	zoom -
	rotate -
	crop -
	examine -
	iexam -
	3d -
	illustrate {}
    }
}

# Color validation
# A color is valid if Tk can resolve it: a named color or #rgb/#rrggbb/...
# errorInfo/errorCode are restored: XPA and SAMP treat a non-empty
# errorInfo as a failed command
proc ValidColor {color} {
    global errorInfo
    global errorCode

    if {$color == {}} {
	return 0
    }

    set info [expr {[info exists errorInfo] ? $errorInfo : {}}]
    set code [expr {[info exists errorCode] ? $errorCode : {}}]
    set rr [catch {winfo rgb . $color}]
    set errorInfo $info
    set errorCode $code

    return [expr {!$rr}]
}

# Report an invalid color the same way as other bad input.
# Returns 1 if valid, 0 (after reporting) if not.
proc CheckColor {color} {
    if {[ValidColor $color]} {
	return 1
    }
    Error "[msgcat::mc {Invalid color}]: $color"
    return 0
}

# As ProcessCmdSet, but rejects an invalid color, keeping the old value
proc ProcessCmdSetColor {varname key value {cmd {}}} {
    if {[CheckColor $value]} {
	ProcessCmdSet $varname $key $value $cmd
    }
}

proc ProcessCmdSet {varname key value {cmd {}}} {
    global $varname

    set ${varname}($key) $value
    if {$cmd != {}} {
	eval $cmd
    }
}

proc ProcessCmdSet2 {varname key value key2 value2 {cmd {}}} {
    global $varname

    set ${varname}($key) $value
    set ${varname}($key2) $value2
    if {$cmd != {}} {
	eval $cmd
    }
}

proc ProcessCmdSet3 {varname key value key2 value2 key3 value3 {cmd {}}} {
    global $varname

    set ${varname}($key) $value
    set ${varname}($key2) $value2
    set ${varname}($key3) $value3
    if {$cmd != {}} {
	eval $cmd
    }
}

proc ProcessCmdSet4 {varname key value key2 value2 key3 value3 key4 value4 {cmd {}}} {
    global $varname

    set ${varname}($key) $value
    set ${varname}($key2) $value2
    set ${varname}($key3) $value3
    set ${varname}($key4) $value4
    if {$cmd != {}} {
	eval $cmd
    }
}

proc ProcessCmdAppend {varname key value {cmd {}}} {
    global $varname

    append ${varname}($key) $value
    if {$cmd != {}} {
	eval $cmd
    }
}

proc ProcessCmdCurrent {key cmd} {
    global current

    if {$current($key) != {}} {
	$current($key) $cmd
    }
}

proc ProcessCmdFontStyle {varname key value {cmd {}}} {
    global $varname

    switch $value {
	normal {
	    set ${varname}($key,weight) normal
	    set ${varname}($key,slant) roman
	}
	bold {
	    set ${varname}($key,weight) bold
	    set ${varname}($key,slant) roman
	}
	italic {
	    set ${varname}($key,weight) normal
	    set ${varname}($key,slant) italic
	}
    }

    if {$cmd != {}} {
	eval $cmd
    }
}

proc ProcessCmdCVAR0 {cmd} {
    global cvarname

    if {$cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAR {key value {cmd {}}} {
    global cvarname
    upvar #0 $cvarname cvar

    set cvar($key) $value
    if {$cmd != {} && $cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAR2 {key value key2 value2 {cmd {}}} {
    global cvarname
    upvar #0 $cvarname cvar

    set cvar($key) $value
    set cvar($key2) $value2
    if {$cmd != {} && $cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAR3 {key value key2 value2 key3 value3 {cmd {}}} {
    global cvarname
    upvar #0 $cvarname cvar

    set cvar($key) $value
    set cvar($key2) $value2
    set cvar($key3) $value3
    if {$cmd != {} && $cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAR4 {key value key2 value2 key3 value3 key4 value4 {cmd {}}} {
    global cvarname
    upvar #0 $cvarname cvar

    set cvar($key) $value
    set cvar($key2) $value2
    set cvar($key3) $value3
    set cvar($key4) $value4
    if {$cmd != {} && $cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAR5 {key value key2 value2 key3 value3
		      key4 value4 key5 value5 {cmd {}}} {
    global cvarname
    upvar #0 $cvarname cvar

    set cvar($key) $value
    set cvar($key2) $value2
    set cvar($key3) $value3
    set cvar($key4) $value4
    set cvar($key5) $value5
    if {$cmd != {} && $cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAR6 {key value key2 value2 key3 value3
		      key4 value4 key5 value5 key6 value6 {cmd {}}} {
    global cvarname
    upvar #0 $cvarname cvar

    set cvar($key) $value
    set cvar($key2) $value2
    set cvar($key3) $value3
    set cvar($key4) $value4
    set cvar($key5) $value5
    set cvar($key6) $value6
    if {$cmd != {} && $cvarname != {}} {
	eval $cmd $cvarname
    }
}

proc ProcessCmdCVAROpt {cmd opt} {
    global cvarname

    if {$cvarname != {}} {
	eval $cmd $cvarname {$opt}
    }
}

proc ProcessSendCmd {cmd} {
    global parse
    $parse(proc) $parse(id) "[$cmd]"
}

proc ProcessSendCmdYesNo {varname key} {
    upvar #0 $varname var
    global $varname

    global parse
    $parse(proc) $parse(id) "[ToYesNo $var($key)]"
}

proc ProcessSendCmdCVAR {cmd} {
    global cvarname
    upvar #0 $cvarname cvar

    global parse
    if {$cmd != {} && $cvarname != {}} {
	$parse(proc) $parse(id) "[$cmd $cvarname]"
    }
}

proc ProcessSendCmdCVARGet {key} {
    global cvarname
    upvar #0 $cvarname cvar

    global parse
    $parse(proc) $parse(id) "$cvar($key)\n"
}

proc ProcessSendCmdCVARGetYesNo {key} {
    global cvarname
    upvar #0 $cvarname cvar

    global parse
    $parse(proc) $parse(id) [ToYesNo $cvar($key)]
}

proc ProcessSendCmdGet {varname key} {
    upvar #0 $varname var
    global $varname

    global parse
    $parse(proc) $parse(id) "$var($key)\n"
}

proc ProcessSendCmdGet2 {varname key key2} {
    upvar #0 $varname var
    global $varname

    global parse
    $parse(proc) $parse(id) "$var($key) $var($key2)\n"
}

proc ProcessSendCmdGet3 {varname key key2 key3} {
    upvar #0 $varname var
    global $varname

    global parse
    $parse(proc) $parse(id) "$var($key) $var($key2) $var($key3)\n"
}

proc ProcessSendCmdGet9 {varname key key2 key3 key4 key5 key6 key7 key8 key9} {
    upvar #0 $varname var
    global $varname

    global parse
    $parse(proc) $parse(id) "$var($key) $var($key2) $var($key3) $var($key4) $var($key5) $var($key6) $var($key7) $var($key8) $var($key9)\n"
}

proc ProcessSendCmdCurrent {cmd} {
    global parse
    global current

    if {$current(frame) != {}} {
	$parse(proc) $parse(id) "[$current(frame) $cmd]\n"
    }
}

proc ProcessSendCmdCurrentYesNo {cmd} {
    global parse
    global current

    if {$current(frame) != {}} {
	$parse(proc) $parse(id) "[ToYesNo [$current(frame) $cmd]]"
    }
}

proc ProcessSendCmdTxt {rr} {
    global parse
    $parse(proc) $parse(id) "$rr\n"
}

proc ProcessSendCmdSend {ext cmd} {
    global parse
    global current

    if {$current(frame) != {}} {
	ProcessSend $parse(proc) $parse(id) $parse(sock) $parse(fn) \
	    $ext [$current(frame) $cmd]
    }
}

proc ProcessSendNullCmd {proc id cmd} {
    Error "[msgcat::mc {Unknown command}]: $cmd"
    $proc $id {}
}

proc ProcessSend {proc id sock fn ext rr} {
    if {$fn != {}} {
	append fn $ext
	set ch [open $fn w]
	puts $ch $rr
	close $ch
	$proc $id {} $fn
    } else {
	$proc $id $rr
    }
}

proc SourceInitFileDir {ext} {
    global ds9

    foreach pp {{.} {}} {
	set fn $pp$ds9(app)$ext
	set ff [file join [GetEnvHome] $fn]
	switch [SourceInitFile $ff] {
	    1 {return 1}
	    default {return 0}
	}
    }
    return 0
}

proc SourceInitFile {fn} {
    global tcl_platform

    # do this cause old scripts may assume access during source command
    global ds9

    if {[file exist $fn] && [file isfile $fn]} {
	# check permissions
	switch $tcl_platform(platform) {
	    unix {
		set pp [split [file attributes $fn -perm] {}]
		if {![ValidReadOnly [lindex $pp 3]] ||
		    ![ValidReadOnly [lindex $pp 4]]} {
		    set msg "[msgcat::mc {Invalid file permissions detected}]: $fn [msgcat::mc {Please change the file's permission to disable other users write access. Use anyway?}]"

		    if {[tk_messageBox -type yesno -icon question -message $msg] != {yes}} {
			# failed to execute
			return 0
		    }
		}
	    }
	    windows {}
	}

	# can't make this a debug command line option
	# prefs set before options parsed
	if {[catch {source $fn}]} {
	    Error "[msgcat::mc {An error has occurred while executing}] $fn. [msgcat::mc {DS9 will complete the initialization process}]"
	    # failed to execute
	    return 0
	}
	# success execute
	return 1
    }

    # not found
    return -1
}

proc ValidReadOnly {perm} {
    if {[string is integer $perm]} {
	switch $perm {
	    0 -
	    1 -
	    4 -
	    5 {return 1}
	    default {return 0}
	}
    }
    return 0;
}

proc LanguageToName {which} {
    switch $which {
	locale {return {Locale}}
	cs {return "\u010Cesky"}
	da {return {Dansk}}
	de {return {Deutsch}}
	en {return {English}}
	es {return {Español}}
	fr {return {Français}}
	it {return {Italiano}}
	ja {return [encoding convertfrom euc-jp "\xc6\xfc\xcb\xdc\xb8\xec"]}
	pt {return {Português}}
	zh {return [encoding convertfrom big5 "\xA4\xA4\xA4\xE5"]}
    }
}

proc SetLanguage {ll} {
    global ds9
    global pds9

    set pds9(language,name) [LanguageToName $ll]

    set x 0
    msgcat::mclocale $ll

    msgcat::mcload [file join $::tk_library msgs]

    # we need to find if we support this language
    if {[msgcat::mcload [file join $ds9(root) msgs]]} {
	incr x
    }
    if {$pds9(language,dir) != {}} {
	if {[msgcat::mcload $pds9(language,dir)]} {
	    incr x
	}
    }

    # if english, always return found
    if {[string equal [string range $ll 0 1] {en}]} {
	incr x
    }

    if {$x} {
	return 1
    } else {
	return 0
    }
}

proc InitTempDir {} {
    global ds9
    global env

    # check environment vars first
    #   windows is very picky as to file name format
    if {[info exists env(TEMP)]} {
	set ds9(tmpdir) [file normalize [file nativename $env(TEMP)]]
    } elseif {[info exists env(TMP)]} {
	set ds9(tmpdir) [file normalize [file nativename $env(TMP)]]
    }

    # nothing so far, go with defaults
    if {$ds9(tmpdir) == {}} {
	global tcl_platform
	switch $tcl_platform(platform) {
	    unix {set ds9(tmpdir) "/tmp"}
	    windows {set ds9(tmpdir) "C:/WINDOWS/Temp"}
	}
    }

    #   see if it is valid, else current directory
    if {![file isdirectory $ds9(tmpdir)]} {
	set ds9(tmpdir) {.}
    }
}

proc tmpnam {ext} {
    global ds9

    for {set ii 0} {$ii<10} {incr ii} {
	set fn "$ds9(tmpdir)/ds9[clock clicks]$ext"
	if {![file exists $fn]} {
	    return $fn
	}
    }

    # give up
    return "$ds9(tmpdir)/ds9$ext"
}

# which compiler do we use for filtering?
proc InitFilterCompiler {} {
    global ds9
    global env
    global argv0

    # if the user did not explicitly specify one
    if {![info exists env(FILTER_CC)]} {
	switch -- $ds9(wm) {
	    x11 -
	    aqua {}
	    win32 {
		set tcc [file join $ds9(root) tcc/tcc.exe]
 		if {[file exists $tcc]} {
		    set env(FILTER_CC) [file nativename [file attributes [file normalize $tcc] -shortname]]
		    set env(FILTER_TMPDIR) [file nativename [file attributes [file normalize $ds9(tmpdir)] -shortname]]
		}
	    }
	}
    }
}

proc ToYesNo {value} {
    if {$value == 1} {
	return "yes\n"
    } else {
	return "no\n"
    }
}

proc FromYesNo {value} {
    set v [string tolower $value]

    if {$v == "no" || $v == "false" || $v == "off" || $v == 0} {
	return 0
    } else {
	return 1
    }
}

proc ProcessRealizeDS9 {} {
    global ds9
    global current

    # this can really slow down scripts so use ds9(last)
    # to remember last update
    if {$ds9(last) != $current(frame)} {
	RealizeDS9
	set ds9(last) $current(frame)
    }
}

proc RealizeDS9 {} {
    # this has to come first, to realize the canvas
    global debug
    if {$debug(tcl,idletasks)} {
	puts stderr "RealizeDS9"
    }

    global ds9
    foreach ff $ds9(frames) {
	# get all frames ready
	$ff update
    }

    # now all update all at once
    update
}

proc Sex2H {str} {
    scan $str "%d:%d:%f" h m s
    return [expr $h+($m/60.)+($s/(60.*60.))]
}

proc Sex2Hs {str} {
    scan $str "%d %d %f" h m s
    return [expr $h+($m/60.)+($s/(60.*60.))]
}

proc Sex2D {str} {
    set sign 1
    set degree 0
    set min 0
    set sec 0
    scan $str "%d:%f:%f" degree min sec

    if {$degree != 0} {
	if {$degree < 0} {
	    set sign -1
	}
    } else {
	if {[string range $str 0 0] == {-}} {
	    set sign -1
	}
    }

    return [expr $sign * (abs($degree)+($min/60.)+($sec/(60.*60.)))]
}

proc WarpCursor {canvas which x y} {
    global ds9

    $which warp $x $y
    # major kludge: warp does not generate motion event
    switch $ds9(wm) {
	x11 {}
	aqua {
	    set foo [$which query cursor]
	    set xx [expr [lindex $foo 0]+$x]
	    set yy [expr [lindex $foo 1]+$y]
	    event generate $canvas <Motion> -x $xx -y $yy
	}
	win32 {}
    }
}

proc WarpToCursor {which x y} {
    global ds9

    $which warp to $x $y
    # major kludge: warp does not generate motion event
    switch $ds9(wm) {
	x11 {}
	aqua {
	    set foo [$which query cursor]
	    set xx [lindex $foo 0]
	    set yy [lindex $foo 1]
	    event generate $ds9(canvas) <Motion> -x $xx -y $yy
	}
	win32 {}
    }
}

proc SetCursor {cursor} {
    global ds9
    global iis
    global current

    # if init phase, don't change cursor
    if {$ds9(init)} {
	return
    }

    # if iis cursor mode, don't change cursor
    if {$iis(state)} {
	return
    }

    if {($current(cursor) != $cursor)} {
	set current(cursor) $cursor
	if {$cursor != {}} {
	    $ds9(canvas) configure -cursor $cursor
	} else {
	    $ds9(canvas) configure -cursor {}
	}
    }
}

proc CursorTimer {} {
    global ds9
    global icursor

    switch -- $icursor(timer) {
	0 {
	    set icursor(timer,abort) 0
	    set icursor(timer) 0
	    set icursor(id) {}
	    $ds9(canvas) configure -cursor {}
	}
	1 {
	    $ds9(canvas) configure -cursor circle
	    set icursor(timer) 2
	    set icursor(id) [after 1000 CursorTimer]
	}
	2 {
	    $ds9(canvas) configure -cursor dot
	    set icursor(timer) 1
	    set icursor(id) [after 1000 CursorTimer]
	}
    }
}

proc AboutBox {} {
    global ds9

    switch $ds9(wm) {
	x11 -
	win32 {AboutBoxDefault}
	aqua {
	    ::tk::mac::standardAboutPanel
	}
    }
}

proc AboutBoxDefault {} {
    global help
    global ds9
    global ed

    set w {.abt}

    set ed(ok) 0

    DialogCreate $w [msgcat::mc {About SAOImageDS9}] ed(ok)

    # Param
    set f [ttk::frame $w.param]
    canvas $f.c -background white -height 300 -width 550
    pack $f.c -fill both -expand true

    set ed(sun) [image create photo -file $ds9(root)/doc/sun.png]

    $f.c create image 0 0 -image $ed(sun) -anchor nw
    $f.c create text 120 12 -text $help(about) -anchor nw -width 450

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command {set ed(ok) 1} \
	-default active
    pack $f.ok -padx 2 -pady 2

    bind $w <Return> {set ed(ok) 1}

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.param -side top -fill both -expand true

    DialogWait $w ed(ok)
    destroy $w

    image delete $ed(sun)
    unset ed
}

proc QuitDS9 {} {
    global ds9

    # shutdown AutoSave
    global iautosave
    if {$iautosave(id)!={}} {
	catch [after cancel $iautosave(id)]
	set iautosave(id) {}
    }
    AutoSaveDelete

    # shutdown SAMP
    global samp
    if {[info exists samp]} {
	catch {SAMPDisconnect}
    }

    # shutdown SAMPHUB
    global samphub
    if {[info exists samphub]} {
	catch {SAMPHubStop}
    }

    # close IIS ports
    catch {IISClose}

    # stop the HiPS download threads (before tls's exit handler)
    HiPSWorkersStop

    # close out XPA
    global xpa
    if {[info exists xpa]} {
	catch {xpafree $xpa}
    }

    # close all HV windows, they may have tmp files
    global ihv
    foreach hh $ihv(windows) {
	if {[winfo exists $hh]} {
	    catch {HVDestroy $hh}
	}
    }

    # an open prism may hold a decompressed temp file
    DecompressCleanupAll

    # delete frames
    # may have regions with plot windows
    DeleteAllFrames

    # make sure everybody has had a chance to shut down properly
    update

    DeleteExtractedCACert

    # and we are done
    focus {}
    exit
}

proc OpenSource {} {
    set filename [OpenFileDialog tclfbox]
    if {$filename != {}} {
	uplevel #0 "source \{$filename\}"
    }
}

proc OpenConsole {} {
    global ds9

    if {[winfo exists ".tkcon"]} {
	tkcon show
    } else {
	set ::tkcon::OPT(exec) {}
	set ::tkcon::OPT(font) [font actual TkFixedFont]
	set ::tkcon::OPT(overrideexit) 0
	set ::tkcon::PRIV(protocol) {tkcon hide}

	# tkcon uses a fixed light-theme syntax palette.  On Aqua its text
	# widget otherwise inherits the dark system background while keeping
	# tkcon's black input foreground, making the console unreadable.
	if {$ds9(wm) eq {aqua}} {
	    tkcon::Init -color-bg white
	} else {
	    tkcon::Init
	}

	switch $ds9(wm) {
	    x11 -
	    win32 {bind $::tkcon::PRIV(curtab) <<ThemeChanged>> {break}}
	    aqua {}
	}
    }
}

proc ToggleFreeze {} {
    global ds9

    if {$ds9(freeze)} {
	set ds9(freeze) 0
	BindEventsCanvasItems
	BindEventsPanner
    } else {
	set ds9(freeze) 1
	UnBindEventsCanvasItems
	UnBindEventsPanner
    }
}

proc ChangeMode {} {
    global ds9
    global current

    foreach ff $ds9(frames) {
	$ff crosshair off
	$ff marker catalog unselect all
	$ff marker catalog unhighlite all
	$ff marker unselect all
	$ff marker unhighlite all

	HideGraphsData $ff
    }

    UpdateRegionMenu
    UpdateIllustrateMenu

    RefreshInfoBox $current(frame)
    PixelTableClearDialog

    # illustrate
    if {$current(mode,illustrate)} {
	set current(mode,illustrate) 0

	IllustrateModeEnd
	BindEventsCanvas
	BindEventsCanvasItems
    }

    # tile layout
    if {$current(mode,layout)} {
	set current(mode,layout) 0
	TileCanvasEnd
    }

    switch -- $current(mode) {
	illustrate {
	    set current(mode,illustrate) 1
	    UnBindEventsCanvas
	    UnBindEventsCanvasItems
	    IllustrateModeBegin
	}
	layout {
	    set current(mode,layout) 1
	    TileCanvasBegin
	}
	default {}
    }

    # cursor
    switch -- $current(mode) {
	none -
	pointer -
	region -
	catalog -
	footprint {SetCursor {}}
	crosshair {
	    foreach ff $ds9(frames) {
		$ff crosshair on
		ShowGraphsData $ff
	    }
	    SetCursor crosshair
	}
	colorbar {SetCursor center_ptr}
	zoom {SetCursor sizing}
	pan {SetCursor fleur}
	rotate {SetCursor exchange}
	crop {SetCursor {}}
	examine {SetCursor target}
	iexam {}
	3d -
	illustrate -
	layout {SetCursor {}}
    }
}

proc ChangeModeItem {which} {
    global current

    set current(mode) $which
    ChangeMode
}

# Font procs

proc InitDefaultFont {} {
    global ds9
    global pds9

    set pds9(font) helvetica
    set pds9(font,weight) normal
    set pds9(font,slant) roman

    switch $ds9(wm) {
	x11 {set pds9(font,size) 9}
	aqua {set pds9(font,size) 13}
	win32 {set pds9(font,size) 10}
    }
}

proc InitDefaultTextFont {} {
    global ds9
    global pds9

    set pds9(text,font) courier
    set pds9(text,font,weight) normal
    set pds9(text,font,slant) roman

    switch $ds9(wm) {
	x11 {set pds9(text,font,size) 9}
	aqua {set pds9(text,font,size) 12}
	win32 {set pds9(text,font,size) 10}
    }
}

proc ResetDefaultFont {} {
    InitDefaultFont
    SetDefaultFont true
}

proc ResetDefaultTextFont {} {
    InitDefaultTextFont
    SetDefaultTextFont true
}

proc SetDefaultFont {which} {
    global ds9
    global pds9

    font configure TkDefaultFont -family $ds9($pds9(font)) \
	-size $pds9(font,size) -weight $pds9(font,weight) \
	-slant $pds9(font,slant)

    font configure TkTextFont -family $ds9($pds9(font)) \
	-size $pds9(font,size) -weight $pds9(font,weight) \
	-slant $pds9(font,slant)

    switch $ds9(wm) {
	x11 {
	    font configure TkMenuFont -family $ds9($pds9(font)) \
		-size $pds9(font,size) -weight $pds9(font,weight) \
		-slant $pds9(font,slant)
	}
	aqua -
	win32 {
	    # can't change font defs, see font configure doc
	}
    }

    if {$which} {
	global icat
	global isia
	global ifp

	UpdateScaleDialogFont
	TBLUpdateFont $icat(cats)
	TBLUpdateFont $isia(sias)
	TBLUpdateFont $ifp(fps)
    }
}

proc SetDefaultTextFont {which} {
    global ds9
    global pds9

    font configure TkFixedFont -family $ds9($pds9(text,font)) \
	-size $pds9(text,font,size) -weight $pds9(text,font,weight) \
	-slant $pds9(text,font,slant)

    if {$which} {
	SimpleTextUpdateFont
	EditTextUpdateFont
    }
}

proc PrefsBgColor {} {
    global ds9
    global pds9

    foreach ff $ds9(frames) {
	$ff bg color $pds9(bg)
	$ff bg color $pds9(bg,use)
    }
}

proc PrefsBaseColor {} {
    global ds9

    $ds9(canvas) configure -bg [CanvasBackground]
    if {$ds9(canvas,bottom) != {}} {
	ttk::style configure Base.TFrame -background [CanvasBackground]
    }
}

proc PrefsNanColor {} {
    global ds9
    global pds9

    foreach ff $ds9(frames) {
	$ff nan color $pds9(nan)
    }
}

proc PrefsPrecision {} {
    global ds9
    global pds9

    foreach ff $ds9(frames) {
	$ff precision $pds9(prec,linear) $pds9(prec,deg) \
	    $pds9(prec,hms) $pds9(prec,dms) \
	    $pds9(prec,len,linear) $pds9(prec,len,deg) \
	    $pds9(prec,len,arcmin) $pds9(prec,len,arcsec) \
	    $pds9(prec,angle)
    }
    # prefs validation command
    return true
}

proc ChangeThreads {} {
    global ds9

    foreach ff $ds9(frames) {
	$ff threads $ds9(threads)
    }
    # prefs validation command
    return true
}

proc PrefsIRAFAlign {} {
    global ds9
    global pds9

    foreach ff $ds9(frames) {
	$ff iraf align $pds9(iraf)
    }
}

proc DisplayLog {item} {
    SimpleTextDialog ftptxt [msgcat::mc {Message Log}] 80 40 append bottom $item
}

proc BreakUp {str} {
    set r {}
    set l [string length $str]
    for {set i 0} {$i < $l} {incr i} {
	set c [string index $str $i]
	append r $c
	if {$c=="\}"} {
	    append r "\n"
	}
    }
    return $r
}

proc InPath {which} {
    global env
    global tcl_platform

    switch $tcl_platform(platform) {
	unix {
	    set target ${which}
	    set paths [split $env(PATH) :]
	}
	windows {
	    set target ${which}.exe
	    set paths [split $env(PATH) \;]
	}
    }

    foreach p $paths {
	if {[file executable [file join $p $target]]} {
	    return 1
	}
    }
    return 0
}

proc FTPLog {s msg state} {
    global debug

    if {$debug(tcl,ftp)} {
	DisplayLog "$s $msg $state\n"
    }
}

proc HTTPLog {token} {
    global debug

    if {$debug(tcl,http)} {
	upvar #0 $token t

	DisplayLog "url: $t(url)\n"
	if {[info exists t(-query)]} {
	    DisplayLog "query: $t(-query)\n"
	} elseif {[regexp {\?([^#]+)} $t(url) {} query]} {
	    DisplayLog "query: $query\n"
	}
	DisplayLog "http: $t(http)\n"
	DisplayLog "type: $t(type)\n"
	DisplayLog "binary: $t(binary)\n"
	DisplayLog "coding: $t(coding)\n"
	DisplayLog "currentsize: $t(currentsize)\n"
	DisplayLog "totalsize: $t(totalsize)\n"
	DisplayLog "status: $t(status)\n"
	if {[info exists t(error)]} {
	    DisplayLog "error: $t(error)\n"
	}
	if {[info exists t(posterror)]} {
	    DisplayLog "posterror: $t(posterror)\n"
	}
	DisplayLog "meta: [BreakUp $t(meta)]\n"
    }
}

proc DeleteExtractedCACert {} {
    global ds9

    # System and user-supplied certificate files are never recorded here.
    if {$ds9(cacert,temp) != {}} {
	catch {file delete -force $ds9(cacert,temp)}
	set ds9(cacert,temp) {}
    }
}

# write PEM certificates to a private temporary file, deleted at exit by
# DeleteExtractedCACert; returns its name
proc WriteTempCACert {pem} {
    global ds9
    global env

    set template {}
    if {[info exists env(XDG_RUNTIME_DIR)] &&
	[file isdirectory $env(XDG_RUNTIME_DIR)] &&
	[file writable $env(XDG_RUNTIME_DIR)]} {
	set template [file join $env(XDG_RUNTIME_DIR) ds9_cacert]
    } elseif {[file isdirectory $ds9(tmpdir)] &&
	[file writable $ds9(tmpdir)]} {
	set template [file join $ds9(tmpdir) ds9_cacert]
    }

    if {$template == {}} {
	set out [file tempfile certfile]
    } else {
	set out [file tempfile certfile $template]
    }

    try {
	fconfigure $out -translation binary
	puts -nonewline $out $pem
	close $out
	set out {}
	set ds9(cacert,temp) $certfile
    } finally {
	if {$out != {}} {
	    catch {close $out}
	    catch {file delete -force $certfile}
	}
    }

    return $ds9(cacert,temp)
}

proc ExtractBundledCACert {} {
    global ds9

    set in [open [file join $ds9(root) ssl cacert.pem] rb]
    try {
	set pem [read $in]
    } finally {
	close $in
    }
    return [WriteTempCACert $pem]
}

# macOS keeps its trusted roots in the system keychain, updated with the
# OS; /etc/ssl/cert.pem is not kept in step with it (on macOS 26 its
# newest root is from 2019, missing roots that sites now use). Export
# the keychain's roots; {} if that fails
proc ExtractKeychainCACert {} {
    set security /usr/bin/security
    set keychain /System/Library/Keychains/SystemRootCertificates.keychain
    if {![file executable $security] || ![file isfile $keychain]} {
	return {}
    }
    if {[catch {exec $security find-certificate -a -p $keychain} pem]} {
	return {}
    }
    if {[string first {-----BEGIN CERTIFICATE-----} $pem] < 0} {
	return {}
    }
    if {[catch {WriteTempCACert "$pem\n"} certfile]} {
	return {}
    }
    return $certfile
}

proc GetBestCAFile {} {
    global ds9
    global env
    global tcl_platform

    # Preserve an explicit, usable user override.
    if {[info exists env(SSL_CERT_FILE)] &&
	[file isfile $env(SSL_CERT_FILE)] &&
	[file readable $env(SSL_CERT_FILE)]} {
	return $env(SSL_CERT_FILE)
    }

    # Already extracted.
    if {$ds9(cacert,temp) != {} &&
	[file isfile $ds9(cacert,temp)] &&
	[file readable $ds9(cacert,temp)]} {
	return $ds9(cacert,temp)
    }

    # macOS: the system keychain's roots, else the bundled certifi.
    # Never /etc/ssl/cert.pem, which is out of date there.
    if {$tcl_platform(os) == {Darwin}} {
	set certfile [ExtractKeychainCACert]
	if {$certfile != {}} {
	    return $certfile
	}
	return [ExtractBundledCACert]
    }

    # Native trust bundles used by common Linux distributions and the BSDs.
    foreach path {
	/etc/ssl/certs/ca-certificates.crt
	/etc/pki/tls/certs/ca-bundle.crt
	/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem
	/etc/ssl/certs/ca-bundle.crt
	/etc/ssl/ca-bundle.pem
	/etc/pki/tls/cacert.pem
	/etc/ssl/cert.pem
    } {
	if {[file isfile $path] && [file readable $path]} {
	    return $path
	}
    }

    return [ExtractBundledCACert]
}

proc ConfigHTTP {} {
    global phttp
    global env

    # set the User-Agent
    http::config -useragent ds9

    set port 443
    set protocol "http/1.1"

    # OpenSSL cannot use its normal file API to read a bundle inside zipfs.
    # Prefer an up-to-date native trust store and extract the bundled certifi
    # bundle to a secure temporary file only when no native bundle is usable.
    set env(SSL_CERT_FILE) [GetBestCAFile]


    # Register https protocol handler with http package
    # set up tls
    http::register https $port [list ::tls::socket -autoservername 1 -require 1 -alpn [list [string tolower $protocol]]]

    # set the proxy if requested
    if {$phttp(proxy)} {
	http::config -proxyhost $phttp(proxy,host) -proxyport $phttp(proxy,port)
    }
}

proc ProxyHTTP {} {
    global phttp

    set auth {}
    if {$phttp(proxy) && $phttp(auth)} {
	set auth [list "Proxy-Authorization" [concat "Basic" [base64::encode $phttp(auth,user):$phttp(auth,passwd)]]]
    }

    return $auth
}

proc FixSpec {sysname skyname formatname defsys defsky defformat} {
    upvar $sysname sys
    upvar $skyname sky
    upvar $formatname format

    set rr 0

    switch -- $sys {
	image -
	physical -
	detector -
	amplifier -
	wcs -
	wcsa -
	wcsb -
	wcsc -
	wcsd -
	wcse -
	wcsf -
	wcsg -
	wcsh -
	wcsi -
	wcsj -
	wcsk -
	wcsl -
	wcsm -
	wcsn -
	wcso -
	wcsp -
	wcsq -
	wcsr -
	wcss -
	wcst -
	wcsu -
	wcsv -
	wcsw -
	wcsx -
	wcsy -
	wcsz {incr rr}

	fk4 -
	b1950 -
	fk5 -
	j2000 -
	icrs -
	galactic -
	ecliptic {
	    set format $sky
	    set sky $sys
	    set sys wcs
	}

	default {
	    set format $sky
	    set sky $sys
	    set sys $defsys
	}
    }

    switch -- $sky {
	fk4 -
	b1950 -
	fk5 -
	j2000 -
	icrs -
	galactic -
	ecliptic {incr rr}

	default {
	    set format $sky
	    set sky $defsky
	}
    }

    switch -- $format {
	degrees -
	arcmin -
	arcsec -
	sexagesimal {incr rr}

	default {
	    set format $defformat
	}
    }

    return $rr
}

proc MacOSPhotoFix {top xx yy} {
    global ds9
    global tcl_platform

    switch $ds9(wm) {
	x11 {
	    if {$tcl_platform(os) == {Darwin}} {
		set geom [wm geometry $top]
		set size [lindex [split $geom {+}] 0]
		# XQuartz: once a window has been raised, XGetImage fails
		# until it actually moves, and asking for the position it
		# already has is not a move. Step off the target first.
		wm geometry $top "$size+$xx+[expr {$yy+1}]"
		update
		wm geometry $top "$size+$xx+$yy"
		update
		return $geom
	    }
	}
	aqua {macos sc yes}
	win32 {}
    }

    return {}
}

proc MacOSPhotoRestore {top geom} {
    global ds9
    global tcl_platform

    switch $ds9(wm) {
	x11 {
	    if {$geom != {} &&
		$tcl_platform(os) == {Darwin}} {
		wm geometry $top $geom
	    }
	}
	aqua {macos sc no}
	win32 {}
    }
}

proc GIFWritePhoto {ph fn} {
    set qph [GIFQuantizePhoto $ph]
    try {
	set ch [file tempfile tmpfn \
		    [file join [file dirname $fn] \
			 ".[file tail $fn].XXXXXX"]]
	close $ch
	try {
	    if {$qph == {}} {
		$ph write $tmpfn -format gif
	    } else {
		$qph write $tmpfn -format gif
	    }
	    file rename -force $tmpfn $fn
	    set tmpfn {}
	} finally {
	    if {$tmpfn != {}} {
		file delete -force $tmpfn
	    }
	}
    } finally {
	if {$qph != {}} {
	    image delete $qph
	}
    }
}

proc GIFQuantizePhoto {ph} {
    # Tk reserves one GIF palette entry whenever a photo has an alpha
    # channel, even when every pixel is opaque.
    set maxcolors 255
    set data [$ph data -format {default -colorformat list}]
    set histogram {}

    foreach row $data {
	foreach pixel $row {
	    lassign $pixel red green blue alpha
	    set key [expr {($red << 16) | ($green << 8) | $blue}]
	    dict incr histogram $key
	}
    }

    if {[dict size $histogram] <= $maxcolors} {
	return {}
    }

    set colors {}
    dict for {key count} $histogram {
	lappend colors [list \
			    [expr {($key >> 16) & 0xff}] \
			    [expr {($key >> 8) & 0xff}] \
			    [expr {$key & 0xff}] \
			    $count $key]
    }

    set boxes [list [GIFColorBox $colors]]
    while {[llength $boxes] < $maxcolors} {
	set best -1
	set bestscore -1

	for {set ii 0} {$ii < [llength $boxes]} {incr ii} {
	    set box [lindex $boxes $ii]
	    set boxcolors [dict get $box colors]
	    if {[llength $boxcolors] < 2} {
		continue
	    }

	    set range [expr {max([dict get $box rmax]-
				    [dict get $box rmin],
				[dict get $box gmax]-
				    [dict get $box gmin],
				[dict get $box bmax]-
				    [dict get $box bmin])}]
	    set score [expr {$range * [dict get $box count]}]
	    if {$score > $bestscore} {
		set best $ii
		set bestscore $score
	    }
	}

	if {$best < 0} {
	    break
	}

	set box [lindex $boxes $best]
	set rrange [expr {[dict get $box rmax]-[dict get $box rmin]}]
	set grange [expr {[dict get $box gmax]-[dict get $box gmin]}]
	set brange [expr {[dict get $box bmax]-[dict get $box bmin]}]
	if {$rrange >= $grange && $rrange >= $brange} {
	    set channel 0
	} elseif {$grange >= $brange} {
	    set channel 1
	} else {
	    set channel 2
	}

	set boxcolors [lsort -integer -index $channel \
			   [dict get $box colors]]
	set target [expr {([dict get $box count]+1)/2}]
	set cumulative 0
	set split 0
	set last [expr {[llength $boxcolors]-1}]
	foreach color $boxcolors {
	    if {$split >= $last} {
		break
	    }
	    incr cumulative [lindex $color 3]
	    incr split
	    if {$cumulative >= $target} {
		break
	    }
	}

	set left [GIFColorBox [lrange $boxcolors 0 $split-1]]
	set right [GIFColorBox [lrange $boxcolors $split end]]
	set boxes [lreplace $boxes $best $best $left $right]
    }

    set colormap {}
    foreach box $boxes {
	set redsum 0
	set greensum 0
	set bluesum 0
	set count [dict get $box count]

	foreach color [dict get $box colors] {
	    set weight [lindex $color 3]
	    incr redsum [expr {[lindex $color 0] * $weight}]
	    incr greensum [expr {[lindex $color 1] * $weight}]
	    incr bluesum [expr {[lindex $color 2] * $weight}]
	}

	set color [format "#%02x%02x%02x" \
		       [expr {($redsum+$count/2)/$count}] \
		       [expr {($greensum+$count/2)/$count}] \
		       [expr {($bluesum+$count/2)/$count}]]
	foreach source [dict get $box colors] {
	    dict set colormap [lindex $source 4] $color
	}
    }

    set qph [image create photo \
		 -width [image width $ph] -height [image height $ph]]
    try {
	set yy 0
	foreach row $data {
	    set qrow {}
	    foreach pixel $row {
		lassign $pixel red green blue alpha
		set key [expr {($red << 16) | ($green << 8) | $blue}]
		lappend qrow [dict get $colormap $key]
	    }
	    $qph put [list $qrow] -to 0 $yy
	    incr yy
	}
    } on error {result options} {
	image delete $qph
	return -options $options $result
    }

    return $qph
}

proc GIFColorBox {colors} {
    lassign [lindex $colors 0] rmin gmin bmin
    set rmax $rmin
    set gmax $gmin
    set bmax $bmin
    set count 0

    foreach color $colors {
	lassign $color red green blue weight
	set rmin [expr {min($rmin,$red)}]
	set rmax [expr {max($rmax,$red)}]
	set gmin [expr {min($gmin,$green)}]
	set gmax [expr {max($gmax,$green)}]
	set bmin [expr {min($bmin,$blue)}]
	set bmax [expr {max($bmax,$blue)}]
	incr count $weight
    }

    return [dict create colors $colors count $count \
		rmin $rmin rmax $rmax \
		gmin $gmin gmax $gmax \
		bmin $bmin bmax $bmax]
}

proc DS9Backup {ch which} {
    global pds9

    puts $ch "$which precision $pds9(prec,linear) $pds9(prec,deg) $pds9(prec,hms) $pds9(prec,dms) $pds9(prec,len,linear) $pds9(prec,len,deg) $pds9(prec,len,arcmin) $pds9(prec,len,arcsec) $pds9(prec,angle)"

    puts $ch "$which bg color $pds9(bg)"
    puts $ch "$which bg color $pds9(bg,use)"
    puts $ch "$which nan color $pds9(nan)"
}

# Process Cmds

proc ProcessPrefsFirstCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    prefsfirst::YY_FLUSH_BUFFER
    prefsfirst::yy_scan_string [lrange $var $i end]
    prefsfirst::yyparse
    incr i [expr $prefsfirst::yycnt-1]
}

proc ProcessPrefsCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    prefs::YY_FLUSH_BUFFER
    prefs::yy_scan_string [lrange $var $i end]
    prefs::yyparse
    incr i [expr $prefs::yycnt-1]
}

proc ProcessSendPrefsCmd {proc id param {sock {}} {fn {}}} {
    global parse
    set parse(proc) $proc
    set parse(id) $id

    prefssend::YY_FLUSH_BUFFER
    prefssend::yy_scan_string $param
    prefssend::yyparse
}

proc PrefsSendCmdPrecision {} {
    global parse

    ProcessSendPrecisionCmd $parse(proc) $parse(id) {}
}

proc ProcessPrecisionCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    precision::YY_FLUSH_BUFFER
    precision::yy_scan_string [lrange $var $i end]
    precision::yyparse
    incr i [expr $precision::yycnt-1]
}

proc ProcessSendPrecisionCmd {proc id param {sock {}} {fn {}}} {
    global pds9

    $proc $id "$pds9(prec,linear) $pds9(prec,deg) $pds9(prec,hms) $pds9(prec,dms) $pds9(prec,len,linear) $pds9(prec,len,deg) $pds9(prec,len,arcmin) $pds9(prec,len,arcsec) $pds9(prec,angle)\n"
}

proc ProcessBgCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    bg::YY_FLUSH_BUFFER
    bg::yy_scan_string [lrange $var $i end]
    bg::yyparse
    incr i [expr $bg::yycnt-1]
}

proc ProcessSendBgCmd {proc id param {sock {}} {fn {}}} {
    global pds9
    $proc $id "$pds9(bg)\n"
}

proc ProcessNanCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    nan::YY_FLUSH_BUFFER
    nan::yy_scan_string [lrange $var $i end]
    nan::yyparse
    incr i [expr $nan::yycnt-1]
}

proc ProcessSendNanCmd {proc id param {sock {}} {fn {}}} {
    global pds9
    $proc $id "$pds9(nan)\n"
}

proc ProcessThreadsCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    threads::YY_FLUSH_BUFFER
    threads::yy_scan_string [lrange $var $i end]
    threads::yyparse
    incr i [expr $threads::yycnt-1]
}

proc ProcessSendThreadsCmd {proc id param {sock {}} {fn {}}} {
    global ds9
    $proc $id "$ds9(threads)\n"
}

proc ProcessSendIRAFAlignCmd {proc id param {sock {}} {fn {}}} {
    global pds9
    $proc $id [ToYesNo $pds9(iraf)]
}

proc ProcessCDCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    cd [lindex $var $i]
}

proc ProcessSendCDCmd {proc id param {sock {}} {fn {}}} {
    $proc $id "[pwd]\n"
}

proc ProcessConsoleCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    OpenConsole

    # ignore error message about ActiveTcl
    InitError tcl
}

proc ProcessCursorCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    cursor::YY_FLUSH_BUFFER
    cursor::yy_scan_string [lrange $var $i end]
    cursor::yyparse
    incr i [expr $cursor::yycnt-1]
}

proc CursorCmd {x y} {
    global current
    global ds9

    if {$current(frame) == {}} {
	return
    }

    switch -- $current(mode) {
	none {WarpCursor $ds9(canvas) $current(frame) $x $y}
	pointer -
	region -
	catalog -
	footprint {MarkerArrowKey $current(frame) $x $y}
	crosshair {CrosshairArrowKey $current(frame) $x $y}
	colorbar {}
	pan {PanCanvas $x $y}
	zoom -
	rotate -
	crop -
	examine -
	iexam -
	3d -
	illustrate {}
    }
}

proc ProcessSendDataCmd {proc id param sock fn} {
    global parse
    set parse(proc) $proc
    set parse(id) $id
    set parse(sock) $sock
    set parse(fn) $fn

    datasend::YY_FLUSH_BUFFER
    datasend::yy_scan_string $param
    datasend::yyparse
}

proc DataSendCmd {sys sky xx yy ww hh strip} {
    global parse
    global current

    if {$current(frame) == {}} {
        error "No current frame."
    }

    $current(frame) get data $sys $sky $xx $yy $ww $hh rr
    set ss {}
    foreach ii [array names rr] {
	if {$strip} {
	    append ss "$rr($ii)\n"
	} else {
	    append ss "$ii = $rr($ii)\n"
	}
    }
    ProcessSend $parse(proc) $parse(id) $parse(sock) $parse(fn) {.dat} $ss
}

proc ProcessIconifyCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    iconify::YY_FLUSH_BUFFER
    iconify::yy_scan_string [lrange $var $i end]
    iconify::yyparse
    incr i [expr $iconify::yycnt-1]
}

proc IconifyCmd {which} {
    global ds9

    if {$which} {
	wm iconify $ds9(top)
    } else {
	wm deiconify $ds9(top)
    }
}

proc ProcessSendIconifyCmd {proc id param {sock {}} {fn {}}} {
    global ds9
    if {[wm state $ds9(top)] == "normal"} {
	$proc $id "no\n"
    } else {
	$proc $id "yes\n"
    }
}

proc ProcessLowerCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    global ds9
    lower $ds9(top)
}

proc ProcessModeCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    mode::YY_FLUSH_BUFFER
    mode::yy_scan_string [lrange $var $i end]
    mode::yyparse
    incr i [expr $mode::yycnt-1]
}

proc ProcessQuitCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    QuitDS9
}

proc ProcessSendModeCmd {proc id param {sock {}} {fn {}}} {
    global current
    $proc $id "$current(mode)\n"
}

proc ProcessRaiseCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    global ds9
    raise $ds9(top)
}

proc ProcessSleepCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    # yes, we need this
    UpdateDS9
    RealizeDS9

    sleep::YY_FLUSH_BUFFER
    sleep::yy_scan_string [lrange $var $i end]
    sleep::yyparse
    incr i [expr $sleep::yycnt-1]
}

proc ProcessSourceCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    # we need to be realized
    # you never know what someone will try to do
    ProcessRealizeDS9

    source::YY_FLUSH_BUFFER
    source::yy_scan_string [lrange $var $i end]
    source::yyparse
    incr i [expr $source::yycnt-1]
}

proc SourceCmd {fn} {
    uplevel #0 "source $fn"
}

proc ProcessTclCmd {varname iname buf fn} {
    upvar $varname var
    upvar $iname i

    # backward compatibility
    switch -- [string tolower [lindex $var $i]] {
	yes -
	true -
	on -
	1 -
	no -
	false -
	off -
	0 {
	    return
	}
    }

    if {$buf != {}} {
	uplevel #0 $buf
    } elseif {$fn != {}} {
	if {[file exists $fn]} {
	    set ch [open $fn r]
	    set cmd [read $ch]
	    close $ch
	    uplevel #0 $cmd
	}
    } elseif {[lindex $var $i] != {}} {
	# special case
	uplevel #0 [lindex $var $i]
    }
}

# backward compatibility
proc ProcessThemeCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    global pds9
    set pds9(theme) [lindex $var $i]
    ThemeChange
}

# backward compatibility
proc ProcessSendThemeCmd {proc id param {sock {}} {fn {}}} {
    global pds9
    $proc $id "$pds9(theme)\n"
}

proc ProcessSendVersionCmd {proc id param {sock {}} {fn {}}} {
    global ds9
    $proc $id "$ds9(app) $ds9(version,display)\n"
}
