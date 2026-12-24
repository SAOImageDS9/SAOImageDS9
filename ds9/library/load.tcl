#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc MultiLoad {{layer {}} {mode {}}} {
    global ds9
    global current

    global debug
    if {$debug(tcl,layout)} {
	puts stderr "MultiLoad"
    }

    if {$current(frame) != {}} {
	switch -- [$current(frame) get type] {
	    base -
	    3d {
		if {$layer != {} || $mode != {}} {
		    return
		}
		if {![$current(frame) has fits]} {
		    return
		}
		CreateFrame
	    }
	    rgb -
	    hsv -
	    hls {CreateFrame}
	}
    } else {
	CreateFrame
	return
    }

    # go into tile mode if more than one
    set cnt [llength $ds9(frames)]
    if {$cnt > 1 && $current(display) != "tile"} {
	set current(display) tile
	DisplayMode
    }
}

# only used by rgb frame
proc MultiLoadRGB {} {
    global ds9
    global current

    global debug
    if {$debug(tcl,layout)} {
	puts stderr "MultiLoadRGB"
    }

    if {$current(frame) != {}} {
	switch -- [$current(frame) get type] {
	    base -
	    hsv -
	    hls -
	    3d {CreateRGBFrame}
	    rgb {
		if {![$current(frame) has fits]} {
		    return
		}
		CreateRGBFrame
	    }
	}
    } else {
	CreateRGBFrame
	return
    }

    # go into tile mode if more than one
    set cnt [llength $ds9(frames)]
    if {$cnt > 1 && $current(display) != "tile"} {
	set current(display) tile
	DisplayMode
    }
}

# only used by hls frame
proc MultiLoadHLS {} {
    global ds9
    global current

    global debug
    if {$debug(tcl,layout)} {
	puts stderr "MultiLoadHLS"
    }

    if {$current(frame) != {}} {
	switch -- [$current(frame) get type] {
	    base -
	    rgb -
	    hsv -
	    3d {CreateHLSFrame}
	    hls {
		if {![$current(frame) has fits]} {
		    return
		}
		CreateHLSFrame
	    }
	}
    } else {
	CreateHLSFrame
	return
    }

    # go into tile mode if more than one
    set cnt [llength $ds9(frames)]
    if {$cnt > 1 && $current(display) != "tile"} {
	set current(display) tile
	DisplayMode
    }
}

# only used by hsv frame
proc MultiLoadHSV {} {
    global ds9
    global current

    global debug
    if {$debug(tcl,layout)} {
	puts stderr "MultiLoadHSV"
    }

    if {$current(frame) != {}} {
	switch -- [$current(frame) get type] {
	    base -
	    rgb -
	    hls -
	    3d {CreateHSVFrame}
	    hsv {
		if {![$current(frame) has fits]} {
		    return
		}
		CreateHSVFrame
	    }
	}
    } else {
	CreateHSVFrame
	return
    }

    # go into tile mode if more than one
    set cnt [llength $ds9(frames)]
    if {$cnt > 1 && $current(display) != "tile"} {
	set current(display) tile
	DisplayMode
    }
}

# used by backup
proc ProcessLoad {{err 1}} {
    global current
    global loadParam
    global ds9

    # A newly loaded image invalidates view locations from the old image.
    # Masks and other overlay layers do not replace the frame image.
    if {$current(frame) != {} && $loadParam(load,layer) == {}} {
	BookmarksClearFrame $current(frame)
	# likewise any cached ASDF tree, XISF file or AVM tags - the frame
	# is about to hold a different file, possibly not one of those at
	# all. Not for a mosaic tile, which is appended to the tiles already
	# there (Context::loadMosaic) and keeps theirs; `mosaic image'
	# replaces the frame (unloadFits) and so still clears.
	set mm $loadParam(file,mode)
	if {[lindex $mm 0] ne {mosaic} || [lindex $mm 1] eq {image}} {
	    AsdfClearTree $current(frame)
	    XisfClearFile $current(frame)
	    AVMClearFrame $current(frame)
	}
    }

    # restrict load type for windows
    switch $ds9(wm) {
	x11 -
	aqua {}
	win32 {
	    switch -- $loadParam(load,type) {
		alloc -
		allocgz -
		channel -
		var -
		photo -
		socket -
		socketgz {}
		asdf {}
		xisf {}

		mmap -
		mmapincr {
		    # nrrd has no allocgz loader
		    switch -- $loadParam(file,type) {
			nrrd {set loadParam(load,type) alloc}
			default {set loadParam(load,type) allocgz}
		    }
		    set loadParam(file,fn) $loadParam(file,name)
		}

		smmap -
		shared -
		sshared {Error "[msgcat::mc {This function is not currently supported for this port.}]"}
	    }
	}
    }

    if {[catch {
	switch -- $loadParam(load,type) {
	    alloc -
	    allocgz {
		$current(frame) load $loadParam(file,type) \
			 $loadParam(file,mode) \
			 \{$loadParam(file,name)\} \
			 $loadParam(load,type) \
			 \{$loadParam(file,fn)\} \
			 $loadParam(load,layer)
	    }
	    channel {
		fconfigure $loadParam(channel,name) -translation binary \
		    -encoding iso8859-1
		$current(frame) load $loadParam(file,type) \
		    $loadParam(file,mode) \
		    \{$loadParam(file,name)\} \
		    $loadParam(load,type) \
		    $loadParam(channel,name) \
		    $loadParam(load,layer)

		# clean up
		catch {close $loadParam(channel,name)}
	    }
	    mmap -
	    mmapincr {
		$current(frame) load $loadParam(file,type) \
			  $loadParam(file,mode) \
			  \{$loadParam(file,name)\} \
			  $loadParam(load,type) \
			  $loadParam(load,layer)
	    }
	    smmap {
		$current(frame) load $loadParam(file,type) \
		       $loadParam(file,mode) \
		       \{$loadParam(file,header)\} \
		       \{$loadParam(file,name)\} \
		       $loadParam(load,type) \
		       $loadParam(load,layer)
	    }
	    shared {
		$current(frame) load $loadParam(file,type) \
			$loadParam(file,mode) \
			\{$loadParam(file,name)\} \
			$loadParam(load,type) \
			$loadParam(shared,idtype) \
			$loadParam(shared,id) \
			$loadParam(load,layer)
	    }
	    sshared {
		$current(frame) load $loadParam(file,type) \
			 $loadParam(file,mode) \
			 \{$loadParam(file,name)\} \
			 $loadParam(load,type) \
			 $loadParam(shared,idtype) \
			 $loadParam(shared,hdr) \
			 $loadParam(shared,id) \
			 $loadParam(load,layer)
	    }
	    socket -
	    socketgz {
		$current(frame) load $loadParam(file,type) \
			  $loadParam(file,mode) \
			  \{$loadParam(file,name)\} \
			  $loadParam(load,type) \
			  $loadParam(socket,id) \
			  $loadParam(load,layer)
	    }
	    var {
		$current(frame) load $loadParam(file,type) \
		     $loadParam(file,mode) \
		     \{$loadParam(file,name)\} \
		     $loadParam(load,type) \
		     $loadParam(var,name) \
		     $loadParam(load,layer)
	    }
	    asdf {
		# No load,type of its own to pass along, and no file,mode:
		# ASDF is not a streamable format - an ndarray names its
		# data by block index and the blocks are reached by walking
		# them - so the reader always seeks the file itself (see
		# fitsy/asdf.C) and there is no alloc/mmap/var/socket
		# family to choose from. The extra argument is the array
		# path inside the container, which the display name only
		# abbreviates.
		# A WCS mosaic tile is the one exception to "no file,mode":
		# `load asdf mosaic <sys> ...' (LoadMosaicWCSFile).
		$current(frame) load $loadParam(file,type) \
		    [LoadMosaicMode $loadParam(file,mode)] \
		    \{$loadParam(file,name)\} \
		    \{$loadParam(asdf,file)\} \
		    \{$loadParam(asdf,path)\} \
		    $loadParam(load,layer)
	    }
	    xisf {
		# As for asdf: the reader seeks the file itself. The extra
		# argument picks the image, {} for the first. file,mode may be
		# `rgb cube', which is for backup only, so only a mosaic mode
		# is passed on.
		$current(frame) load $loadParam(file,type) \
		    [LoadMosaicMode $loadParam(file,mode)] \
		    \{$loadParam(file,name)\} \
		    \{$loadParam(xisf,file)\} \
		    \{$loadParam(xisf,key)\} \
		    $loadParam(load,layer)
	    }
	    photo {
		$current(frame) load $loadParam(file,type) \
		       $loadParam(file,mode) \
		       $loadParam(var,name) \{$loadParam(file,name)\}
	    }
	    hips {
		# a HiPS root directory, read as a HEALPix map; a remote
		# HiPS is read from its cache (file,fn)
		set fn $loadParam(file,name)
		if {[info exists loadParam(file,fn)] && \
			$loadParam(file,fn) != {}} {
		    set fn $loadParam(file,fn)
		}
		# a colour HiPS: one channel of its tiles (hips.tcl)
		if {[info exists loadParam(hips,channel)] && \
			$loadParam(hips,channel) != {}} {
		    $current(frame) load hips \{$fn\} $loadParam(hips,channel)
		} else {
		    $current(frame) load hips \{$fn\}
		}
	    }
	}
	# be sure to update the colorbar levels, especially in tile mode
	UpdateColormapLevel
    } rr]} {
	if {$err} {
	    # the reader's reason (internalError), if it gave one: in the
	    # message, so XPA and SAMP get it too (this one would replace
	    # it) and the GUI shows one box, not two
	    set why [string trim $ds9(msg)]
	    set ds9(msg) {}
	    # The ASDF and XISF readers explain a refusal as the first line
	    # of the frame's error (which goes on to add "no data loaded into
	    # frame"). asdf.tcl checks most problems in Tcl first, but a
	    # block that fails to decode is only known down there; XISF
	    # refusals are decided in C++ alone.
	    if {$why == {} && \
		    [lsearch -exact {asdf xisf} $loadParam(file,type)] >= 0} {
		set why [lindex [split [string trim $rr] \n] 0]
	    }
	    set msg "[msgcat::mc {Unable to load}] $loadParam(file,type) $loadParam(file,mode) $loadParam(file,name)"
	    if {$why != {}} {
		append msg ": $why"
	    }
	    Error $msg
	}
	return 0
    }

    # ASDF and AVM attach their WCS only after this returns, and check
    # for themselves once they have. A mask layer is aligned on its own,
    # and `has wcs mosaic' reads the frame's image, not the mask.
    if {[lsearch -exact {asdf photo tiff} $loadParam(file,type)] < 0 && \
	    $loadParam(load,layer) != {mask}} {
	MosaicWCSCheckPending $current(frame) $loadParam(file,mode)
    }

    # save loadParam
    switch -- [$current(frame) get type] {
	base {ProcessLoadSaveParams $current(frame)}
	rgb {
	    switch -- $loadParam(file,mode) {
		{rgb image} -
		{rgb cube} {ProcessLoadSaveParams $current(frame)}
		default {
		    ProcessLoadSaveParams \
			"$current(frame)[$current(frame) get rgb channel]"
		}
	    }
	}
	hls {
	    switch -- $loadParam(file,mode) {
		{hls image} -
		{hls cube} {ProcessLoadSaveParams $current(frame)}
		default {
		    ProcessLoadSaveParams \
			"$current(frame)[$current(frame) get hls channel]"
		}
	    }
	}
	hsv {
	    switch -- $loadParam(file,mode) {
		{hsv image} -
		{hsv cube} {ProcessLoadSaveParams $current(frame)}
		default {
		    ProcessLoadSaveParams \
			"$current(frame)[$current(frame) get hsv channel]"
		}
	    }
	}
	multicolor {
	    ProcessLoadSaveParams \
		"$current(frame)l[$current(frame) get layer layerno]"
	}
	3d {ProcessLoadSaveParams $current(frame)}
    }

    unset loadParam
    return 1
}

proc ProcessLoadSaveParams {varname} {
    global loadParam
    global current

    if {$loadParam(load,layer) == {mask}} {
	global $varname
	if {[info exists $varname]} {
	    set varname "$varname.m[$current(frame) get mask count]"
	}
    } else {
	# A load that adds to the frame - a slice, or a tile of any mosaic
	# but `mosaic image' (which loads the whole file at once) - gets the
	# next free record $varname.N, N>=2, after the ones before it. Any
	# other load starts the frame over, so stale tile records go.
	set mode $loadParam(file,mode)
	set append [expr {$mode == {slice} || \
			      ([lindex $mode 0] == {mosaic} && \
				   [lindex $mode 1] != {image})}]
	global $varname
	if {$append && [info exists $varname]} {
	    set nn 2
	    while {[info exists ::$varname.$nn]} {
		incr nn
	    }
	    set varname "$varname.$nn"
	} else {
	    foreach vv [info globals "$varname.\[0-9\]*"] {
		global $vv
		unset $vv
	    }
	}
    }

    global $varname
    if {[info exists $varname]} {
	unset $varname
    }

    array set $varname [array get loadParam]
    switch $loadParam(load,layer) {
	mask {
	    global mask
	    set ${varname}(mask,color) $mask(color)
	    set ${varname}(mask,mark) $mask(mark)
	    set ${varname}(mask,bits) $mask(bits)
	    set ${varname}(mask,low) $mask(low)
	    set ${varname}(mask,high) $mask(high)
	}
    }

    # always save absolute path (a remote HiPS keeps its URL)
    upvar #0 $varname var
    if {[file pathtype $var(file,name)] == {relative} &&
	!($var(file,type) == {hips} && [HiPSIsURL $var(file,name)])} {
	set var(file,name) [file join [pwd] $var(file,name)]
    }
}

proc LoadUpdate {} {
    global current

    # just in case, frame may have been deleted before FinishLoad during startup
    if {$current(frame) != {}} {
	# if header(s) were open, remove them
	DestroyHeader $current(frame)
    }

    # generate grid so UpdateMenu is correct
    UpdateGridCurrent

    # generate contour so UpdateMenu is correct
    UpdateContourScale
    UpdateContour

    # Cube?
    if {[CubeFrame $current(frame) has fits cube]} {
	CubeDialog
    }

    UpdateGraphAxes $current(frame)
}

proc FinishLoad {} {
    LoadUpdate
    UpdateDS9
}

proc ConvertFitsFile {} {
    foreach t {Stdin ExternalFits CompressedFile CompressFile} {
	if {[$t]} {
	    return
	}
    }
}

proc ConvertArrayFile {} {
    foreach t {Stdin CompressedFile CompressFile} {
	if {[$t]} {
	    return
	}
    }
}

# File Types

proc Stdin {} {
    global loadParam

    # find -, -[], -[foo] but not -abc
    if {[regexp -- {^-(\[.*)?$} $loadParam(file,name)]} {
	set loadParam(load,type) allocgz
	set loadParam(file,name) "stdin[string range $loadParam(file,name) 1 end]"
	set loadParam(file,fn) $loadParam(file,name)
	return 1
    } elseif {[string range $loadParam(file,name) 0 4] == "stdin" || 
	      [string range $loadParam(file,name) 0 4] == "STDIN"} {
	set loadParam(load,type) allocgz
	set loadParam(file,name) "stdin[string range $loadParam(file,name) 5 end]"
	set loadParam(file,fn) $loadParam(file,name)
	return 1
    }
    return 0
}

proc CompressFile {} {
    global loadParam

    if {[regexp {(.*)\.Z($|\[)} $loadParam(file,name) matched root]} {
	if {[catch {set ch [open "| uncompress < $root.Z " r]}]} {
	    return 0
	}
	set loadParam(load,type) channel
	set loadParam(channel,name) $ch
	return 1
    }
    return 0
}

# A compressed file, known by its first bytes rather than its name
# (DecompressType, decompress.tcl). The allocgz loader reads it through
# fitsy/decompress.C: gzip, bzip2, zstd and lz4 are decoded inside ds9,
# with no external program. xz goes there too, so that the load fails
# with the decoder's "no decoder for xz" in the message instead of
# falling through to "not a FITS file". .Z is still CompressFile's
# (TODO_decompress.md step 4).
proc CompressedFile {} {
    global loadParam

    set fn $loadParam(file,name)
    set id [string first "\[" $fn]
    if {$id > 0} {
	set fn [string range $fn 0 [expr $id-1]]
    }

    switch -- [DecompressType $fn] {
	gzip -
	bzip2 -
	zstd -
	lz4 -
	xz {
	    set loadParam(load,type) allocgz
	    set loadParam(file,fn) $loadParam(file,name)
	    return 1
	}
    }
    return 0
}

proc ExternalFits {} {
    global loadParam
    global extFits

    foreach id [array names extFits] {
	if {[string match $id "$loadParam(file,name)"]} {
	    regsub -all {\$filename} $extFits($id) "$loadParam(file,name)" \
		result
	    set cmd "| $result"
	    if {[catch {set ch [open "$cmd" r]} err]} {
		Error "open $cmd failed: $err"
		return 0
	    }
	    set loadParam(load,type) channel
	    set loadParam(channel,name) $ch
	    return 1
	}
    }
    return 0
}

# Preserve

proc ProcessPreserveCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    preserve::YY_FLUSH_BUFFER
    preserve::yy_scan_string [lrange $var $i end]
    preserve::yyparse
    incr i [expr $preserve::yycnt-1]
}

proc ProcessSendPreserveCmd {proc id param {sock {}} {fn {}}} {
    global parse
    set parse(proc) $proc
    set parse(id) $id

    preservesend::YY_FLUSH_BUFFER
    preservesend::yy_scan_string $param
    preservesend::yyparse
}

# Update

proc ProcessUpdateCmd {varname iname} {
    upvar $varname var
    upvar $iname i

    update::YY_FLUSH_BUFFER
    update::yy_scan_string [lrange $var $i end]
    update::yyparse
    incr i [expr $update::yycnt-1]
}

proc UpdateCmd {{which {}} {x1 {}} {y1 {}} {x2 {}} {y2 {}}} {
    global current

    if {$current(frame) == {}} {
	return
    }
    if {[catch {$current(frame) update $which $x1 $y1 $x2 $y2} rr]} {
	Error $rr
    } elseif {$rr == {reload}} {
	RefreshReloadFrame $current(frame)
    }
}
