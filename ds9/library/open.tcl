#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0

proc Open {fn format layer mode sys} {
    if {$fn == {}} {
	return
    }

    switch -- $format {
	fits {LoadFitsFile $fn $layer $mode}
	auto {LoadFileAuto $fn $layer $mode}
	asdf {LoadAsdfFile $fn $layer $mode}
	xisf {LoadXisfFile $fn $layer $mode}
	mosaicimagewcs {LoadMosaicImageWCSFile $fn $layer $sys}
	mosaicimageiraf {LoadMosaicImageIRAFFile $fn $layer}
	mosaicimagewfpc2 {LoadMosaicImageWFPC2File $fn $layer}
	mosaicwcs {LoadMosaicWCSFile $fn $layer $sys}
	mosaiciraf {LoadMosaicIRAFFile $fn $layer}
	mecube {LoadMECubeFile $fn}
	multiframe {LoadMultiFrameFile $fn}
	rgbimage {LoadRGBImageFile $fn}
	hlsimage {LoadHLSImageFile $fn}
	hsvimage {LoadHSVImageFile $fn}
	rgbcube {LoadRGBCubeFile $fn}
	hlscube {LoadHLSCubeFile $fn}
	hsvcube {LoadHSVCubeFile $fn}
    }
    FinishLoad
}

# The format of a file from its first bytes: asdf, xisf, tiff, png, jpeg,
# gif or fits. FITS is the default, and covers anything that is not a
# plain readable file - FITS's own file[ext] syntax, stdin, a URL - and
# anything unrecognized, gzipped FITS included. ASDF and XISF names may
# carry a `:<array>' or `:<image>' selector (AsdfSplitPath); the split is
# taken only when the part before the colon is an existing file, so
# Windows drive letters are safe.
proc FileSniffType {fn} {
    if {![file isfile $fn]} {
	lassign [AsdfSplitPath $fn] base key
	if {$key eq {} || ![file isfile $base]} {
	    return fits
	}
	set fn $base
    }
    if {[catch {open $fn rb} ch]} {
	return fits
    }
    set magic [read $ch 8]
    close $ch

    if {[string range $magic 0 4] eq {#ASDF}} {
	return asdf
    }
    if {$magic eq {XISF0100}} {
	return xisf
    }
    set m4 [string range $magic 0 3]
    if {$m4 eq "II*\x00" || $m4 eq "MM\x00*"} {
	return tiff
    }
    if {$m4 eq "\x89PNG"} {
	return png
    }
    if {[string range $magic 0 1] eq "\xff\xd8"} {
	return jpeg
    }
    if {$m4 eq {GIF8}} {
	return gif
    }
    return fits
}

# Loads fn by what its first bytes say it is (FileSniffType), for the
# places where no format was given: a bare file name on the command line,
# a file opened from the Finder, a dropped file with no known extension,
# File > Open. Returns the type it used.
proc LoadFileAuto {fn layer mode} {
    set type [FileSniffType $fn]
    switch -- $type {
	asdf {
	    # ask which array if there is no default one; {} is a cancel
	    set item [AsdfCommandLineName $fn]
	    if {$item ne {}} {
		LoadAsdfFile $item $layer $mode
	    }
	}
	xisf {LoadXisfFile $fn $layer $mode}
	tiff {ImportTIFFFile $fn $mode $layer}
	png -
	jpeg -
	gif {
	    if {$layer == {mask}} {
		Error "[msgcat::mc {Unable to load}] $fn: [msgcat::mc {a photo cannot be a mask}]"
	    } else {
		ImportPhotoFile $fn $mode
	    }
	}
	default {LoadFitsFile $fn $layer $mode}
    }
    return $type
}

# Support

proc OpenDialog {format {layer {}} {mode {}}} {
    global current
    global fitsfbox
    global asdffbox
    global xisffbox

    # every format here is some flavor of FITS except asdf and xisf
    switch -- $format {
	asdf {set fbox asdffbox}
	xisf {set fbox xisffbox}
	default {set fbox fitsfbox}
    }

    set fn [OpenFileDialog $fbox]

    # just in case (could be invoked via a menu keyshortcut)
    if {$current(frame) == {}} {
	CreateFrame
    }

    # File > Open (format fits) takes whatever the file turns out to be:
    # an ASDF, XISF, TIFF or photo file picked there goes to its own
    # loader rather than failing as FITS. ASDF and XISF take their own
    # format, not auto, so the array/image chooser below is offered just
    # as from File > Open ASDF/XISF (auto would only ask when the file
    # has no default array, leaving e.g. a Roman dq mask unreachable)
    if {$format == {fits} && $fn != {}} {
	set sniff [FileSniffType $fn]
	switch -- $sniff {
	    fits {}
	    asdf -
	    xisf {set format $sniff}
	    default {set format auto}
	}
    }

    set sys wcs
    if {$fn != {}} {
	set ok 1
	switch -- $format {
	    mosaicimagewcs {set ok [MosaicWCSDialog sys]}
	    mosaicwcs {set ok [MosaicWCSDialog sys]}
	    asdf {
		# an ASDF file holds many arrays, so ask which one - the
		# answer rides along as the "<file>:<path>" suffix Open
		# already knows how to take apart
		if {[set ok [AsdfPathDialog $fn apath]]} {
		    set fn "$fn:$apath"
		}
	    }
	    xisf {
		# likewise an XISF file may hold several images; an empty
		# answer is the first image, which the bare name loads
		if {[set ok [XisfImageDialog $fn ikey]] && $ikey ne {}} {
		    set fn "$fn:$ikey"
		}
	    }
	}

	if {$ok} {
	    switch -- $layer {
		mask {set ok [MaskLoad]}
	    }
	}

	# HEALPix: offer the projection and other options (may add them
	# to fn)
	if {$ok && $format == {fits} && $layer != {mask}} {
	    set ok [HPXOpenDialog fn]
	}
	
	if {$ok} {
	    Open $fn $format $layer $mode $sys
	}
    }
}

proc MosaicWCSDialog {varname} {
    upvar $varname var
    global ed

    set w {.wcs}

    set ed(ok) 0
    set ed(sys) wcs
    set ed(label) WCS

    DialogCreate $w [msgcat::mc {Load Mosaic}] ed(ok)

    # Param
    set f [ttk::frame $w.param]

    ttk::label $f.title -text [msgcat::mc {Select Coordinate System }]
    ttk::menubutton $f.sys -textvariable ed(label) \
	-menu $f.sys.m -width 10

    ThemeMenu $f.sys.m
    $f.sys.m add radiobutton -label [msgcat::mc {WCS}] \
	-variable ed(sys) -value "wcs" -command [list set ed(label) WCS]
    $f.sys.m add separator
    foreach l {a b c d e f g h i j k l m n o p q r s t u v w x y z} {
	$f.sys.m add radiobutton -variable ed(sys) \
	    -label "[msgcat::mc {WCS}] $l" \
	    -value "wcs$l" \
	    -command [list set ed(label) "[msgcat::mc {WCS}] $l"]
    }

    grid $f.title $f.sys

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
	set var $ed(sys)
    }

    set rr $ed(ok)
    unset ed
    return $rr
}

