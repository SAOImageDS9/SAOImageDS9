#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

# HiPS (IVOA Hierarchical Progressive Surveys). A local HiPS is loaded
# into a frame as the HEALPix map it holds at one order (fitsy FitsHiPS),
# so every HEALPix projection option works. The name is the HiPS root
# directory, optionally followed by options in brackets:
#   /data/Fermi/HiPS[norder=3,proj=MOL,lon0=180]
# User documentation: ds9/doc/ref/file.html#HiPS.

# Load HiPS fn into the current frame, and return when it is loaded (1)
# or has failed (0, reported). A remote one is fetched first
# (HiPSFetch); meanwhile ds9 stays live, so it goes into the frame that
# was current when this was called.
proc ImportHiPSFile {fn} {
    global current

    set fn [HiPSNameToLoad $fn]
    if {$fn == {}} {
	return 0
    }
    set frame $current(frame)
    set local {}
    if {[HiPSIsURL $fn]} {
	set rc [catch {HiPSFetch $fn} local]
	HiPSClearErrorInfo
	if {$rc} {
	    Error "[msgcat::mc {Unable to load}] HiPS $fn: $local"
	    return 0
	}
    }
    return [HiPSImportLocal $fn $local $frame]
}

# Load HiPS fn without waiting for it (the dialogs, Open Recent): a
# remote one is fetched in the background, with a progress line and
# Cancel, then loaded into the frame that was current when it started
# (or the current one, if that has gone). Other loads may run meanwhile.
# A local one loads at once.
proc HiPSLoadAsync {fn} {
    global current

    set fn [HiPSNameToLoad $fn]
    if {$fn == {}} {
	return
    }
    if {![HiPSIsURL $fn]} {
	HiPSCmdLoad $fn
	return
    }
    HiPSFetchStart $fn [list HiPSLoadAsyncDone $fn $current(frame)]
}

proc HiPSLoadAsyncDone {fn frame local err} {
    if {$local == {}} {
	# a load the user cancelled needs no message
	if {$err != [msgcat::mc {cancelled}]} {
	    Error "[msgcat::mc {Unable to load}] HiPS $fn: $err"
	}
	return
    }
    HiPSImportLocal $fn $local $frame
    FinishLoad
}

# The name a HiPS is loaded (and recorded) as: an ID (CDS/P/DSS2/color)
# is the HiPS at the URL the MocServer gives for it, a file:// URL the
# directory. {} if the ID can't be resolved (reported).
proc HiPSNameToLoad {fn} {
    if {[HiPSIsID $fn]} {
	set rc [catch {HiPSResolveName $fn} url]
	HiPSClearErrorInfo
	if {$rc} {
	    Error "[msgcat::mc {Unable to load}] HiPS $fn: $url"
	    return {}
	}
	return $url
    }
    if {![HiPSIsURL $fn]} {
	return [HiPSFileURL $fn]
    }
    return $fn
}

# Load HiPS fn into frame (if it still exists, else the current one).
# local is what the reader reads, a remote HiPS's cache directory plus
# options ({} for a local HiPS); file,name keeps fn (what xpaget hips,
# Open Recent and backups record).
proc HiPSImportLocal {fn local frame} {
    global loadParam
    global ds9
    global current

    if {$frame != {} && $frame != $current(frame) &&
	[lsearch -exact $ds9(frames) $frame] >= 0} {
	GotoFrame $frame
    }

    set loadParam(file,type) hips
    set loadParam(file,mode) {}
    set loadParam(load,type) hips
    set loadParam(file,name) $fn
    set loadParam(file,fn) $local
    set loadParam(load,layer) {}
    set loadParam(hips,colour) 0
    set loadParam(hips,channel) {}

    # a colour HiPS goes to an RGB frame, one map per channel; anything
    # else to a plain frame
    set colour [HiPSIsColour [expr {$local != {} ? $local : $fn}]]
    HiPSPickFrame $colour

    # ProcessLoad's own error would replace the reader's reason (left in
    # ds9(msg) by internalError), so report both here
    set ds9(msg) {}
    if {$colour} {
	set ok [HiPSLoadColour]
    } else {
	set ok [ProcessLoad 0]
    }
    if {$ok} {
	global hipscube
	if {![info exists hipscube(reloading)] || !$hipscube(reloading)} {
	    HiPSApplyCut $fn
	    RecentAdd hips $fn
	}
	return 1
    }
    regsub {^HiPS: } $ds9(msg) {} why
    set ds9(msg) {}
    if {$why != {}} {
	Error "[msgcat::mc {Unable to load}] HiPS $fn: $why"
    } else {
	Error "[msgcat::mc {Unable to load}] HiPS $fn"
    }
    return 0
}

# The scale limits a HiPS suggests: for FITS tiles the survey's display
# range, hips_pixel_cut (physical values, as the map holds); for PNG/JPEG
# tiles 0-255, the creator's own stretch (the values are display levels,
# so the cut doesn't apply, and limits left from another image would be
# meaningless). They become the frame's user scale limits, on every
# channel of an RGB frame, unless turned off in Preferences > HEALPix.
# A later scale command (or a backup's saved scale) still wins, as it
# comes after the load.
proc HiPSApplyCut {fn} {
    global phpxopen
    global scale
    global current

    if {!$phpxopen(hipscut)} {
	return
    }
    if {[catch {HiPSReadProperties [HiPSRoot [HiPSLocalName $fn]]} props]} {
	return
    }
    if {[catch {hipsinfo format [HiPSLocalName $fn]} ext]} {
	return
    }
    if {$ext == {fits}} {
	set cut [HiPSProp $props hips_pixel_cut]
	if {[llength $cut] != 2} {
	    return
	}
	lassign $cut lo hi
	if {![string is double -strict $lo] || \
		![string is double -strict $hi] || $lo >= $hi} {
	    return
	}
    } else {
	set lo 0
	set hi 255
    }

    set scale(min) $lo
    set scale(max) $hi
    set which $current(frame)
    if {$which != {} && [$which get type] == {rgb}} {
	set save [$which get rgb channel]
	foreach cc {red green blue} {
	    $which rgb channel $cc
	    ChangeScaleLimit
	}
	$which rgb channel $save
	ChangeScaleLimit
    } else {
	ChangeScaleLimit
    }
}

# The root directory of a HiPS name (without its [options])
proc HiPSRoot {fn} {
    set id [string first "\[" $fn]
    if {$id > 0} {
	return [string range $fn 0 [expr $id-1]]
    }
    return $fn
}

# Is the HiPS named fn (local root or cache, with options) a colour
# HiPS that will be read from colour tiles: dataproduct_subtype color,
# and png/jpg tiles (a FITS HiPS is read as data)?
proc HiPSIsColour {fn} {
    if {[catch {HiPSReadProperties [HiPSRoot $fn]} props]} {
	return 0
    }
    if {[lsearch -exact [string tolower \
			    [HiPSProp $props dataproduct_subtype]] color] < 0} {
	return 0
    }
    if {[catch {hipsinfo format $fn} ext]} {
	return 0
    }
    return [expr {$ext in {png jpg}}]
}

# Make the current frame one a HiPS can load into: an RGB frame for a
# colour HiPS, else a plain (or 3D) one; a new frame if it isn't
proc HiPSPickFrame {colour} {
    global current

    if {$current(frame) == {}} {
	if {$colour} {
	    CreateRGBFrame
	} else {
	    CreateFrame
	}
	return
    }
    set type [$current(frame) get type]
    if {$colour} {
	if {$type != {rgb}} {
	    CreateRGBFrame
	}
    } else {
	if {$type != {base} && $type != {3d}} {
	    CreateFrame
	}
    }
}

# Load the colour HiPS in loadParam into the current RGB frame: the red,
# green and blue levels of its tiles into the matching channels
proc HiPSLoadColour {} {
    global current
    global loadParam

    set which $current(frame)
    set save [$which get rgb channel]
    # all three channels are replaced: clear them first, so the first
    # new channel isn't aligned (WCS) to the old images of the others
    if {[$which has fits]} {
	$which clear
    }
    # ProcessLoad clears loadParam when it is done
    set params [array get loadParam]
    set ok 1
    foreach cc {red green blue} nn {0 1 2} {
	$which rgb channel $cc
	array set loadParam $params
	set loadParam(hips,colour) 1
	set loadParam(hips,channel) $nn
	if {![ProcessLoad 0]} {
	    set ok 0
	    break
	}
    }
    $which rgb channel $save
    return $ok
}

# HiPS cubes (dataproduct_type cube, HiPS 1.0 sec. 4.2.3). The reader
# builds one frame of the cube at a time (slice=, default
# hips_cube_firstframe). ds9's Cube dialog drives it: cube.tcl asks its
# frame questions through CubeFrame, which a HiPS cube frame answers from
# its properties (HiPSCubeAnswer), and a new slice reloads the HiPS at
# that frame, keeping the view (HiPSSetSlice).

# The HiPS cube in frame which, as a dict (depth, slice 0-based, crpix,
# crval, cdelt, unit; crval {} if there is no third-axis WCS), or {}
proc HiPSCubeState {which} {
    if {$which == {} || ![llength [info commands $which]]} {
	return {}
    }
    set fn [HiPSFrameName $which]
    if {$fn == {}} {
	return {}
    }
    # asked on every mouse move (the info panel): the properties are
    # read once per HiPS, and again only if the file changes
    global hipscube
    set root [HiPSRoot [HiPSLocalName $fn]]
    if {[catch {file mtime [file join $root properties]} mt]} {
	return {}
    }
    if {![info exists hipscube(props,$root)] ||
	[lindex $hipscube(props,$root) 0] != $mt} {
	if {[catch {HiPSReadProperties $root} props]} {
	    return {}
	}
	set hipscube(props,$root) [list $mt $props]
    }
    set props [lindex $hipscube(props,$root) 1]
    if {![string match cube* [HiPSProp $props dataproduct_type image]]} {
	return {}
    }
    set depth [HiPSProp $props hips_cube_depth 1]
    # HIPSSLIC counts from 1
    set slice [string trim [$which get fits header keyword HIPSSLIC]]
    if {![string is integer -strict $depth] ||
	![string is integer -strict $slice]} {
	return {}
    }
    incr slice -1
    set crpix [HiPSProp $props data_cube_crpix3 1]
    set crval [HiPSProp $props data_cube_crval3]
    set cdelt [HiPSProp $props data_cube_cdelt3]
    if {![string is double -strict $crval] ||
	![string is double -strict $cdelt] || $cdelt == 0} {
	set crval {}
	set cdelt {}
    }
    if {![string is double -strict $crpix]} {
	set crpix 1
    }
    return [dict create depth $depth slice $slice crpix $crpix \
		crval $crval cdelt $cdelt \
		unit [HiPSCubeUnit $props]]
}

# data_cube_bunit3, or {} (some surveys write "null" for no unit)
proc HiPSCubeUnit {props} {
    set uu [string trim [HiPSProp $props data_cube_bunit3]]
    if {[string equal -nocase $uu null]} {
	return {}
    }
    return $uu
}

# the third-axis value of image slice ss (1-based)
proc HiPSCubeValue {st ss} {
    if {[dict get $st crval] == {}} {
	return $ss
    }
    return [expr {[dict get $st crval] +
		  ($ss - [dict get $st crpix])*[dict get $st cdelt]}]
}

# A frame command, as the Cube dialog sends it, answered for a HiPS cube
# (axis 2 is the cube's; image slices are 1-based)
proc HiPSCubeAnswer {which st args} {
    set depth [dict get $st depth]
    set cur [expr {[dict get $st slice] + 1}]
    set hasw [expr {[dict get $st crval] != {}}]
    switch -glob -- $args {
	{has fits cube} {return 1}
	{has wcs 3d *} {
	    # the cube's axis is in the HiPS's one WCS (wcs, not wcsa ...)
	    set sys [lindex $args 3]
	    return [expr {$sys == {image} || ($hasw && $sys == {wcs})}]
	}
	{get fits naxes} {return 3}
	{get fits depth} -
	{get fits depth 2} {return $depth}
	{get fits depth *} {return 1}
	{get fits slice} -
	{get fits slice 2} {return $cur}
	{get fits slice from image *} {
	    # get fits slice from image <sys>, or ... image <slice> <sys>
	    if {[llength $args] == 6} {
		set ss $cur
		set sys [lindex $args 5]
	    } else {
		set ss [lindex $args 5]
		set sys [lindex $args 6]
	    }
	    if {$sys == {image}} {
		return $ss
	    }
	    return [HiPSCubeValue $st $ss]
	}
	{get fits slice to image *} {
	    set vv [lindex $args 5]
	    set sys [lindex $args 6]
	    if {$sys == {image} || !$hasw} {
		return [expr {round($vv)}]
	    }
	    return [expr {round(($vv - [dict get $st crval])/
				[dict get $st cdelt] + [dict get $st crpix])}]
	}
	{get fits slice *} {return 1}
	{get crop 3d image} {return [list 1 $depth]}
	{get fits header keyword *} {
	    set key [string trim [lindex $args end] "{}'"]
	    if {[string match CTYPE3* $key]} {
		set uu [dict get $st unit]
		return [expr {$uu != {} ? $uu : {HiPS frame}}]
	    }
	    return [$which {*}$args]
	}
	{update fits slice *} {
	    # update fits slice <axis> <slice>, or <value> <sys>
	    set aa [lindex $args 3]
	    set bb [lindex $args 4]
	    if {$bb == {}} {
		set ss $aa
	    } elseif {[string is integer -strict $aa] && $aa >= 2 && $aa <= 9 &&
		      [string is integer -strict $bb]} {
		if {$aa != 2} {
		    return
		}
		set ss $bb
	    } else {
		set ss [HiPSCubeAnswer $which $st get fits slice to image $aa $bb]
	    }
	    set ss [expr {round($ss)}]
	    if {$ss < 1} {
		set ss 1
	    } elseif {$ss > $depth} {
		set ss $depth
	    }
	    HiPSSetSlice $which [expr {$ss - 1}]
	    return
	}
	default {return [$which {*}$args]}
    }
}

# name with option key=value set (added, or replacing an earlier one)
proc HiPSWithOption {fn key value} {
    set root [HiPSRoot $fn]
    set opts {}
    foreach kv [split [string trim [string range $fn [string length $root] end] {[]}] ,] {
	if {$kv == {}} {
	    continue
	}
	if {[string tolower [string trim [lindex [split $kv =] 0]]] == $key} {
	    continue
	}
	lappend opts $kv
    }
    lappend opts "$key=$value"
    return "$root\[[join $opts ,]\]"
}

# Show frame f (0-based) of the HiPS cube in frame which: reload it there
# (the suggested cut and Open Recent are left alone), keeping the zoom and
# the sky position at the centre
proc HiPSSetSlice {which f} {
    global current
    global hipscube

    set st [HiPSCubeState $which]
    if {$st == {} || [dict get $st slice] == $f} {
	return
    }
    # slice= counts from 1
    set fn [HiPSWithOption [HiPSFrameName $which] slice [expr {$f+1}]]

    # a deep window's pixel is finer than the reloaded coarse window's:
    # keep the on-screen scale (zoom per window pixel), which also takes
    # the new frame deep again
    set zoom [$which get zoom]
    set pix0 [HiPSWindowPixel $which]
    set pan [$which get cursor wcs icrs degrees]
    set save $current(frame)
    if {$which != $current(frame)} {
	set current(frame) $which
    }

    set hipscube(reloading) 1
    set ok [ImportHiPSFile $fn]
    set hipscube(reloading) 0
    if {$ok} {
	set pix1 [HiPSWindowPixel $which]
	if {$pix0 > 0 && $pix1 > 0 && abs($pix1/$pix0-1) > 1e-9} {
	    set zz {}
	    foreach z $zoom {
		lappend zz [expr {$z*$pix1/$pix0}]
	    }
	    set zoom $zz
	}
	ZoomTo {*}$zoom
	if {[llength $pan] == 2} {
	    PanToFrame $which {*}$pan wcs icrs
	}
    }
    set current(frame) $save
    UpdateCubeMotionDialog
}

# the size of frame which's window pixel (deg), or 0
proc HiPSWindowPixel {which} {
    if {[catch {expr {abs([$which get fits header keyword CDELT2])}} pix]} {
	return 0
    }
    return $pix
}

# the HiPS name (root directory plus options) loaded in frame which, or
# {} if it doesn't hold a HiPS. ProcessLoad saves each frame's load
# parameters in a global array named after the frame.
proc HiPSFrameName {which} {
    if {$which == {} || ![$which has fits]} {
	return {}
    }
    # an RGB frame keeps each channel's load parameters; a colour HiPS
    # is in all three
    if {[$which get type] == {rgb}} {
	upvar #0 ${which}[$which get rgb channel] var
    } else {
	upvar #0 $which var
    }
    if {![info exists var(file,type)] || $var(file,type) != {hips}} {
	return {}
    }
    return $var(file,name)
}

# The global array of load parameters (ProcessLoad) that keeps frame
# which's HiPS state (its coverage overlay): the frame's own, or in an
# RGB frame the red channel's. A colour HiPS is in all three channels,
# and a backup restores it from the red one (BackupFrameLoad), so its
# coverage goes there too, and is reset when the HiPS is loaded again.
proc HiPSParamVar {which} {
    if {$which != {} && [$which get type] == {rgb}} {
	return ${which}red
    }
    return $which
}

# run script with frame which's red channel current (an RGB frame's
# coverage contour is the red channel's), then put the channel back
proc HiPSOnRed {which script} {
    if {[$which get type] != {rgb}} {
	return [uplevel 1 $script]
    }
    set old [$which get rgb channel]
    $which rgb channel red
    set rc [catch {uplevel 1 $script} rr]
    $which rgb channel $old
    return -code $rc $rr
}

# backup/restore: a backup names the HiPS (root plus options) and never
# copies it. If the directory has gone, ask for its new place. coverage
# is which aux contour is the coverage overlay ({} if none); the contour
# itself comes back with the frame's other aux contours, in order.
proc HiPSRestore {fn {coverage {}}} {
    set id [string first "\[" $fn]
    if {$id > 0} {
	set dir [string range $fn 0 [expr $id-1]]
	set ext [string range $fn $id end]
    } else {
	set dir $fn
	set ext {}
    }

    # a remote HiPS is fetched again (from the cache when it can be)
    if {![HiPSIsURL $dir] && ![file isdirectory $dir]} {
	Error "[msgcat::mc {Unable to load}] HiPS $dir"
	set dir [tk_chooseDirectory -mustexist 1 \
		     -title [msgcat::mc {Find HiPS directory}]]
	if {$dir == {}} {
	    Error [msgcat::mc {An error has occurred during restore}]
	    return 0
	}
    }
    if {![ImportHiPSFile "$dir$ext"]} {
	return 0
    }
    if {$coverage != {}} {
	global current
	upvar #0 [HiPSParamVar $current(frame)] var
	set var(hips,coverage) $coverage
    }
    return 1
}

# Coverage overlay. A HiPS's Moc.fits (HiPS 1.0 sec. 4.4.2) says where
# the survey has data. It is drawn as the edge of the coverage: the MOC
# is loaded into a scratch frame as a plate carree HEALPix image (capped
# at order hipscov(order) with mocorder=, so a deep MOC stays small; every
# CAR pixel is sky, unlike the HPX layout's gaps), contoured at 0.5,
# and the contour is pasted into the HiPS frame through sky coordinates
# as an aux contour. That works whatever the MOC's and the survey's
# frames and the projection, and the HEALPix windows already carry aux
# contours through recentring. The frame's saved load parameters keep
# which aux contour it is (hips,coverage), so turning it off removes
# only that one.
proc HiPSCoverage {which on} {
    upvar #0 [HiPSParamVar $which] var

    if {$on} {
	if {[info exists var(hips,coverage)]} {
	    return 1
	}
	return [HiPSCoverageShow $which]
    } else {
	HiPSCoverageHide $which
	return 1
    }
}

proc HiPSCoverageShown {which} {
    if {$which == {} || [HiPSFrameName $which] == {}} {
	return 0
    }
    upvar #0 [HiPSParamVar $which] var
    return [info exists var(hips,coverage)]
}

proc HiPSCoverageShow {which} {
    global ds9
    global current
    global loadParam
    global hipscov
    upvar #0 [HiPSParamVar $which] var

    set fn [HiPSFrameName $which]
    if {$fn == {}} {
	Error [msgcat::mc {HiPS coverage: the current frame does not hold a HiPS}]
	return 0
    }
    set moc [file join [HiPSRoot [HiPSLocalName $fn]] Moc.fits]
    if {![file isfile $moc] && [HiPSIsURL $fn]} {
	set url [string trimright [HiPSRoot $fn] /]
	set tmp [HiPSTemp $moc]
	if {[HiPSGet $url/Moc.fits $tmp] == 200} {
	    HiPSKeep $tmp $moc
	} else {
	    catch {file delete -force $tmp}
	}
    }
    if {![file isfile $moc]} {
	Error "[msgcat::mc {HiPS coverage: no MOC}] ($moc)"
	return 0
    }

    # contour the MOC in a scratch frame; loadParam is the caller's
    # and leave the frame numbering as it was
    set save [array get loadParam]
    set seq $ds9(seq)
    CreateFrame
    set mf $current(frame)
    array set loadParam [list file,type fits file,mode {} \
			     load,type mmapincr load,layer {} \
			     file,name "$moc\[mocorder=$hipscov(order),proj=car\]"]
    set cc {}
    set loaded [ProcessLoad 0]
    if {$loaded} {
	$mf contour create $hipscov(color) $hipscov(width) 0 block 1 1 \
	    linear 1000 minmax local 0 1 "\"0.5\""
	set cc [$mf get contour wcs fk5]
    }
    DeleteSingleFrame $mf
    set ds9(seq) $seq
    array set loadParam $save
    GotoFrame $which

    # a vertex off the sky (the CAR image's edge) breaks the line there;
    # pieces of fewer than 2 points are dropped
    set out {}
    set npts 0
    set piece {}
    foreach line [split $cc \n] {
	if {[regexp {^\s*[-0-9.eE+]+\s+[-0-9.eE+]+\s*$} $line]} {
	    lappend piece $line
	    continue
	}
	# anything else ends the piece: nan, (, ), level=, ...
	if {[llength $piece] >= 2} {
	    lappend out "(" {*}$piece ")"
	    incr npts [llength $piece]
	}
	set piece {}
	if {![string match {*nan*} $line] && $line != "(" && $line != ")"} {
	    lappend out $line
	}
    }
    if {!$loaded} {
	Error "[msgcat::mc {HiPS coverage: unable to read}] $moc"
	return 0
    }
    # a MOC covering the whole sky has no edge: nothing to draw
    if {!$npts} {
	set var(hips,coverage) all
	return 1
    }
    set cc [join $out \n]

    HiPSOnRed $which {
	set var(hips,coverage) [$which get contour aux count]
	$which contour paste cc $hipscov(color) $hipscov(width) 0 0 0
    }
    UpdateContourDialog
    return 1
}

proc HiPSCoverageHide {which} {
    if {$which == {} || ![llength [info commands $which]]} {
	return
    }
    upvar #0 [HiPSParamVar $which] var

    if {![info exists var(hips,coverage)]} {
	return
    }
    set nn $var(hips,coverage)
    unset var(hips,coverage)
    # nn is the set's place in the list; delete takes its id
    HiPSOnRed $which {
	if {[string is integer -strict $nn] &&
	    $nn < [$which get contour aux count]} {
	    $which contour delete aux [lindex [$which get contour aux] $nn 0]
	}
    }
    UpdateContourDialog
}

# Analysis > HiPS Coverage
proc HiPSCoverageMenu {} {
    global current
    global hipscov

    HiPSCoverage $current(frame) $hipscov(view)
    UpdateHiPSCoverageMenu
    if {$hipscov(view) && \
	    [HiPSCoverageWhole $current(frame)]} {
	Info [msgcat::mc {HiPS coverage: the MOC covers the whole sky}]
    }
}

# the coverage is shown, and is the whole sky (nothing drawn)
proc HiPSCoverageWhole {which} {
    if {![HiPSCoverageShown $which]} {
	return 0
    }
    upvar #0 [HiPSParamVar $which] var
    return [expr {$var(hips,coverage) == {all}}]
}

# The properties (kept in the cache for a remote HiPS) say the HiPS
# covers the whole sky: moc_sky_fraction 1. Without the key, or without
# properties, it may not.
proc HiPSCoverageAllSky {fn} {
    if {[catch {HiPSReadProperties [HiPSRoot [HiPSLocalName $fn]]} props]} {
	return 0
    }
    set frac [HiPSProp $props moc_sky_fraction]
    return [expr {[string is double -strict $frac] && $frac >= 1}]
}

proc UpdateHiPSCoverageMenu {} {
    global ds9
    global current
    global hipscov

    set hipscov(view) [HiPSCoverageShown $current(frame)]
    set state disabled
    if {$hipscov(view)} {
	# shown (e.g. by xpa or a backup): it can still be turned off
	set state normal
    } elseif {$current(frame) != {}} {
	set fn [HiPSFrameName $current(frame)]
	# a remote HiPS's Moc.fits is fetched when asked for; a survey
	# of the whole sky has no edge to draw
	if {$fn != {} && ![HiPSCoverageAllSky $fn] && ([HiPSIsURL $fn] || \
		[file isfile [file join [HiPSRoot [HiPSLocalName $fn]] \
				  Moc.fits]])} {
	    set state normal
	}
    }
    catch {$ds9(mb).analysis entryconfig [msgcat::mc {HiPS Coverage}] \
	       -state $state}
}

proc HiPSCoverageCmd {on} {
    global current

    if {$current(frame) == {}} {
	return
    }
    HiPSCoverage $current(frame) $on
    UpdateHiPSCoverageMenu
}

# hips cancel: stop fetching deep windows' tiles, and every load
proc HiPSCancelCmd {} {
    HiPSCancel
    HiPSDeepCancel
}

# hips close: clear the current frame, if it holds a HiPS
proc HiPSCloseCmd {} {
    global current

    if {[HiPSFrameName $current(frame)] == {}} {
	return
    }
    HiPSDeepDrop $current(frame)
    HiPSDeepStatus
    ClearCurrentFrame
}

proc ProcessHiPSCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    hips::YY_FLUSH_BUFFER
    hips::yy_scan_string [lrange $var $i end]
    hips::yyparse
    incr i [expr $hips::yycnt-1]
}

proc HiPSCmdLoad {fn} {
    ImportHiPSFile $fn
    FinishLoad
}

# xpaget/samp hips (hipssendparser.tac):
#   hips                     the HiPS in the current frame, or nothing
#   hips coverage            yes or no
#   hips status              tiles still to come for deep windows
#   hips list [update] [pattern]
proc ProcessSendHiPSCmd {proc id param {sock {}} {fn {}}} {
    global parse
    set parse(proc) $proc
    set parse(id) $id
    set parse(sock) $sock
    set parse(fn) $fn

    hipssend::YY_FLUSH_BUFFER
    hipssend::yy_scan_string $param
    hipssend::yyparse
}

proc HiPSSendCmdName {} {
    global parse
    global current

    $parse(proc) $parse(id) "[HiPSFrameName $current(frame)]\n"
}

proc HiPSSendCmdCoverage {} {
    global parse
    global current

    $parse(proc) $parse(id) [ToYesNo [HiPSCoverageShown $current(frame)]]
}

proc HiPSSendCmdStatus {} {
    global parse

    $parse(proc) $parse(id) "[HiPSDeepPending]\n"
}

proc HiPSSendCmdList {update pattern} {
    global parse

    # many lines: SAMP sends them as a file
    ProcessSend $parse(proc) $parse(id) $parse(sock) $parse(fn) {.txt} \
	[HiPSListText $update $pattern]
}

# The HiPS window's File > Open...
# Choose a HiPS root directory, then the order and projection. The
# order list mirrors the reader's choice (fitsy/hips.C): order K reads
# its Allsky.fits if that holds full-size tiles, else its tiles, else a
# reduced Allsky; without norder=, the largest map up to nside 2048
# (HIPS_NSIDE_AUTO), the Allsky winning ties; nothing above nside 8192
# (HIPS_NSIDE_MAX).

proc HiPSOpenDef {} {
    global hipsopen
    global hipscov

    # coverage overlay: the Analysis menu's checkbutton (current frame),
    # its line, and the deepest MOC order drawn
    set hipscov(view) 0
    set hipscov(color) cyan
    set hipscov(width) 1
    set hipscov(order) 9

    set hipsopen(nside,auto) 2048
    set hipsopen(nside,max) 8192

    # the last directory and projection chosen, for the rest of the
    # session. The centre and fov are not kept: each survey has its own
    # frame and initial view.
    set hipsopen(dir) {}
    set hipsopen(url) {}
    set hipsopen(proj) hpx

    # the HiPS window (File > Open as > HiPS)
    global hipslist
    set hipslist(top) .hips
    set hipslist(mb) .hipsmb
}

# A number for the dialog's fields: 6 decimals, no trailing zeros
proc HiPSOpenFmt {vv} {
    if {$vv == {}} {
	return {}
    }
    return [HPXOpenNum [format %.6f $vv]]
}

# What the reader will use for a zenithal window that has no lon0, lat0
# or fov (FitsHiPS::initialView): a dict of lon0 lat0 fov, as the
# dialog's fields would show them
proc HiPSOpenViewDefaults {proj} {
    global hpxed

    set pi [HPXOpenProjInfo $proj]
    set view $hpxed(view)
    if {[dict get $view lat] != {}} {
	set lon0 [dict get $view lon]
	set lat0 [dict get $view lat]
    } else {
	set lon0 0
	set lat0 [lindex $pi 3]
    }
    set fov [dict get $view fov]
    if {$fov == {}} {
	set fov [lindex $pi 4]
    } elseif {$fov > [lindex $pi 5]} {
	set fov [lindex $pi 5]
    }
    return [dict create lon0 [HiPSOpenFmt $lon0] lat0 [HiPSOpenFmt $lat0] \
		fov [HiPSOpenFmt $fov]]
}

# The projection changed. Moving to a zenithal window from another kind
# starts it at the survey's initial view; between zenithal projections
# the centre is kept and the fov kept within the new one's limit.
proc HiPSOpenProjChanged {} {
    global hpxed

    set oldkind [HPXOpenProjKind $hpxed(oldproj)]
    HPXOpenProjChanged
    set pi [HPXOpenProjInfo $hpxed(proj)]
    if {[lindex $pi 1] != {zenithal}} {
	return
    }
    if {$oldkind != {zenithal}} {
	set dd [HiPSOpenViewDefaults $hpxed(proj)]
	foreach key {lon0 lat0 fov} {
	    set hpxed($key) [dict get $dd $key]
	}
    } else {
	set fov [string trim $hpxed(fov)]
	if {[string is double -strict $fov] && $fov > [lindex $pi 5]} {
	    set hpxed(fov) [lindex $pi 5]
	}
    }
}

# The projection options for the dialog's values. A zenithal window
# writes lon0/lat0 (both, so the reader keeps them) and fov only when
# they differ from what the reader would use without them.
proc HiPSOpenProjOptions {vals} {
    set proj [dict get $vals proj]
    if {[HPXOpenProjKind $proj] != {zenithal}} {
	return [HPXOpenProjOptions $vals]
    }

    set opts [list "proj=$proj"]
    set dd [HiPSOpenViewDefaults $proj]
    set lon0 [HiPSOpenFmt [dict get $vals lon0]]
    set lat0 [HiPSOpenFmt [dict get $vals lat0]]
    if {$lon0 == {}} {
	set lon0 [dict get $dd lon0]
    }
    if {$lat0 == {}} {
	set lat0 [dict get $dd lat0]
    }
    if {$lon0 != [dict get $dd lon0] || $lat0 != [dict get $dd lat0]} {
	lappend opts "lon0=$lon0" "lat0=$lat0"
    }
    set fov [HiPSOpenFmt [dict get $vals fov]]
    if {$fov != {} && $fov != [dict get $dd fov]} {
	lappend opts "fov=$fov"
    }
    return $opts
}

# The HiPS window's File > Open URL...: a remote HiPS, by URL or by ID. Its
# properties are fetched (into the cache) for the dialog; the load
# fetches what the chosen order needs (hipsnet.tcl).
proc OpenHiPSURLDialog {} {
    global hipsopen

    set url $hipsopen(url)
    if {![EntryDialog [msgcat::mc {Open HiPS URL}] \
	      [msgcat::mc {HiPS URL (the directory holding properties) or ID}] \
	      60 url]} {
	return
    }
    set url [string trimright [string trim $url] /]
    if {$url == {}} {
	return
    }
    set hipsopen(url) $url

    if {[HiPSIsID $url]} {
	set id [HiPSIDOf $url]
	set rc [catch {HiPSResolveID $id} url]
	HiPSClearErrorInfo
	if {$rc} {
	    Error "[msgcat::mc {Unable to load}] HiPS $id: $url"
	    return
	}
    }
    HiPSOpenURL $url
}

# The Open HiPS dialog for a HiPS URL (file:// is a local HiPS), then
# the load (in the background)
proc HiPSOpenURL {url} {
    if {![HiPSIsURL $url]} {
	set dir [HiPSFileURL $url]
	set fn [HiPSOpenParamsDialog $dir]
    } else {
	set dir [HiPSCacheDir $url]
	set rc [catch {HiPSFetchProperties $url $dir} err]
	HiPSClearErrorInfo
	if {$rc} {
	    Error "[msgcat::mc {Unable to load}] HiPS $url: $err"
	    return
	}
	set fn [HiPSOpenParamsDialog $dir $url]
    }
    if {$fn == {}} {
	return
    }
    HiPSLoadAsync $fn
}

# File > Open as > HiPS...: the HiPS window. A tool window, left open,
# listing the image and cube HiPS the MocServer knows (hipsnet.tcl),
# filtered by ID or title as you type; the one chosen goes on to the
# Open HiPS dialog and loads in the background. Its File menu also opens
# a local HiPS (a directory) or one by URL or ID, so the window is
# useful when the list can't be had (no network: it says why).
proc HiPSDialog {} {
    global hipslist
    global ds9

    set w $hipslist(top)
    set mb $hipslist(mb)
    if {[winfo exists $w]} {
	DialogRaise $w
	return
    }
    if {![info exists hipslist(filter)]} {
	set hipslist(filter) {}
    }
    set hipslist(recs) {}
    set hipslist(count) {}
    set hipslist(status) {}

    Toplevel $w $mb 7 [msgcat::mc {HiPS}] HiPSDestroyDialog

    $mb add cascade -label [msgcat::mc {File}] -menu $mb.file
    $mb add cascade -label [msgcat::mc {Edit}] -menu $mb.edit
    $mb add cascade -label [msgcat::mc {Cache}] -menu $mb.cache

    ThemeMenu $mb.file
    $mb.file add command -label "[msgcat::mc {Open}]..." \
	-command OpenHiPSDialog
    $mb.file add command -label "[msgcat::mc {Open URL}]..." \
	-command OpenHiPSURLDialog
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Open Selected}] \
	-command HiPSListOpen
    $mb.file add command -label [msgcat::mc {Update List}] \
	-command HiPSListUpdate
    $mb.file add separator
    $mb.file add command -label [msgcat::mc {Close}] \
	-command HiPSDestroyDialog -accelerator "${ds9(ctrl)}W"

    EditMenu $mb hipslist
    $mb.edit insert [msgcat::mc {Paste}] command \
	-label [msgcat::mc {Copy Cell}] -command [list TVCopyCell hipslist] \
	-accelerator "${ds9(shiftctrl)}C"

    ThemeMenu $mb.cache
    $mb.cache add command -label [msgcat::mc {Clear}] \
	-command HiPSCacheClearCmd

    set f [ttk::frame $w.filter]
    ttk::label $f.tfilter -text [msgcat::mc {Filter}]
    ttk::entry $f.filter -textvariable hipslist(filter) -width 40
    ttk::label $f.count -textvariable hipslist(count)
    pack $f.tfilter -side left -padx 2
    pack $f.filter -side left -padx 2 -fill x -expand true
    pack $f.count -side left -padx 4

    set f [ttk::frame $w.list]
    set hipslist(tree) $f.tree
    ttk::treeview $f.tree -columns {id title type} -show headings \
	-selectmode browse -height 20 -yscrollcommand [list $f.yscroll set]
    ttk::scrollbar $f.yscroll -orient vertical -command [list $f.tree yview]
    $f.tree heading id -text [msgcat::mc {ID}] -anchor w
    $f.tree heading title -text [msgcat::mc {Title}] -anchor w
    $f.tree heading type -text [msgcat::mc {Type}] -anchor w
    $f.tree column id -width 260 -stretch 0
    $f.tree column title -width 380
    $f.tree column type -width 60 -stretch 0
    TVCellInit hipslist $f.tree
    grid $f.tree $f.yscroll -sticky news
    grid rowconfigure $f 0 -weight 1
    grid columnconfigure $f 0 -weight 1

    ttk::label $w.status -textvariable hipslist(status) -anchor w

    set f [ttk::frame $w.buttons]
    ttk::button $f.open -text [msgcat::mc {Open}] -command HiPSListOpen \
	-default active
    ttk::button $f.update -text [msgcat::mc {Update List}] \
	-command HiPSListUpdate
    ttk::button $f.close -text [msgcat::mc {Close}] -command HiPSDestroyDialog
    pack $f.open $f.update $f.close -side left -expand true -padx 2 -pady 4

    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.status -side bottom -fill x -padx 4
    pack $w.filter -side top -fill x -padx 2 -pady 2
    pack $w.list -side top -fill both -expand true -padx 2 -pady 2

    bind $w.filter.filter <KeyRelease> HiPSListFill
    bind $hipslist(tree) <Double-1> HiPSListOpen
    bind $w <Return> HiPSListOpen
    bind $w <<Close>> HiPSDestroyDialog

    focus $w.filter.filter
    HiPSListLoad 0
}

# Cache > Clear: as Preferences > HEALPix > Clear HiPS Cache, which keeps
# the HiPS shown in a frame or being loaded; the status line says what
# was freed
proc HiPSCacheClearCmd {} {
    global hipslist

    set root [HiPSCacheRoot]
    set before [expr {[file isdirectory $root] ? [HiPSDirSize $root] : 0}]
    HiPSCacheClear
    set after [expr {[file isdirectory $root] ? [HiPSDirSize $root] : 0}]
    set kept [llength [HiPSCacheInUse]]
    set mb [format %.1f [expr {($before-$after)/1048576.0}]]
    set msg "[msgcat::mc {HiPS cache cleared}]: $mb MB"
    if {$kept} {
	append msg ", $kept [msgcat::mc {kept (shown or loading)}]"
    }
    set hipslist(status) $msg
}

proc HiPSDestroyDialog {} {
    global hipslist

    if {[winfo exists $hipslist(top)]} {
	destroy $hipslist(top)
	destroy $hipslist(mb)
    }
    # the filter is kept for next time
    unset -nocomplain hipslist(recs) hipslist(tree)
}

# fill the list (update: ask the MocServer again); without one, say why
proc HiPSListLoad {update} {
    global hipslist

    set hipslist(status) [msgcat::mc {Asking the MocServer for its list of HiPS...}]
    set rc [catch {HiPSListRecords $update} recs]
    HiPSClearErrorInfo
    # the window may have been closed meanwhile
    if {![winfo exists $hipslist(top)]} {
	return
    }
    if {$rc || $recs == {}} {
	if {$rc} {
	    set hipslist(status) "[msgcat::mc {No list of HiPS}]: $recs"
	} else {
	    set hipslist(status) [msgcat::mc {No list of HiPS}]
	}
	if {$update && $hipslist(recs) != {}} {
	    # keep the list shown
	    append hipslist(status) " ([msgcat::mc {the earlier list is shown}])"
	    return
	}
	set hipslist(recs) {}
    } else {
	set hipslist(recs) $recs
	set hipslist(status) {}
    }
    HiPSListFill
}

proc HiPSListUpdate {} {
    global hipslist

    if {[winfo exists $hipslist(top)]} {
	HiPSListLoad 1
    }
}

# the selected HiPS: the Open HiPS dialog for it, then the load
proc HiPSListOpen {} {
    global hipslist

    if {![info exists hipslist(tree)] || ![winfo exists $hipslist(tree)]} {
	return
    }
    set id [lindex [$hipslist(tree) selection] 0]
    if {$id == {}} {
	return
    }
    set rc [catch {HiPSResolveID $id} url]
    HiPSClearErrorInfo
    if {$rc} {
	Error "[msgcat::mc {Unable to load}] HiPS $id: $url"
	return
    }
    HiPSOpenURL $url
}

# the list, as filtered; the selection kept if still shown, else the first
proc HiPSListFill {} {
    global hipslist

    set tree $hipslist(tree)
    set sel [lindex [$tree selection] 0]
    TVCellClear hipslist
    $tree delete [$tree children {}]
    set recs [HiPSListMatch $hipslist(recs) $hipslist(filter)]
    foreach rec $recs {
	set id [HiPSProp $rec ID]
	# an ID is unique in the registry; the item's id
	if {[$tree exists $id]} {
	    continue
	}
	$tree insert {} end -id $id -values [list $id \
	    [HiPSProp $rec obs_title] [HiPSProp $rec dataproduct_type]]
    }
    set hipslist(count) "[llength [$tree children {}]] / [llength $hipslist(recs)]"
    if {$sel == {} || ![$tree exists $sel]} {
	set sel [lindex [$tree children {}] 0]
    }
    if {$sel != {}} {
	$tree selection set $sel
	$tree see $sel
    }
}

proc OpenHiPSDialog {} {
    global current
    global hipsopen

    set opts [list -mustexist 1 -title [msgcat::mc {Open HiPS}]]
    if {$hipsopen(dir) != {} && [file isdirectory $hipsopen(dir)]} {
	lappend opts -initialdir $hipsopen(dir)
    }
    set dir [tk_chooseDirectory {*}$opts]
    if {$dir == {}} {
	return
    }
    set dir [file normalize $dir]
    # also accept a directory one level inside the HiPS (e.g. Norder3)
    if {![file isfile [file join $dir properties]] && \
	    [file isfile [file join [file dirname $dir] properties]]} {
	set dir [file dirname $dir]
    }
    set hipsopen(dir) [file dirname $dir]

    set fn [HiPSOpenParamsDialog $dir]
    if {$fn == {}} {
	return
    }

    # ImportHiPSFile picks the frame (RGB for a colour HiPS)
    HiPSLoadAsync $fn
}

# The properties file as a dict, the first of repeated keys winning.
# Throws if it can't be read.
proc HiPSReadProperties {dir} {
    set ch [open [file join $dir properties] r]
    set props {}
    while {[gets $ch line] >= 0} {
	set line [string trim $line]
	if {$line == {} || [string index $line 0] == "#"} {
	    continue
	}
	set id [string first = $line]
	if {$id < 1} {
	    continue
	}
	set key [string trim [string range $line 0 [expr $id-1]]]
	set val [string trim [string range $line [expr $id+1] end]]
	if {![dict exists $props $key]} {
	    dict set props $key $val
	}
    }
    close $ch
    return $props
}

proc HiPSProp {props key {default {}}} {
    if {[dict exists $props $key] && [dict get $props $key] != {}} {
	return [dict get $props $key]
    }
    return $default
}

# What each order present in dir can give, as a list of dicts, deepest
# first: order, nside and source (allsky, tiles, reduced, or {} for
# nothing readable) for norder=K; tiles (FITS tiles present), total
# (tiles in the sky), allsky (usable Allsky tile width, 0 if none) and
# allskybad (1 if an Allsky is there but can't be used, e.g. truncated)
proc HiPSOpenOrders {dir width {ext fits} {sfx {}}} {
    global hipsopen

    set orders {}
    foreach dd [glob -nocomplain -types d -directory $dir Norder*] {
	set kk [string range [file tail $dd] 6 end]
	if {[string is integer -strict $kk] && $kk >= 0 && $kk <= 29} {
	    lappend orders [scan $kk %d]
	}
    }

    set rr {}
    foreach kk [lsort -integer -decreasing -unique $orders] {
	set od [file join $dir "Norder$kk"]
	set total [expr {12*(wide(1)<<(2*$kk))}]
	# this cube frame's tiles only (NpixN_n; frame 0 has no suffix).
	# An order too deep to load is only checked for any (a local copy
	# of a deep survey may hold millions); tiles is then -1.
	set deep [expr {(wide($width)<<$kk) > $hipsopen(nside,max)}]
	set tiles 0
	foreach dd [glob -nocomplain -types d -directory $od Dir*] {
	    foreach ff [glob -nocomplain -types f -directory $dd Npix*.$ext] {
		if {[regexp "^Npix\\d+$sfx\\.$ext\$" [file tail $ff]]} {
		    incr tiles
		    if {$deep} {
			break
		    }
		}
	    }
	    if {$deep && $tiles} {
		set tiles -1
		break
	    }
	}

	# the Allsky's tile width as the reader reads it (0 if none or
	# unusable), and whether one is there but can't be used
	set aw 0
	set abad 0
	if {$kk <= 3} {
	    catch {lassign [hipsinfo allsky "$dir\[format=$ext\]" $kk] aw abad}
	}

	# with a reduced Allsky too, the tiles are read only if they are all
	# there (FitsHiPS::allTiles): ask the reader
	set partial 0
	if {$aw > 0 && $aw != $width && $tiles != 0 &&
	    ![catch {hipsinfo describe "$dir\[format=$ext,norder=$kk\]"} dd]} {
	    set partial [expr {[dict get $dd source] != {tiles}}]
	}

	if {$aw == $width} {
	    set source allsky
	    set nside [expr {$width<<$kk}]
	} elseif {$tiles != 0 && !$partial} {
	    set source tiles
	    set nside [expr {wide($width)<<$kk}]
	} elseif {$aw > 0} {
	    set source reduced
	    set nside [expr {$aw<<$kk}]
	} else {
	    set source {}
	    set nside 0
	}
	lappend rr [dict create order $kk nside $nside source $source \
			tiles $tiles total $total allsky $aw allskybad $abad]
    }
    return $rr
}

# The orders of a remote HiPS, from its properties alone (the tiles
# aren't known until fetched): order, nside, source remote, tiles (about:
# 12*4^K scaled by moc_sky_fraction), total, bytes to fetch (about),
# toobig (more than the fetch limit), deepest first
proc HiPSOpenRemoteOrders {props width ext maxorder} {
    global hipsnet

    set minorder [HiPSProp $props hips_order_min 0]
    if {![string is integer -strict $minorder] || $minorder < 0} {
	set minorder 0
    }
    set frac [HiPSProp $props moc_sky_fraction 1]
    if {![string is double -strict $frac] || $frac <= 0 || $frac > 1} {
	set frac 1
    }
    set bitpix [HiPSProp $props hips_pixel_bitpix -32]
    if {$ext != {fits} || ![string is integer -strict $bitpix] ||
	$bitpix == 0} {
	set bitpix 8
    }
    set rr {}
    for {set kk $maxorder} {$kk >= $minorder} {incr kk -1} {
	set total [expr {12*(wide(1)<<(2*$kk))}]
	set tiles [expr {wide(ceil($total*$frac))}]
	set bytes [expr {$tiles*$width*$width*abs($bitpix)/8}]
	lappend rr [dict create order $kk nside [expr {wide($width)<<$kk}] \
			source remote tiles $tiles total $total bytes $bytes \
			toobig [expr {$bytes > $hipsnet(maxbytes)}] \
			allsky 0 allskybad 0]
    }
    return $rr
}

# "12 MB": the map's memory (4-byte pixels)
proc HiPSOpenSize {nside} {
    set mb [expr {12.0*$nside*$nside*4/1024/1024}]
    if {$mb < 10} {
	return "[format %.1f $mb] MB"
    }
    return "[format %.0f $mb] MB"
}

# One line about an order: "Order 3: nside 512, all-sky image, 12 MB"
proc HiPSOpenOrderLabel {oo} {
    global hipsopen

    set kk [dict get $oo order]
    set nside [dict get $oo nside]
    set ll "[msgcat::mc {Order}] $kk"
    switch -- [dict get $oo source] {
	quick {
	    return [msgcat::mc {quick look: the survey's all-sky image}]
	}
	remote {
	    set mb [expr {[dict get $oo bytes]/1048576.0}]
	    set fetch [expr {$mb < 10 ? [format %.1f $mb] : [format %.0f $mb]}]
	    set ll "$ll: NSIDE $nside, ~[dict get $oo tiles] [msgcat::mc {tiles}], ~$fetch MB [msgcat::mc {to fetch}]"
	    if {[dict get $oo toobig]} {
		append ll " ([msgcat::mc {too much}])"
	    } elseif {$nside > $hipsopen(nside,max)} {
		append ll " ([msgcat::mc {too large}])"
	    }
	    return $ll
	}
	{} {
	    if {[dict get $oo allskybad]} {
		return "$ll: [msgcat::mc {Allsky unreadable, no tiles}]"
	    }
	    return "$ll: [msgcat::mc {no tiles}]"
	}
	allsky {set src [msgcat::mc {Allsky}]}
	reduced {set src [msgcat::mc {reduced Allsky}]}
	tiles {
	    if {[dict get $oo tiles] < 0} {
		set src [msgcat::mc {tiles}]
	    } else {
		set src "[dict get $oo tiles]/[dict get $oo total] [msgcat::mc {tiles}]"
	    }
	}
    }
    set ll "$ll: NSIDE $nside, $src, [HiPSOpenSize $nside]"
    if {[dict get $oo allskybad]} {
	append ll ", [msgcat::mc {Allsky unreadable}]"
    }
    if {$nside > $hipsopen(nside,max)} {
	append ll " ([msgcat::mc {too large}])"
    }
    return $ll
}

# The dialog. Returns the name to load (dir plus options), or {} on
# cancel or error.
proc HiPSOpenParamsDialog {dir {url {}}} {
    global hipsopen
    global hpxed

    # a remote HiPS: dir is its cache (properties fetched), url its name
    set name [expr {$url != {} ? $url : $dir}]

    if {[catch {HiPSReadProperties $dir} props]} {
	Error "[msgcat::mc {Unable to load}] HiPS $dir: [msgcat::mc {no readable properties file}]"
	return {}
    }
    set formats [HiPSProp $props hips_tile_format fits]
    # the reader's choice of tiles, or why it can't read any
    if {[catch {hipsinfo format $dir} ext]} {
	Error "[msgcat::mc {Unable to load}] HiPS $name: $ext"
	return {}
    }
    set scan [HiPSOpenScan $dir $url $props $ext]
    if {$scan == {}} {
	Error "[msgcat::mc {Unable to load}] HiPS $dir: [msgcat::mc {no order has tiles or a readable Allsky}] ($ext)"
	return {}
    }

    set w {.hipsopen}

    array unset hpxed
    set hpxed(ok) 0
    set hpxed(whpx) {}
    set hpxed(dir) $dir
    set hpxed(url) $url
    set hpxed(props) $props
    # the tiles read: the automatic choice, unless another is picked
    set hpxed(ext) $ext
    set hpxed(defext) $ext
    set hpxed(scan) $scan
    set hpxed(scanext) $ext
    HiPSOpenScanOrder
    set hpxed(proj) $hipsopen(proj)
    if {[HPXOpenProjInfo $hpxed(proj)] == {}} {
	set hpxed(proj) hpx
    }
    foreach key {lon0 lat0 fov} {
	set hpxed($key) {}
    }
    # the survey's initial view, in its own frame (the reader's)
    set hpxed(view) [dict create lon {} lat {} fov {}]
    if {![catch {hipsinfo describe $dir} dd]} {
	set hpxed(view) [dict filter $dd key lon lat fov]
    }

    DialogCreate $w [msgcat::mc {Open HiPS}] hpxed(ok)

    # Survey
    set f [ttk::frame $w.file]
    set title [HiPSProp $props obs_title [file tail $name]]
    ttk::label $f.name -text $title -font TkHeadingFont
    ttk::label $f.dir -text $name
    set desc {}
    lappend desc [HiPSProp $props hips_frame equatorial]
    set omin [HiPSProp $props hips_order_min 0]
    lappend desc "[msgcat::mc {orders}] $omin-[HiPSProp $props hips_order ?]"
    lappend desc "[msgcat::mc {tile}] [HiPSProp $props hips_tile_width 512]"
    lappend desc $formats
    ttk::label $f.desc -text [join $desc {, }]
    grid $f.name -padx 2 -pady 2 -sticky w
    grid $f.dir -padx 2 -pady 0 -sticky w
    grid $f.desc -padx 2 -pady 2 -sticky w
    set view {}
    if {[HiPSProp $props hips_initial_ra] != {}} {
	lappend view "RA [HiPSProp $props hips_initial_ra] Dec [HiPSProp $props hips_initial_dec] (ICRS)"
    }
    if {[dict get $hpxed(view) fov] != {}} {
	lappend view "[msgcat::mc {fov}] [HiPSOpenFmt [dict get $hpxed(view) fov]]"
    }
    set cut [HiPSProp $props hips_pixel_cut]
    if {$view != {}} {
	ttk::label $f.view -text "[msgcat::mc {Initial view}]: [join $view {, }]"
	grid $f.view -padx 2 -pady 0 -sticky w
    }
    if {$cut != {}} {
	set hpxed(cut) "[msgcat::mc {Suggested scale limits}]: $cut"
	ttk::label $f.cut -textvariable hpxed(cut)
	grid $f.cut -padx 2 -pady 2 -sticky w
    }

    # Data: the tiles (when there is a choice), and the order
    set f [ttk::labelframe $w.data -text [msgcat::mc {Data}]]
    set hpxed(wdata) $f
    set exts {}
    foreach ee {fits png jpg} {
	if {![catch {hipsinfo format "$dir\[format=$ee\]"}]} {
	    lappend exts $ee
	}
    }
    ttk::label $f.ttiles -text [msgcat::mc {Tiles}]
    ttk::menubutton $f.tiles -textvariable hpxed(extlabel) -menu $f.tiles.m
    ThemeMenu $f.tiles.m
    foreach ee $exts {
	$f.tiles.m add radiobutton -label [HiPSOpenExtLabel $ee] \
	    -variable hpxed(ext) -value $ee -command HiPSOpenExtChanged
    }
    ttk::label $f.reading -textvariable hpxed(reading)
    if {[llength $exts] > 1} {
	grid $f.ttiles $f.tiles -padx 2 -pady 2 -sticky w
    }
    ttk::label $f.torder -text [msgcat::mc {Order}]
    ttk::menubutton $f.order -textvariable hpxed(orderlabel) -menu $f.order.m
    ThemeMenu $f.order.m
    grid $f.torder $f.order -padx 2 -pady 2 -sticky w
    grid $f.reading - -padx 2 -pady 2 -sticky w
    HiPSOpenOrderMenu

    # Projection
    HPXOpenProjFrame [ttk::labelframe $w.proj -text [msgcat::mc {Projection}]] \
	HiPSOpenProjChanged

    # Buttons
    set f [ttk::frame $w.buttons]
    ttk::button $f.ok -text [msgcat::mc {OK}] -command HiPSOpenOK \
	-default active
    ttk::button $f.cancel -text [msgcat::mc {Cancel}] \
	-command {set hpxed(ok) 0}
    pack $f.ok $f.cancel -side left -expand true -padx 2 -pady 4

    bind $w <Return> HiPSOpenOK

    # Fini
    ttk::separator $w.sep -orient horizontal
    pack $w.buttons $w.sep -side bottom -fill x
    pack $w.file -side top -fill x -padx 2 -pady 2
    pack $w.data $w.proj -side top -fill x -padx 4 -pady 2

    HiPSOpenOrderChanged
    set hpxed(oldproj) {}
    HiPSOpenProjChanged

    DialogWait $w hpxed(ok)
    destroy $w

    set fn {}
    if {$hpxed(ok)} {
	set vals [dict create layout equatorial quad 1]
	foreach key {proj lon0 lat0 fov} {
	    dict set vals $key [string trim $hpxed($key)]
	}
	# remember for the next HiPS
	set hipsopen(proj) $hpxed(proj)
	set opts {}
	if {$hpxed(order) != {}} {
	    lappend opts "norder=$hpxed(order)"
	}
	if {$hpxed(ext) != $hpxed(defext)} {
	    lappend opts "format=[expr {$hpxed(ext) == {jpg} ? {jpeg} : $hpxed(ext)}]"
	}
	set opts [concat $opts [HiPSOpenProjOptions $vals]]
	set fn $name
	if {$opts != {}} {
	    append fn "\[[join $opts ,]\]"
	}
    }
    array unset hpxed
    return $fn
}

# The orders the dialog offers for tiles ext: a dict of orders, auto
# (the automatic choice, {} if none), usable (the orders norder=K can
# load) and smallest; {} if nothing can be loaded
proc HiPSOpenScan {dir url props ext} {
    global hipsopen

    set width [HiPSProp $props hips_tile_width 512]
    if {![string is integer -strict $width] || $width < 1} {
	set width 512
    }
    set maxorder [HiPSProp $props hips_order 29]
    if {![string is integer -strict $maxorder]} {
	set maxorder 29
    }
    if {$url == {}} {
	set orders [HiPSOpenOrders $dir $width $ext [HiPSSliceSuffix $props {}]]
	# the reader's own choice without norder=
	set auto {}
	if {![catch {hipsinfo describe "$dir\[format=$ext\]"} dd] &&
	    [dict get $dd order] >= 0} {
	    foreach oo $orders {
		if {[dict get $oo order] == [dict get $dd order]} {
		    set auto $oo
		    dict set auto nside [dict get $dd nside]
		    dict set auto source [dict get $dd source]
		}
	    }
	}
    } else {
	set orders [HiPSOpenRemoteOrders $props $width $ext $maxorder]
	# without norder=, the quick look (hipsnet.tcl)
	set auto [dict create order {} nside 0 source quick allskybad 0]
    }

    # the orders that can be loaded with norder=K, and the smallest
    set usable {}
    set smallest {}
    foreach oo $orders {
	set nside [dict get $oo nside]
	if {$nside > 0 && $nside <= $hipsopen(nside,max) && \
		[dict get $oo order] <= $maxorder &&
	    !([dict exists $oo toobig] && [dict get $oo toobig])} {
	    lappend usable [dict get $oo order]
	    if {$smallest == {} || $nside < [dict get $smallest nside]} {
		set smallest $oo
	    }
	}
    }
    if {$auto == {} && $smallest == {}} {
	return {}
    }
    return [dict create orders $orders auto $auto usable $usable \
		smallest $smallest maxorder $maxorder]
}

# the order the dialog starts at: automatic, else the smallest map
proc HiPSOpenScanOrder {} {
    global hpxed

    if {[dict get $hpxed(scan) auto] != {}} {
	set hpxed(order) {}
    } else {
	set hpxed(order) [dict get [dict get $hpxed(scan) smallest] order]
    }
}

proc HiPSOpenExtLabel {ext} {
    switch -- $ext {
	fits {return [msgcat::mc {FITS (data values)}]}
	png {return [msgcat::mc {PNG (display values 0-255)}]}
	jpg {return [msgcat::mc {JPEG (display values 0-255)}]}
    }
}

# (re)fill the order menu, and the lines that depend on the tiles read
proc HiPSOpenOrderMenu {} {
    global hpxed
    global hipsopen

    set f $hpxed(wdata)
    set ext $hpxed(ext)
    set hpxed(extlabel) [HiPSOpenExtLabel $ext]
    set colour [HiPSIsColour \
	"$hpxed(dir)\[format=[expr {$ext == {jpg} ? {jpeg} : $ext}]\]"]
    if {$ext == {fits}} {
	set hpxed(reading) {}
    } elseif {$colour} {
	set hpxed(reading) "[msgcat::mc {Reading}] $ext: [msgcat::mc {colour, into an RGB frame}]"
    } else {
	set hpxed(reading) "[msgcat::mc {Reading}] $ext: [msgcat::mc {display values 0-255}]"
    }
    # the suggested limits are physical values, not png/jpg levels
    if {[winfo exists $hpxed(wdata)] && [info exists hpxed(cut)]} {
	set lab [winfo parent $f].file.cut
	if {[winfo exists $lab]} {
	    if {$ext == {fits}} {
		grid $lab
	    } else {
		grid remove $lab
	    }
	}
    }

    set auto [dict get $hpxed(scan) auto]
    set usable [dict get $hpxed(scan) usable]
    set maxorder [dict get $hpxed(scan) maxorder]
    set hpxed(orders) [dict get $hpxed(scan) orders]

    $f.order.m delete 0 end
    if {$auto != {}} {
	set hpxed(autolabel) "[msgcat::mc {Automatic}] ([HiPSOpenOrderLabel $auto])"
	set state normal
    } else {
	set hpxed(autolabel) "[msgcat::mc {Automatic}] ([msgcat::mc {nothing up to NSIDE}] $hipsopen(nside,auto))"
	set state disabled
    }
    $f.order.m add radiobutton -label $hpxed(autolabel) \
	-variable hpxed(order) -value {} -command HiPSOpenOrderChanged \
	-state $state
    $f.order.m add separator
    foreach oo $hpxed(orders) {
	set label [HiPSOpenOrderLabel $oo]
	set state normal
	if {[lsearch -exact $usable [dict get $oo order]] < 0} {
	    set state disabled
	}
	if {[dict get $oo order] > $maxorder} {
	    append label " ([msgcat::mc {deeper than hips_order}])"
	}
	$f.order.m add radiobutton -label $label \
	    -variable hpxed(order) -value [dict get $oo order] \
	    -command HiPSOpenOrderChanged -state $state
    }
    HiPSOpenOrderChanged
}

# another kind of tiles: their orders (a local HiPS may have different
# ones of each)
proc HiPSOpenExtChanged {} {
    global hpxed

    set scan [HiPSOpenScan $hpxed(dir) $hpxed(url) $hpxed(props) $hpxed(ext)]
    if {$scan == {}} {
	Error "[msgcat::mc {no order has tiles or a readable Allsky}] ($hpxed(ext))"
	set hpxed(ext) $hpxed(scanext)
	return
    }
    set hpxed(scan) $scan
    set hpxed(scanext) $hpxed(ext)
    HiPSOpenScanOrder
    HiPSOpenOrderMenu
}

proc HiPSOpenOrderChanged {} {
    global hpxed

    if {$hpxed(order) == {}} {
	set hpxed(orderlabel) $hpxed(autolabel)
	return
    }
    foreach oo $hpxed(orders) {
	if {[dict get $oo order] == $hpxed(order)} {
	    set hpxed(orderlabel) [HiPSOpenOrderLabel $oo]
	}
    }
}

proc HiPSOpenOK {} {
    global hpxed

    set vals {}
    foreach key {proj lon0 lat0 fov} {
	dict set vals $key $hpxed($key)
    }
    set err [HPXOpenCheck $vals]
    if {$err != {}} {
	Error $err
	return
    }
    set hpxed(ok) 1
}
