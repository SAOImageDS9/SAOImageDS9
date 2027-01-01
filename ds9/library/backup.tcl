#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc BackupDialog {} {
    set fn [SaveFileDialog backupfbox]
    if {[string length $fn] != 0} {
	Backup $fn
    }
}

proc Backup {fn} {
    global ds9
    global current

    # really need this for geometrey
    RealizeDS9

    set ch {}
    set dir {}
    if {![BackupPreamble $fn ch dir]} {
	return
    }

    # EditText Dialogs
    EditTextUpdateVar

    # Panner
    PannerBackup $ch

    # Colorbar
    ColorbarBackup $ch $dir

    # Illustrate
    IllustrateBackup $ch $dir

    # Frames
    foreach ff $ds9(frames) {
	if {![$ff has iis]} {
	    BackupFrame $ch $ff $dir
	}
    }
    puts $ch "set ds9(seq) $ds9(seq)"

    # Geometry
    BackupGUI $ch

    # User Plots
    PlotBackupAll $ch $dir

    # Prisms
    PrismBackup $ch $dir

    # all done
    close $ch
}

proc BackupPreamble {fn chname dirname} {
    upvar $chname ch
    upvar $dirname dir

    global ds9

    # script, always overwrite if present
    if {[catch {set ch [open $fn w]}]} {
	Error [msgcat::mc {An error has occurred during backup}]
	return 0
    }

    # aux directory, create if needed
    set dir "${fn}.dir"
    if {[file exists $dir]} {
	if {![file isdirectory $dir]} {
	    Error [msgcat::mc {An error has occurred during backup}]
	    return 0
	}
    } else {
	if {[catch {file mkdir $dir}]} {
	    Error [msgcat::mc {An error has occurred during backup}]
	    return 0
	}
    }

    # check for newer backup version
    puts $ch "global ds9"
    puts $ch "set vv [lindex $ds9(version) 0]"

    puts $ch "\# this is a check for to ensure a match between the"
    puts $ch "\# current ds9 version matches the prefs version"
    puts $ch "switch -- \[package vcompare \$vv \[lindex \$ds9(version)\ 0\]\] {"
    puts $ch "  -1 {"
    puts $ch "    if {\[tk_messageBox -type yesno -icon question -message \[msgcat::mc {The backup file was created with an older version of DS9 and may not restore properly. Do you wish to continue anyway?}\]\] == {no}} {"
    puts $ch "      return"
    puts $ch "    }"
    puts $ch "  }"
    puts $ch "  0 {}"
    puts $ch "  1 {"
    puts $ch "    tk_messageBox -type ok -icon warning -message \[msgcat::mc {The backup file was created with a newer version of DS9 and cannot be restored.}\]"
    puts $ch "    return"
    puts $ch "  }"
    puts $ch "}"

    # and file find proc
    puts $ch "proc BackupFindFile {varname} {"
    puts $ch "  upvar \$varname var"
    puts $ch ""
    puts $ch "  set id \[string first \"\\\[\" \$var(file,name)\]"
    puts $ch "  if {\$id > 0} {"
    puts $ch "    set fn \[string range \$var(file,name) 0 \[expr \$id-1\]\]"
    puts $ch "    set ext \[string range \$var(file,name) \$id end\]"
    puts $ch "  } else {"
    puts $ch "    set fn \$var(file,name)"
    puts $ch "    set ext {}"
    puts $ch "  }"
    puts $ch ""
    puts $ch "  if {!\[file exists \$fn\]} {"
    puts $ch "    Error \"\[msgcat::mc {Unable to load}\] \$fn\""
    puts $ch "    global fitsfbox"
    puts $ch "    set fn \[OpenFileDialog fitsfbox\]"
    puts $ch "    if {\$fn == {}} {"
    puts $ch "      Error \[msgcat::mc {An error has occurred during restore}\]"
    puts $ch "      return 0"
    puts $ch "    }"
    puts $ch "    if {!\[file exists \$fn\]} {"
    puts $ch "      Error \[msgcat::mc {An error has occurred during restore}\]"
    puts $ch "      return 0"
    puts $ch "    }"
    puts $ch "    set var(file,name) \"\$fn\$ext\""
    puts $ch "  }"
    puts $ch ""
    puts $ch "  return 1"
    puts $ch "}"

    return 1
}

proc RestoreDialog {} {
    set fn [OpenFileDialog backupfbox]
    if {[string length $fn] != 0} {
	Restore $fn
    }
}

proc Restore {fn} {
    global ds9
    global pds9
    global current
    global bookmarks

    if {[string length $fn] == 0} {
	return
    }

    # clear all frames
    DeleteAllFrames

    # kill all image server dialogs
    foreach dlg [list dtwomass dsao deso dstsci dvla dnvss dskyview dvlss] {
	global $dlg
	if {[array exists $dlg]} {
	    ARDestroy $dlg
	}
    }

    # kill all simple text dialogs
    global istxt
    foreach varname $istxt(dialogs) {
	SimpleTextDestroy $varname
    }

    # kill all edit text dialogs
    global iedittxt
    foreach varname $iedittxt(dialogs) {
	EditTextDestroy $varname
    }

    # kill all cats
    global icat
    foreach varname $icat(cats) {
	CATDestroy $varname
    }

    # kill all plots
    global iap
    foreach varname $iap(plots) {
	PlotDestroy $varname
    }

    set dir [file dirname $fn]
    set ffn [lindex [file split $fn] end]
    set cd [pwd]
    cd $dir

    # fix a problem with 6.1.2
    global prefs
    set rr $prefs(version)

    # ok, this is a major kludge to fix a major booboo.
    # Beta versions generated backup save sets with vv set to
    # something like '7.4b7'. We need to remove the 'b7' part.
    set src {}
    if {![catch {set ch [open "$ffn" r]}]} {
	set src [read $ch]
	close $ch
    } else {
	Error [msgcat::mc {An error has occurred during restore}]
	return
    }

    set aa [string first {set vv } $src]
    set bb [string first {# this is} $src]
    if {$aa != -1 && $bb != -1 && $aa < $bb} {
	set bb [expr $bb -2]
	set ver [string range $src $aa $bb]
	set ll [string first {b} $ver]
	if {$ll != -1} {
	    set ll [expr $ll -1]
	    set src [string replace $src $aa $bb [string range $ver 0 $ll]]
	}
    } else {
	Error [msgcat::mc {An error has occurred during restore}]
	return
    }

    set colorbarHasPosition [regexp {colorbar\(position\)} $src]
    set colorbarHasFrameProps [regexp {ColorbarFrameRestore} $src]
    regsub -all {colorbar configure -orientation horizontal} $src \
	{colorbar configure -orientation 0} src
    regsub -all {colorbar configure -orientation vertical} $src \
	{colorbar configure -orientation 1} src
    set cc [string first {set colorbar(} $src]
    set gg [string first {global colorbar} $src]
    if {$cc != -1 && ($gg == -1 || $cc < $gg)} {
	set src "[string range $src 0 [expr {$cc-1}]]global colorbar\n[string range $src $cc end]"
    }

    # and load the world
    if {[catch {eval $src}]} {
	global debug
	if {$debug(tcl,restore)} {
	    global errorInfo
	    puts stderr "$errorInfo"
	}
	Error [msgcat::mc {An error has occurred during restore}]
	return
    }

    # historical note, vv contains version number of save set originator
    if {![info exists vv]} {
	set vv [lindex $ds9(version) 0]
    }

    # fix 6.1.2
    if {$vv == {6.1.2}} {
	set prefs(version) $rr
    }

    # fix any prefs
    FixPrefs $vv

    # for old backup sets with one colorbar,
    #   make sure each colorbar has the correct info from its frame
    if {[PrefsVersionCompare $vv 8.3] <= 0} {
      foreach ff $ds9(frames) {
	set cb ${ff}cb
	$cb colorbar [$ff get colorbar]
	set current(colorbar) ${current(frame)}cb
      }
    }

    ColorbarBackupRestore $colorbarHasPosition $colorbarHasFrameProps

    # reset standard dialog
    switch $ds9(wm) {
	x11 {set pds9(dialog) motif}
	aqua -
	win32 {set pds9(dialog) native}
    }

    # return to start dir
    cd $cd

    # and update it
    PrefsBaseColor
    LayoutView
    UpdateActiveFrames
    ChangeMode
    UpdateDS9
}

proc BackupFrame {ch which dir} {
    set fdir [file join $dir $which]
    set rdir "./[lindex [file split $dir] end]/$which"

    # create dir if needed
    if {![file isdirectory $fdir]} {
	if {[catch {file mkdir $fdir}]} {
	    Error [msgcat::mc {An error has occurred during backup}]
	    return
	}
    }

    # frame
    set type [$which get type]
    puts $ch "CreateNameNumberFrame $which $type"
    switch -- $type {
	base {BackupFrameLoad $ch $which $fdir $rdir {}}
	rgb {
	    set rr [$which get rgb channel]
	    foreach cc {{} red green blue} {
		BackupFrameLoad $ch $which $fdir $rdir $cc
	    }
	    $which rgb channel $rr

	    puts $ch "RGBDialog"
	}
	hsv {
	    set rr [$which get hsv channel]
	    foreach cc {{} hue saturation value} {
		BackupFrameLoad $ch $which $fdir $rdir $cc
	    }
	    $which hsv channel $rr

	    puts $ch "HSVDialog"
	}
	hls {
	    set rr [$which get hls channel]
	    foreach cc {{} hue lightness saturation} {
		BackupFrameLoad $ch $which $fdir $rdir $cc
	    }
	    $which hls channel $rr

	    puts $ch "HLSDialog"
	}
	multicolor {
	    BackupFrameLoadMultiColor $ch $which $fdir $rdir
	    puts $ch "MultiColorDialog"
	}
	3d {
	    BackupFrameLoad $ch $which $fdir $rdir {}
	    puts $ch "3DDialog"
	}
    }

    MagnifierFrameBackup $ch $which
    ColorbarFrameBackup $ch $which

    DS9Backup $ch $which
    CubeBackup $ch $which
    RGBBackup $ch $which
    MultiColorBackup $ch $which
    HSVBackup $ch $which
    HLSBackup $ch $which
    BinBackup $ch $which
    ScaleBackup $ch $which
    # Block need to be before WCS and Crop
    BlockBackup $ch $which
    # WCS nees to be before Pan/Zoom
    WCSBackup $ch $which $fdir $rdir

    # ok, at this point, we must realize the frame, so that all matrices
    # are valid for pan/zoom/crosshair/markers etc
    puts $ch "update"

    PanZoomBackup $ch $which
    CropBackup $ch $which
    # must be after Pan and Block
    3DBackup $ch $which
    MarkerBackup $ch $which $fdir $rdir
    CrosshairBackup $ch $which
    CentroidBackup $ch $which
    MaskBackup $ch $which
    SmoothBackup $ch $which
    ContourBackup $ch $which $fdir $rdir
    GridBackup $ch $which
    CATBackup $ch $which $fdir $rdir
    BookmarksBackup $ch $which
}

proc BackupFrameLoadMultiColor {ch which fdir rdir} {
    set sav [$which get layer layerno]
    set cnt [$which get layer count]

    for {set ii 1} {$ii<=$cnt} {incr ii} {
	if {$ii > 1} {
	    puts $ch "$which layer create"
	}

	puts $ch "$which layer layerno $ii"
	$which layer layerno $ii

	set varname ${which}l${ii}
	global $varname
	if {[info exists $varname]} {
	    BackupFrameLoadParam $varname $ch $which $fdir $rdir $ii
	}

	set color [$which get layer color $ii]
	set blend [$which get layer blend $ii]
	set trans [$which get layer transparency $ii]
	set view [$which get layer view $ii]

	puts $ch "$which layer color \{$color\}"
	puts $ch "$which layer blend $blend"
	puts $ch "$which layer transparency $trans"
	if {$view} {
	    puts $ch "$which layer view yes"
	} else {
	    puts $ch "$which layer view no"
	}
    }

    $which layer layerno $sav
    puts $ch "$which layer layerno $sav"
}

proc BackupFrameLoad {ch which fdir rdir channel} {
    set base $which$channel

    set varname $base
    global $varname
    BackupFrameLoadParam $varname $ch $which $fdir $rdir $channel

    # every slice/tile record, in load order (ProcessLoadSaveParams
    # numbers them 2, 3, ... with no gaps)
    for {set ii 2} {1} {incr ii} {
	set varname "$base.$ii"
	global $varname
	if {[info exists $varname]} {
	    BackupFrameLoadParam $varname $ch $which $fdir $rdir $channel
	} else {
	    break
	}
    }
    set cnt [$which get mask count]
    for {set ii 1} {$ii<=$cnt} {incr ii} {
	set varname "$base.m${ii}"
	global $varname
	if {[info exists $varname]} {
	    BackupFrameLoadParam $varname $ch $which $fdir $rdir {}
	    BackupMaskProps $ch $which $ii
	} else {
	    break
	}
    }
}

# a load record's mark; records saved before logicaland have no bits
proc BackupMaskMark {varname} {
    upvar $varname param

    if {![info exists param(mask,bits)]} {
	return $param(mask,mark)
    }
    return [MaskMarkArgs $param(mask,mark) $param(mask,bits)]
}

# A mask reloads with the properties it was loaded with (the defaults
# BackupFrameLoadParam sets first); bring it up to date with any change
# made since, and its view. Guarded, so a mask that fails to reload
# doesn't stop the rest of the restore.
proc BackupMaskProps {ch which nn} {
    set view [expr {[$which get mask view $nn] ? {yes} : {no}}]
    puts $ch "if \{\[$which get mask count\] >= $nn\} \{"
    puts $ch "    $which mask $nn color [$which get mask color $nn]"
    puts $ch "    $which mask $nn mark [$which get mask mark $nn]"
    puts $ch "    $which mask $nn range [$which get mask range $nn]"
    puts $ch "    $which mask $nn view $view"
    puts $ch "\}"
}

proc BackupFrameLoadParam {varname ch which fdir rdir channel} {
    global $varname

    if {![info exists $varname]} {
	return
    }

    array set param [array get $varname]

    set type [$which get type]
    switch $type {
	base {}
	rgb {
	    switch $param(file,mode) {
		{rgb image} -
		{rgb cube} {}
		{} {
		    $which rgb channel $channel
		    puts $ch "$which rgb channel $channel"
		}
	    }
	}
	hls {
	    switch $param(file,mode) {
		{hls image} -
		{hls cube} {}
		{} {
		    $which hls channel $channel
		    puts $ch "$which hls channel $channel"
		}
	    }
	}
	hsv {
	    switch $param(file,mode) {
		{hsv image} -
		{hsv cube} {}
		{} {
		    $which hsv channel $channel
		    puts $ch "$which hsv channel $channel"
		}
	    }
	}
	multicolor {
	    if {$channel != {}} {
		$which layer layerno $channel
		puts $ch "$which layer layerno $channel"
	    }
	}
	3d {}
    }

    # Native ASDF frames (ds9/library/asdf.tcl) record their source file
    # and in-file array path in loadParam. Reload from that rather than
    # from the FITS conversion below: the conversion preserves the pixels
    # but silently loses the GWCS, which has no FITS-card form, and the
    # YAML tree the header viewer shows. Reloading also restores both
    # exactly, since the ASDF file is the original source of truth.
    if {[info exists param(asdf,file)]} {
	if {[BackupAsdfFile param $fdir $rdir]} {
	    # mask settings must precede the load, same as the ProcessLoad
	    # path below - AsdfLoadArray consumes them via ProcessLoad
	    switch $param(load,layer) {
		mask {
		    puts $ch "MaskDialog"
		    puts $ch "$which mask color $param(mask,color)"
		    puts $ch "$which mask mark [BackupMaskMark param]"
		    puts $ch "$which mask range $param(mask,low) $param(mask,high)"
		}
	    }
	    # a WCS mosaic tile is restored as one, appended to the tiles
	    # restored before it (BackupFrameLoad walks them in order)
	    puts $ch [list LoadAsdfFile \
			  "$param(asdf,file):$param(asdf,path)" \
			  $param(load,layer) \
			  [BackupMosaicMode param]]
	    return
	}
	# source file is gone - fall through to the FITS conversion so the
	# pixels at least survive, minus the WCS and the tree
    }

    if {[info exists param(xisf,file)]} {
	if {[BackupXisfFile param $fdir $rdir]} {
	    switch $param(load,layer) {
		mask {
		    puts $ch "MaskDialog"
		    puts $ch "$which mask color $param(mask,color)"
		    puts $ch "$which mask mark [BackupMaskMark param]"
		    puts $ch "$which mask range $param(mask,low) $param(mask,high)"
		}
	    }
	    set spec $param(xisf,file)
	    if {$param(xisf,key) ne {}} {
		append spec ":$param(xisf,key)"
	    }
	    puts $ch [list LoadXisfFile $spec $param(load,layer) \
			  [BackupMosaicMode param]]
	    return
	}
	# source file is gone - fall through to the FITS conversion, which
	# keeps the pixels and the WCS cards
    }

    switch $param(load,type) {
	mmap -
	mmapincr -
	smmap -
	shared -
	sshared -
	alloc -
	allocgz {
	    if {![BackupFrameLoadMMap param $fdir $rdir]} {
		BackupFrameLoadAlloc $which param $fdir $rdir
	    } elseif {$param(file,type) == {tiff}} {
		# a native TIFF is read from file,fn: point it at the copy
		set param(file,fn) $param(file,name)
		# and reloaded through its importer, as a photo is below, so
		# its AVM tags are read again - WCSBackup only restores tile
		# 1's WCS, so a mosaic's other tiles would otherwise lose
		# theirs
		if {$param(load,layer) == {} && [lsearch {base 3d} $type] >= 0} {
		    puts $ch [list TIFFLoadNative $param(file,fn) \
				  $param(file,name) [BackupPhotoMode param] {}]
		    return
		}
	    }
	}
	channel -
	socket -
	socketgz -
	var {BackupFrameLoadAlloc $which param $fdir $rdir}
	photo {
	    set ok [BackupFrameLoadMMap param $fdir $rdir]
	    if {$ok && [lsearch {base 3d} $type] >= 0} {
		# Reload through the photo importer, not ProcessLoad alone,
		# so the file's AVM tags are read again: WCSBackup restores
		# only tile 1's WCS (as cards), so a mosaic's other tiles
		# would lose theirs, and the header's AVM tags were lost for
		# every tile. A WCS mosaic tile is restored as one.
		puts $ch [list ImportPhotoAlloc $param(file,name) \
			      $param(file,name) [BackupPhotoMode param]]
		return
	    } elseif {$ok} {
		puts $ch "global bcktmp"
		puts $ch "if {\[catch {image create photo -file $param(file,name)} bcktmp\]} {"
		puts $ch "Error \[msgcat::mc {An error has occurred during restore}\]"
		puts $ch "return"
		puts $ch "}"
	    } else {
		BackupFrameLoadAlloc $which param $fdir $rdir
	    }
	}
    }

    # a HiPS is a directory, referenced by name and never copied
    if {$param(load,type) == {hips}} {
	# a colour HiPS loads all three channels at once: restore it once
	if {[info exists param(hips,colour)] && $param(hips,colour) &&
	    $channel != {red}} {
	    return
	}
	set cov {}
	if {[info exists param(hips,coverage)]} {
	    set cov $param(hips,coverage)
	}
	puts $ch [list HiPSRestore $param(file,name) $cov]
	return
    }

    puts $ch "global loadParam"
    puts $ch "array set loadParam \[list [array get param]\]"

    switch $param(load,layer) {
	mask {
	    puts $ch "MaskDialog"
	    puts $ch "$which mask color $param(mask,color)"
	    puts $ch "$which mask mark [BackupMaskMark param]"
	    puts $ch "$which mask range $param(mask,low) $param(mask,high)"
	}
    }

    switch $param(load,type) {
	photo {
	    puts $ch "set loadParam(var,name) \$bcktmp"
	}
    }

    puts $ch "if \[BackupFindFile loadParam\] {"
    puts $ch "  ProcessLoad"
    puts $ch "}"

    switch $param(load,type) {
	photo {
	    puts $ch "image delete \$bcktmp"
	}
    }
}

# A saved load's WCS mosaic mode ({mosaic <sys>}), or {} for anything
# else - what the ASDF, XISF and photo loaders take as their mode.
proc BackupMosaicMode {varname} {
    upvar $varname param

    if {![info exists param(file,mode)]} {
	return {}
    }
    return [LoadMosaicMode $param(file,mode)]
}

# The same for the photo and TIFF importers, which also take `slice':
# a slice restored without it would replace the frame instead of adding
# to it.
proc BackupPhotoMode {varname} {
    upvar $varname param

    if {![info exists param(file,mode)]} {
	return {}
    }
    if {$param(file,mode) == {slice}} {
	return slice
    }
    return [LoadMosaicMode $param(file,mode)]
}

# Puts a frame's source ASDF file into the backup and rewrites
# param(asdf,file) to however the restore script should name it.
# Deliberately mirrors BackupFrameLoadMMap below, including honoring
# pds9(backup): a backup is meant to be portable - written here, handed to
# a colleague, restored on their machine - so with that preference set the
# file itself is copied in rather than referenced by an absolute path that
# only exists on this machine. Returns 0 when the source is gone, so the
# caller can fall back to a FITS conversion.
proc BackupAsdfFile {varname fdir rdir} {
    upvar $varname param
    return [BackupSourceFile param asdf,file $fdir $rdir]
}

# The same for a native XISF frame (ds9/library/xisf.tcl): reload the image
# from the XISF file rather than keep a FITS conversion. The conversion
# would in fact keep everything that matters - FitsXisf's header carries
# the WCS as ordinary cards - but the file is still the source of truth,
# and reloading it keeps the header viewer's XML too.
proc BackupXisfFile {varname fdir rdir} {
    upvar $varname param
    return [BackupSourceFile param xisf,file $fdir $rdir]
}

# Shared by the two above: `key' names the param element holding the
# source file, which is rewritten to however the restore script should
# name it.
proc BackupSourceFile {varname key fdir rdir} {
    upvar $varname param

    global pds9

    set fn $param($key)
    if {![file exists $fn]} {
	return 0
    }

    if {$pds9(backup)} {
	# look for sym links
	switch [file type $fn] {
	    file {}
	    link {set fn [file join [file dirname $fn] [file readlink $fn]]}
	    default {
		return 0
	    }
	}

	set src [lindex [file split $fn] end]
	if {![file exists [file join $fdir $src]]} {
	    if {[catch {file copy $fn $fdir}]} {
		return 0
	    }
	}
	set param($key) "$rdir/$src"
    }

    return 1
}

proc BackupFrameLoadMMap {varname fdir rdir} {
    upvar $varname param

    global pds9

    set id [string first "\[" $param(file,name)]
    if {$id > 0} {
	set fn [string range $param(file,name) 0 [expr $id-1]]
	set ext [string range $param(file,name) $id end]
    } else {
	set fn $param(file,name)
	set ext {}
    }

    if {![file exists $fn]} {
	return 0
    }

    # special case, we use 'stdin' for input from stdin, ignore
    if {$fn == {stdin}} {
	return 0
    }

    if {$pds9(backup)} {
	# look for sym links
	switch [file type $fn] {
	    file {}
	    link {set fn [file join [file dirname $fn] [file readlink $fn]]}
	    default {
		return 0
	    }
	}

	set src [lindex [file split $fn] end]
	if {![file exists [file join $fdir $src]]} {
	    if {[catch {file copy $fn $fdir}]} {
		return 0
	    }
	}
	set param(file,name) "$rdir/[lindex [file split $fn] end]$ext"
    } else {
	if {[file pathtype $param(file,name)] == {relative}} {
	    set param(file,name) [file join [pwd] $param(file,name)]
	}
    }

    # special case: mmap to allocgz via ConvertFitsFile/ConvertArrayFile
    if {[info exists param(file,fn)]} {
	set param(file,fn) $param(file,name)
    }
    return 1
}

proc BackupFrameLoadAlloc {which varname fdir rdir} {
    upvar $varname param

    set ff [$which get fits file name root base]
    set id [string first "\[" $ff]
    if {$id > 0} {
	set fn [string range $ff 0 [expr $id-1]]
    } else {
	set fn $ff
    }

    if {$ff == {}} {
	set ff ds9.fits
	set fn ds9.fits
    }

    set ffn [file join $fdir $fn]
    switch $param(file,type) {
	fits {
	    switch $param(file,mode) {
		{} {
		    if {[$which has fits bin]} {
			$which save fits table file \"$ffn\"
		    } else {
			$which save fits image file \"$ffn\"
		    }
		}

		{rgb cube} {$which save fits rgb cube file \"$ffn\"}
		{rgb image} {$which save fits rgb image file \"$ffn\"}
		{ext cube} {$which save fits ext cube file \"$ffn\"}

		default {
		    if {[string range $param(file,mode) 0 5] == {mosaic}} {
			$which save fits mosaic image file "\{$ffn\}"
		    }
		}
	    }
	}
	array {
	    switch $param(file,mode) {
		{} {$which save fits image file \"$ffn\"}
		{rgb cube} {$which save fits rgb cube file \"$ffn\"}
	    }
	}
	nrrd {$which save fits image file \"$ffn\"}
	xisf {
	    # Only reached when the XISF file is gone (BackupFrameLoad
	    # tries BackupXisfFile first). FitsXisf's header carries the
	    # WCS as cards, so this keeps both pixels and WCS.
	    $which save fits image file \"$ffn\"
	}
	asdf {
	    # Only reached when the ASDF file itself is gone -
	    # BackupFrameLoad tries BackupAsdfFile first and returns on
	    # success. The pixels are then all there is left to keep, so
	    # write them as FITS like every other branch here; the WCS and
	    # the YAML tree are lost with the file, which is exactly why
	    # reloading from the file is preferred whenever it still exists.
	    $which save fits image file \"$ffn\"
	}
	tiff -
	photo {
	    # a TIFF whose source is gone (stdin, XPA data) as a photo: an
	    # RGB frame keeps its three channels as an RGB cube
	    switch -- [$which get type] {
		base -
		3d {$which save fits image file \"$ffn\"}
		rgb {
		    $which save fits rgb cube file \"$ffn\"
		    set param(file,mode) {rgb cube}
		}
		hsv {}
		hls {}
	    }
	}
    }

    set param(load,type) mmapincr
    set param(file,type) fits
    # use $fn as we are not saving multiple extentions if present
    set param(file,name) "[file join $rdir $fn]"
}

proc BackupGUI {ch} {

    # Basic

    global ds9notes
    puts $ch "global ds9notes"
    puts $ch "set ds9notes \{$ds9notes\}"

    global pds9
    puts $ch "global pds9"
    puts $ch "array set pds9 \{ [array get pds9] \}"

    global current
    puts $ch "global current"
    puts $ch "array set current \{ [array get current] \}"
    global pcurrent
    puts $ch "global pcurrent"
    puts $ch "array set pcurrent \{ [array get pcurrent] \}"

    global view
    puts $ch "global view"
    puts $ch "array set view \{ [array get view] \}"
    global pview
    puts $ch "global pview"
    puts $ch "array set pview \{ [array get pview] \}"

    global canvas
    puts $ch "global canvas"
    puts $ch "array set canvas \{ [array get canvas] \}"

    global phttp
    puts $ch "global phttp"
    puts $ch "array set phttp \{ [array get phttp] \}"

    global pbuttons
    puts $ch "global pbuttons"
    puts $ch "array set pbuttons \{ [array get pbuttons] \}"

    global ppanner
    puts $ch "global ppanner"
    puts $ch "array set ppanner \{ [array get ppanner] \}"

    global pmagnifier
    puts $ch "global pmagnifier"
    puts $ch "array set pmagnifier \{ [array get pmagnifier] \}"

    global colorbar
    puts $ch "global colorbar"
    puts $ch "array set colorbar \{ [array get colorbar] \}"

    global saveimage
    puts $ch "global saveimage"
    puts $ch "array set saveimage \{ [array get saveimage] \}"

    # don't save prefs(version), keep the current, not the save set version
    # removed after 6.1.2
    # global prefs
    # puts $ch "global prefs"
    # puts $ch "array set prefs \{ [array get prefs] \}"

    global debug
    puts $ch "global debug"
    puts $ch "array set debug \{ [array get debug] \}"

    # File

    global movie
    puts $ch "global movie"
    puts $ch "array set movie \{ [array get movie] \}"

    global ps
    puts $ch "global ps"
    puts $ch "array set ps \{ [array get ps] \}"
    global pps
    puts $ch "global pps"
    puts $ch "array set pps \{ [array get pps] \}"

    # Frame

    global rgb
    puts $ch "global rgb"
    puts $ch "array set rgb \{ [array get rgb] \}"

    global multicolor
    puts $ch "global multicolor"
    puts $ch "array set multicolor \{ [array get multicolor] \}"

    global hsv
    puts $ch "global hsv"
    puts $ch "array set hsv \{ [array get hsv] \}"

    global hls
    puts $ch "global hls"
    puts $ch "array set hls \{ [array get hls] \}"

    global threed
    puts $ch "global threed"
    puts $ch "array set threed \{ [array get threed] \}"

    global blink
    puts $ch "global blink"
    puts $ch "array set blink \{ [array get blink] \}"
    global pblink
    puts $ch "global pblink"
    puts $ch "array set pblink \{ [array get pblink] \}"

    global fade
    puts $ch "global fade"
    puts $ch "array set fade \{ [array get fade] \}"
    global pfade
    puts $ch "global pfade"
    puts $ch "array set pfade \{ [array get pfade] \}"

    global reveal
    puts $ch "global reveal"
    puts $ch "array set reveal \{ [array get reveal] \}"
    global preveal
    puts $ch "global preveal"
    puts $ch "array set preveal \{ [array get preveal] \}"

    global tile
    puts $ch "global tile"
    puts $ch "array set tile \{ [array get tile] \}"
    global ptile
    puts $ch "global ptile"
    puts $ch "array set ptile \{ [array get ptile] \}"

    global crosshair
    puts $ch "global crosshair"
    puts $ch "array set crosshair \{ [array get crosshair] \}"

    global cube
    puts $ch "global cube"
    puts $ch "array set cube \{ [array get cube] \}"

    # Bin

    global bin
    puts $ch "global bin"
    puts $ch "array set bin \{ [array get bin] \}"
    global pbin
    puts $ch "global pbin"
    puts $ch "array set pbin \{ [array get pbin] \}"

    # Zoom

    global panzoom
    puts $ch "global panzoom"
    puts $ch "array set panzoom \{ [array get panzoom] \}"
    global ppanzoom
    puts $ch "global ppanzoom"
    puts $ch "array set ppanzoom \{ [array get ppanzoom] \}"

    # Crop

    global crop
    puts $ch "global crop"
    puts $ch "array set crop \{ [array get crop] \}"

    # Scale

    global scale
    puts $ch "global scale"
    puts $ch "array set scale \{ [array get scale] \}"
    global pscale
    puts $ch "global pscale"
    puts $ch "array set pscale \{ [array get pscale] \}"

    global minmax
    puts $ch "global minmax"
    puts $ch "array set minmax \{ [array get minmax] \}"
    global pminmax
    puts $ch "global pminmax"
    puts $ch "array set pminmax \{ [array get pminmax] \}"

    global zscale
    puts $ch "global zscale"
    puts $ch "array set zscale \{ [array get zscale] \}"
    global pzscale
    puts $ch "global pzscale"
    puts $ch "array set pzscale \{ [array get pzscale] \}"

    # Region

    global marker
    puts $ch "global marker"
    puts $ch "array set marker \{ [array get marker] \}"
    global pmarker
    puts $ch "global pmarker"
    puts $ch "array set pmarker \{ [array get pmarker] \}"

    global centroid
    puts $ch "global centroid"
    puts $ch "array set centroid \{ [array get centroid] \}"

    # WCS

    global wcs
    puts $ch "global wcs"
    puts $ch "array set wcs \{ [array get wcs] \}"
    global pwcs
    puts $ch "global pwcs"
    puts $ch "array set pwcs \{ [array get pwcs] \}"

    # Analysis

    global graph
    puts $ch "global graph"
    puts $ch "array set graph \{ [array get graph] \}"
    global pgraph
    puts $ch "global pgraph"
    puts $ch "array set pgraph \{ [array get pgraph] \}"

    global pcoord
    puts $ch "global pcoord"
    puts $ch "array set pcoord \{ [array get pcoord] \}"

    global pexamine
    puts $ch "global pexamine"
    puts $ch "array set pexamine \{ [array get pexamine] \}"

    global pixel
    puts $ch "global pixel"
    puts $ch "array set pixel \{ [array get pixel] \}"

    global mask
    puts $ch "global mask"
    puts $ch "array set mask \{ [array get mask] \}"
    global pmask
    puts $ch "global pmask"
    puts $ch "array set pmask \{ [array get pmask] \}"

    global contour
    puts $ch "global contour"
    puts $ch "array set contour \{ [array get contour] \}"
    global pcontour
    puts $ch "global pcontour"
    puts $ch "array set pcontour \{ [array get pcontour] \}"

    global grid
    puts $ch "global grid"
    puts $ch "array set grid \{ [array get grid] \}"
    global pgrid
    puts $ch "global pgrid"
    puts $ch "array set pgrid \{ [array get pgrid] \}"

    global block
    puts $ch "global block"
    puts $ch "array set block \{ [array get block] \}"
    global pblock
    puts $ch "global pblock"
    puts $ch "array set pblock \{ [array get pblock] \}"

    global smooth
    puts $ch "global smooth"
    puts $ch "array set smooth \{ [array get smooth] \}"
    global psmooth
    puts $ch "global psmooth"
    puts $ch "array set psmooth \{ [array get psmooth] \}"

    global pnres
    puts $ch "global pnres"
    puts $ch "array set pnres \{ [array get pnres] \}"

    global sao
    puts $ch "global sao"
    puts $ch "array set sao \{ [array get sao] \}"

    global eso
    puts $ch "global eso"
    puts $ch "array set eso \{ [array get eso] \}"

    global stsci
    puts $ch "global stsci"
    puts $ch "array set stsci \{ [array get stsci] \}"

    global twomass
    puts $ch "global twomass"
    puts $ch "array set twomass \{ [array get twomass] \}"

    global nvss
    puts $ch "global nvss"
    puts $ch "array set nvss \{ [array get nvss] \}"

    global vlss
    puts $ch "global vlss"
    puts $ch "array set vlss \{ [array get vlss] \}"

    global skyview
    puts $ch "global skyview"
    puts $ch "array set skyview \{ [array get skyview] \}"

    global cat
    puts $ch "global cat"
    puts $ch "array set cat \{ [array get cat] \}"
    global pcat
    puts $ch "global pcat"
    puts $ch "array set pcat \{ [array get pcat] \}"

    global vla
    puts $ch "global vla"
    puts $ch "array set vla \{ [array get vla] \}"

    global pvo
    puts $ch "global pvo"
    puts $ch "array set pvo \{ [array get pvo] \}"

    global pap
    puts $ch "global pap"
    puts $ch "array set pap \{ [array get pap] \}"

    global panalysis
    puts $ch "global panalysis"
    puts $ch "array set panalysis \{ [array get panalysis] \}"

    global active
    puts $ch "global active"
    puts $ch "array set active \{ [array get active] \}"

    # set window size
    global ds9
    puts $ch "global ds9"
    puts $ch "wm geometry $ds9(top) [winfo width $ds9(top)]x[winfo height $ds9(top)]"
}

proc ProcessBackupCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    backup::YY_FLUSH_BUFFER
    backup::yy_scan_string [lrange $var $i end]
    backup::yyparse
    incr i [expr $backup::yycnt-1]
}

proc ProcessRestoreCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    restore::YY_FLUSH_BUFFER
    restore::yy_scan_string [lrange $var $i end]
    restore::yyparse
    incr i [expr $restore::yycnt-1]
}


