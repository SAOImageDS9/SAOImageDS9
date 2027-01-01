%{
%}
#include def.tin

#include string.tin

%start command

%token MASK_
%token NEW_
%token SLICE_

%%

# XPA/SAMP only. Options in any order before the file name: new, slice
# and mask as for the other image commands. No quote characters in
# comments here: taccle reads each line as a Tcl list.
command : tiff 
 ;

tiff : opts {TIFFCmdLoad {} $1}
 | opts STRING_ {TIFFCmdLoad $2 $1}
 ;

opts : {set _ {}}
 | opts opt {set _ [concat $1 $2]}
 ;

opt : NEW_ {CreateFrame; set _ {}}
 | SLICE_ {set _ slice}
 | MASK_ {set _ mask}
 ;

%%

proc tiff::yyerror {msg} {
     variable yycnt
     variable yy_current_buffer
     variable index_

     ParserError $msg $yycnt $yy_current_buffer $index_
}
