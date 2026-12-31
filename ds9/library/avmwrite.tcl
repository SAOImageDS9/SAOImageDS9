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
	AVMWriteDebug "not a single-frame view ($ds9(display))"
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
	blink {return 1}
	fade {
	    # the grab may be a blend of two frames mid-fade; not a view to
	    # tag, even when their WCSs agree
	    return 0
	}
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

# FITS WCS (a dict from AVMSaveImageWCS) -> AVM Spatial.* tags, as a
# dict of tag -> value (a Tcl list for vector tags), the inverse of
# AVMToWCS. {} if AVM can't say it: AVM describes only a celestial pair,
# linear pixels -> one 3-letter projection with no parameters, the native
# pole at its default. So SIP/TPV/TNX distortion, projection parameters
# and a moved pole all mean no AVM (TODO_avm_write.md: a TAN fit with
# Spatial.Quality=Position is a possible later step).
proc AVMFromWCS {cards} {
    # celestial axes: lon/lat CTYPE prefixes, and the AVM frame for each
    set lonlat {RA-- DEC- GLON GLAT SLON SLAT ELON ELAT}
    set ctype1 [AVMDictGet $cards CTYPE1]
    set ctype2 [AVMDictGet $cards CTYPE2]
    if {![regexp {^(....)-([A-Z]{3})$} $ctype1 -> t1 proj] ||
	![regexp {^(....)-([A-Z]{3})$} $ctype2 -> t2 proj2] ||
	$proj != $proj2} {
	AVMWriteDebug "not a celestial pair with one plain projection: $ctype1 $ctype2"
	return {}
    }
    # AVM 1.2's closed list, which pyavm (cv.py) enforces. Our own reader
    # takes any 3 letters, but other readers may reject the whole packet.
    if {$proj ni {TAN SIN ARC AIT CAR CEA}} {
	AVMWriteDebug "projection $proj is not one AVM allows"
	return {}
    }
    set i1 [lsearch -exact $lonlat $t1]
    set i2 [lsearch -exact $lonlat $t2]
    if {$i1<0 || $i2<0 || $i1/2 != $i2/2 || $i1 == $i2} {
	AVMWriteDebug "not a celestial pair: $ctype1 $ctype2"
	return {}
    }
    # header axis (1 or 2) of longitude and latitude; AVM wants lon first
    if {$i1%2 == 0} {
	set lon 1; set lat 2
    } else {
	set lon 2; set lat 1
    }

    # distortion and projection parameters. A latitude-axis parameter
    # at its default is the plain projection AVM names: AST writes CEA's
    # lambda (PV2_1 = 1) and SIN's slant (PV2_1 = PV2_2 = 0) explicitly,
    # e.g. for GWCS input.
    switch -- $proj {
	CEA {set pvdef {1 1.}}
	SIN {set pvdef {1 0. 2 0.}}
	default {set pvdef {}}
    }
    foreach key [dict keys $cards] {
	if {[regexp "^PV${lat}_(\[0-9\]+)\$" $key -> mm] &&
	    [dict exists $pvdef $mm]} {
	    set vv [dict get $cards $key]
	    if {[string is double -strict $vv] &&
		abs($vv-[dict get $pvdef $mm]) < 1e-10} {
		continue
	    }
	}
	if {[regexp {^(A|B|AP|BP)_(ORDER|[0-9]+_[0-9]+)$} $key] ||
	    [regexp "^(QV|PS|PV${lat}_)" $key] ||
	    [regexp "^PV${lon}_\[012\]\$" $key]} {
	    AVMWriteDebug "distortion or projection parameter $key"
	    return {}
	}
    }

    set crval1 [AVMDictGet $cards CRVAL$lon]
    set crval2 [AVMDictGet $cards CRVAL$lat]
    set crpix1 [AVMDictGet $cards CRPIX1]
    set crpix2 [AVMDictGet $cards CRPIX2]
    set naxis1 [AVMDictGet $cards NAXIS1]
    set naxis2 [AVMDictGet $cards NAXIS2]
    foreach vv {crval1 crval2 crpix1 crpix2 naxis1 naxis2} {
	if {![string is double -strict [set $vv]]} {
	    AVMWriteDebug "missing or bad [string toupper $vv]"
	    return {}
	}
    }
    foreach key {CUNIT1 CUNIT2} {
	set uu [string tolower [AVMDictGet $cards $key]]
	if {$uu != {} && $uu != {deg}} {
	    AVMWriteDebug "$key is $uu"
	    return {}
	}
    }

    # CD (world axis row, pixel axis column), from CD or PC*CDELT, with
    # the rows in AVM order (lon, lat)
    set cd {}
    foreach ii [list $lon $lat] {
	foreach jj {1 2} {
	    if {[dict exists $cards CD${ii}_$jj] ||
		[dict exists $cards CD1_1] || [dict exists $cards CD2_2]} {
		set vv [AVMDictGet $cards CD${ii}_$jj 0]
	    } else {
		set pc [AVMDictGet $cards PC${ii}_$jj [expr {$ii==$jj ? 1 : 0}]]
		set vv [expr {[AVMDictGet $cards CDELT$ii 1]*$pc}]
	    }
	    if {![string is double -strict $vv]} {
		AVMWriteDebug "bad CD/PC/CDELT"
		return {}
	    }
	    # +0. turns -0.0 into 0.0
	    lappend cd [expr {double($vv)+0.}]
	}
    }
    lassign $cd cd11 cd12 cd21 cd22
    set det [expr {$cd11*$cd22-$cd12*$cd21}]
    if {$det == 0} {
	AVMWriteDebug "singular CD"
	return {}
    }

    # the native pole must be at its default: LONPOLE (also PVlon_3) 0
    # if CRVAL(lat) >= theta0 else 180, with theta0 90 for zenithal
    # projections and 0 for the rest; LATPOLE 90 unless zenithal, where
    # it has no effect. A pole within 1/100 pixel of the default is it.
    set zenithal [expr {$proj in {AZP SZP TAN STG SIN ARC ZPN ZEA AIR}}]
    set theta0 [expr {$zenithal ? 90. : 0.}]
    set deflon [expr {$crval2 >= $theta0 ? 0. : 180.}]
    set tol [expr {.01*sqrt(abs($det))}]
    foreach key [list LONPOLE PV${lon}_3] {
	set vv [AVMDictGet $cards $key]
	if {$vv == {}} {
	    continue
	}
	set dd [expr {fmod(abs($vv-$deflon),360.)}]
	if {min($dd,360.-$dd) > $tol} {
	    AVMWriteDebug "$key $vv is not the default $deflon"
	    return {}
	}
    }
    if {!$zenithal} {
	foreach key [list LATPOLE PV${lon}_4] {
	    set vv [AVMDictGet $cards $key]
	    if {$vv != {} && abs($vv-90.) > $tol} {
		AVMWriteDebug "$key $vv is not the default 90"
		return {}
	    }
	}
    }

    # frame and equinox
    set equinox [AVMDictGet $cards EQUINOX]
    if {$equinox != {} && ![string is double -strict $equinox]} {
	AVMWriteDebug "bad EQUINOX $equinox"
	return {}
    }
    switch -- $t1$t2 {
	RA--DEC- -
	DEC-RA-- {
	    set radesys [string toupper [AVMDictGet $cards RADESYS]]
	    if {$radesys == {}} {
		# FITS defaults
		if {$equinox == {}} {
		    set radesys ICRS
		} elseif {$equinox < 1984.} {
		    set radesys FK4
		} else {
		    set radesys FK5
		}
	    }
	    switch -- $radesys {
		ICRS {set frame ICRS}
		FK5 {set frame FK5}
		FK4 {set frame FK4}
		default {
		    AVMWriteDebug "RADESYS $radesys"
		    return {}
		}
	    }
	}
	GLONGLAT -
	GLATGLON {set frame GAL}
	SLONSLAT -
	SLATSLON {set frame SGAL}
	ELONELAT -
	ELATELON {set frame ECL}
    }

    set rr {}
    dict set rr Spatial.CoordinateFrame $frame
    if {$frame in {FK4 FK5 ECL}} {
	if {$equinox == {}} {
	    set equinox [expr {$frame == {FK4} ? 1950. : 2000.}]
	}
	# J2000 and B1950 as those strings (pyavm takes them, or a bare
	# number, and rejects e.g. J2000.0); other equinoxes as the number
	set besselian [expr {$frame == {FK4} || $equinox < 1984.}]
	if {$equinox == 2000. && !$besselian} {
	    set equinox J2000
	} elseif {$equinox == 1950. && $besselian} {
	    set equinox B1950
	} else {
	    set equinox [expr {double($equinox)}]
	}
	dict set rr Spatial.Equinox $equinox
    }
    dict set rr Spatial.CoordsystemProjection $proj
    dict set rr Spatial.ReferenceValue [list [expr {double($crval1)}] [expr {double($crval2)}]]
    dict set rr Spatial.ReferencePixel [list [expr {double($crpix1)}] [expr {double($crpix2)}]]
    dict set rr Spatial.ReferenceDimension [list [expr {int($naxis1)}] [expr {int($naxis2)}]]
    dict set rr Spatial.CDMatrix $cd

    # Scale/Rotation for readers that ignore CDMatrix, as CROTA2 with
    # CD1_1 = s1 cos(r), CD1_2 = -s2 sin(r), CD2_1 = s1 sin(r),
    # CD2_2 = s2 cos(r): s1 < 0 is the usual east-left sky (det < 0).
    # A mirrored view (det > 0) is still written: CDMatrix carries it, and
    # only a reader that ignores CDMatrix (deprecated since AVM 1.1) and
    # forces east-left from Scale, as pyavm and AVMToWCS do without it,
    # would show it flipped.
    set s1 [expr {sqrt($cd11*$cd11+$cd21*$cd21)}]
    set s2 [expr {sqrt($cd12*$cd12+$cd22*$cd22)}]
    if {$det < 0} {
	set s1 [expr {-$s1}]
    }
    set rot [expr {atan2($cd21/$s1,$cd11/$s1)*180./acos(-1)+0.}]
    dict set rr Spatial.Scale [list $s1 $s2]
    dict set rr Spatial.Rotation $rot
    dict set rr Spatial.Quality Full

    return $rr
}

# AVM tags (dict from AVMFromWCS) -> XMP packet, as a Tcl string; the
# writers encode it as UTF-8. Same layout as pyavm's to_xmp: one
# rdf:Description holding avm: elements, vectors (ReferenceValue, ...)
# as an rdf:Seq of rdf:li. Both AVMParseXMP and pyavm read it.
proc AVMXMPPacket {tags} {
    # AVM's ordered (rdf:Seq) tags among those AVMFromWCS writes
    set seqs {Spatial.ReferenceValue Spatial.ReferencePixel
	Spatial.ReferenceDimension Spatial.CDMatrix Spatial.Scale}

    set avmns http://www.communicatingastronomy.org/avm/1.0/
    set rdfns http://www.w3.org/1999/02/22-rdf-syntax-ns#

    set rr {}
    append rr "<?xpacket begin=\"\uFEFF\" id=\"W5M0MpCehiHzreSzNTczkc9d\"?>\n"
    append rr "<x:xmpmeta xmlns:x=\"adobe:ns:meta/\">\n"
    append rr " <rdf:RDF xmlns:rdf=\"$rdfns\">\n"
    append rr "  <rdf:Description rdf:about=\"\" xmlns:avm=\"$avmns\">\n"
    append rr "   <avm:MetadataVersion>1.2</avm:MetadataVersion>\n"
    dict for {key val} $tags {
	set el "avm:$key"
	if {$key in $seqs} {
	    append rr "   <$el>\n    <rdf:Seq>\n"
	    foreach vv $val {
		append rr "     <rdf:li>[AVMXMLEscape $vv]</rdf:li>\n"
	    }
	    append rr "    </rdf:Seq>\n   </$el>\n"
	} else {
	    append rr "   <$el>[AVMXMLEscape $val]</$el>\n"
	}
    }
    append rr "  </rdf:Description>\n"
    append rr " </rdf:RDF>\n"
    append rr "</x:xmpmeta>\n"
    append rr "<?xpacket end=\"w\"?>"
    return $rr
}

proc AVMXMLEscape {str} {
    return [string map {& &amp; < &lt; > &gt; \" &quot;} $str]
}

# dict value or default
proc AVMDictGet {dd key {def {}}} {
    if {[dict exists $dd $key]} {
	return [dict get $dd $key]
    }
    return $def
}

proc AVMWriteDebug {msg} {
    global debug

    if {$debug(tcl,avm)} {
	puts stderr "AVM write: $msg"
    }
}

# Part 2: put the packet in the saved file

# The XMP packet for a saveimage grab, UTF-8 encoded, or {}.
# Call right after the grab: the WCS is read from the current view.
proc AVMSaveImagePacket {ph} {
    set saved [AVMErrorSave]
    if {[catch {
	set wcs [AVMSaveImageWCS $ph]
	if {$wcs == {}} {
	    set tags {}
	} else {
	    set tags [AVMFromWCS $wcs]
	}
	if {$tags == {}} {
	    set packet {}
	} else {
	    set packet [encoding convertto utf-8 [AVMXMPPacket $tags]]
	}
    } err]} {
	AVMWriteDebug "no AVM: $err"
	set packet {}
    }
    AVMErrorRestore $saved
    return $packet
}

# Add the packet to a png, jpeg or gif file already written.
# On any failure the file is left as written, without AVM.
proc AVMEmbedFile {fn format packet} {
    if {$packet == {}} {
	return
    }
    set saved [AVMErrorSave]
    if {[catch {AVMEmbedFileTry $fn $format $packet} err]} {
	AVMWriteDebug "no AVM in $fn: $err"
    }
    AVMErrorRestore $saved
}

# AVM is best effort: its failures are caught and the image is saved
# without it. But xpa reports any errorInfo as a failure, so a caught
# error must not leave one behind. Put errorInfo/errorCode back.
proc AVMErrorSave {} {
    global errorInfo errorCode
    return [list \
		[expr {[info exists errorInfo] ? $errorInfo : {}}] \
		[expr {[info exists errorCode] ? $errorCode : {}}]]
}

proc AVMErrorRestore {saved} {
    global errorInfo errorCode
    lassign $saved errorInfo errorCode
}

proc AVMEmbedFileTry {fn format packet} {
    set ch [open $fn rb]
    set data [read $ch]
    close $ch

    switch -- $format {
	png {set data [AVMEmbedPNG $data $packet]}
	jpeg {set data [AVMEmbedJPEG $data $packet]}
	gif {set data [AVMEmbedGIF $data $packet]}
	default {error "format $format"}
    }

    # write next to it, then replace it
    set ch [file tempfile tmpfn \
		[file join [file dirname $fn] ".[file tail $fn].XXXXXX"]]
    try {
	fconfigure $ch -translation binary
	puts -nonewline $ch $data
	close $ch
	set ch {}
	# -permissions exists only on unix
	if {$::tcl_platform(platform) == {unix}} {
	    catch {file attributes $tmpfn \
		       -permissions [file attributes $fn -permissions]}
	}
	file rename -force $tmpfn $fn
	set tmpfn {}
    } finally {
	if {$ch != {}} {
	    close $ch
	}
	if {$tmpfn != {}} {
	    file delete -force $tmpfn
	}
    }
}

# PNG: iTXt chunk 'XML:com.adobe.xmp', uncompressed, right after IHDR
proc AVMEmbedPNG {data packet} {
    if {[string range $data 0 7] != "\x89PNG\r\n\x1a\n"} {
	error "not a png"
    }
    binary scan $data @8Iua4 size type
    if {$type != {IHDR}} {
	error "no IHDR"
    }
    set pos [expr {8+12+$size}]

    # keyword\0 flag method lang\0 tkey\0 text
    set body "iTXt"
    append body "XML:com.adobe.xmp\0\0\0\0\0" $packet
    set chunk [binary format Iu [expr {[string length $body]-4}]]
    append chunk $body [binary format Iu [zlib crc32 $body]]

    return [string range $data 0 $pos-1]$chunk[string range $data $pos end]
}

# JPEG: APP1 'http://ns.adobe.com/xap/1.0/\0', after SOI and any APP0
proc AVMEmbedJPEG {data packet} {
    if {[string range $data 0 1] != "\xff\xd8"} {
	error "not a jpeg"
    }
    set sig "http://ns.adobe.com/xap/1.0/\0"
    set size [expr {2+[string length $sig]+[string length $packet]}]
    if {$size > 65535} {
	error "packet too large for one APP1 segment"
    }

    set pos 2
    binary scan $data @2cucuSu ff marker len
    if {$ff == 0xff && $marker == 0xe0} {
	incr pos [expr {2+$len}]
    }

    set seg "\xff\xe1[binary format Su $size]$sig$packet"
    return [string range $data 0 $pos-1]$seg[string range $data $pos end]
}

# GIF: application extension 'XMP DataXMP', the packet, a 258 byte
# magic trailer (0x01 0xff 0xfe ... 0x01 0x00 0x00), before the trailer
proc AVMEmbedGIF {data packet} {
    switch -- [string range $data 0 5] {
	GIF89a {}
	GIF87a {set data GIF89a[string range $data 6 end]}
	default {error "not a gif"}
    }
    if {[string index $data end] != "\x3b"} {
	error "no gif trailer"
    }
    # bytes 0x01..0xff in the packet would end it early
    if {[string first "\x01" $packet] >= 0} {
	error "packet contains 0x01"
    }

    set ext "\x21\xff\x0bXMP DataXMP$packet\x01"
    for {set ii 255} {$ii >= 0} {incr ii -1} {
	append ext [binary format cu $ii]
    }
    append ext "\x00"

    return [string range $data 0 end-1]$ext\x3b
}
