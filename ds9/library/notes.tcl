#  Copyright (C) 1999-2021
#  Smithsonian Astrophysical Observatory, Cambridge, MA, USA
#  For conditions of distribution and use, see copyright notice in "copyright"

package provide DS9 1.0


proc NotesDef {} {
    global ds9notes

    set ds9notes {}
}

proc DisplayNotes {} {
    EditTextDialog notes Notes 80 20 ds9notes
}

# take what has been typed into an open Notes window
proc NotesSync {} {
    global notes
    global ds9notes

    if {[info exists notes(top)] && [winfo exists $notes(top)]} {
	set ds9notes [$notes(text) get 1.0 end-1c]
    }
}

# end the notebook with a newline, so an append starts its own line
proc NotesEndLine {} {
    global ds9notes

    if {$ds9notes != {} && [string index $ds9notes end] != "\n"} {
	append ds9notes "\n"
    }
}

proc ProcessNotesCmd {varname iname {safemode 0}} {
    upvar $varname var
    upvar $iname i

    global parse
    set hadSafeMode [info exists parse(safemode)]
    if {$hadSafeMode} {
	set oldSafeMode $parse(safemode)
    }
    set parse(safemode) $safemode

    set code [catch {
	notes::YY_FLUSH_BUFFER
	notes::yy_scan_string [lrange $var $i end]
	notes::yyparse
	incr i [expr $notes::yycnt-1]
    } result]

    if {$hadSafeMode} {
	set parse(safemode) $oldSafeMode
    } else {
	unset parse(safemode)
    }
    if {$code} {
	return -code $code $result
    }
    return $result
}

proc ProcessSendNotesCmd {proc id param {sock {}} {fn {}}} {
    global ds9notes

    NotesSync
    $proc $id "$ds9notes\n"
}

proc NotesCmdAppend {str} {
    global ds9notes

    NotesSync
    NotesEndLine
    append ds9notes "$str\n"
    DisplayNotes
}

proc NotesCmdInsert {str} {
    global ds9notes

    NotesSync
    set ds9notes "$str\n$ds9notes"
    DisplayNotes
}

proc NotesCmdClear {} {
    global ds9notes

    set ds9notes {}
    DisplayNotes
}

proc NotesCmdLoad {fn} {
    global ds9notes

    global parse
    if {[info exists parse(safemode)] && $parse(safemode)} {
	Error [msgcat::mc {Command not allowed}]
	return
    }

    if {$fn != {}} {
	if {[catch {set ch [open "$fn" r]}]} {
	    Error [msgcat::mc {An error has occurred while loading}]
	    return
	}
	set ds9notes [read $ch]
	close $ch

	DisplayNotes
    }
}

proc NotesCmdSave {fn} {
    global ds9notes

    NotesSync
    if {$fn != {}} {
	if {[catch {set ch [open "$fn" w]}]} {
	    Error [msgcat::mc {An error has occurred while saving}]
	    return
	}
	puts $ch $ds9notes
	close $ch
    }
}
