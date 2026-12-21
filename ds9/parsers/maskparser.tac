%{
%}
#include def.tin

#include coordsys.tin
#include wcssys.tin
#include numeric.tin
#include string.tin
#include blend.tin
#include yesno.tin

%start command

%token BLEND_
%token CLEAR_
%token CLOSE_
%token DELETE_
%token DOWN_
%token LOAD_
%token LOGICALAND_
%token MARK_
%token NAN_
%token NONNAN_
%token NONZERO_
%token OPEN_
%token RANGE_
%token SYSTEM_
%token TRANSPARENCY_
%token UP_
%token VIEW_
%token ZERO_

%%

#include coordsys.trl
#include wcssys.trl
#include numeric.trl
#include blend.trl
#include yesno.trl

command : mask 
 | mask {global ds9; if {!$ds9(init)} {YYERROR} else {yyclearin; YYACCEPT}} STRING_
 ;

mask : {global parse; set parse(result) mask}
 | OPEN_
 | LOAD_ STRING_ {Open $2 fits mask {} wcs}
 | CLOSE_ {MaskDestroyDialog}
 | CLEAR_ {MaskClear}
 | COLOR_ STRING_ {ProcessCmdSetColor mask color $2 MaskColor}
 | MARK_ mark {MaskSetMark $2}
 | RANGE_ numeric numeric {ProcessCmdSet2 mask low $2 high $3 MaskRange}
 | SYSTEM_ system
 | TRANSPARENCY_ numeric {ProcessCmdSet mask transparency $2 MaskTransparency}
# backward compatibility
 | MARK_ INT_ {ProcessCmdSet mask mark $2 MaskMark}
 | BLEND_ blend {ProcessCmdSet mask blend $2 MaskBlend}
# one loaded mask, 1-based in load order
 | INT_ COLOR_ STRING_ {if {[CheckColor $3]} {MaskIndexedCmd $1 color $3}}
 | INT_ MARK_ mark {MaskIndexedCmd $1 mark $3}
 | INT_ RANGE_ numeric numeric {MaskIndexedCmd $1 range [list $3 $4]}
 | INT_ VIEW_ yesno {MaskIndexedCmd $1 view $3}
 | INT_ DELETE_ {MaskIndexedCmd $1 delete {}}
 | INT_ UP_ {MaskIndexedCmd $1 up {}}
 | INT_ DOWN_ {MaskIndexedCmd $1 down {}}
 ;

mark : ZERO_ {set _ zero}
 | NONZERO_ {set _ nonzero}
 | NAN_ {set _ nan}
 | NONNAN_ {set _ nonnan}
 | RANGE_ {set _ range}
 | LOGICALAND_ {set _ logicaland}
 | LOGICALAND_ INT_ {set _ [list logicaland $2]}
 ;

system : coordsys {ProcessCmdSet mask system $1 MaskSystem}
 | wcssys {ProcessCmdSet mask system $1 MaskSystem}
 ;

%%

proc mask::yyerror {msg} {
     variable yycnt
     variable yy_current_buffer
     variable index_

     ParserError $msg $yycnt $yy_current_buffer $index_
}
