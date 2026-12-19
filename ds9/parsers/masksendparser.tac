%{
%}
#include def.tin

#include numeric.tin

%start masksend

%token BLEND_
%token COLOR_
%token COUNT_
%token FILE_
%token MARK_
%token RANGE_
%token SYSTEM_
%token TRANSPARENCY_
%token VIEW_

%%

masksend : COLOR_ {ProcessSendCmdGet mask color}
 | MARK_ {ProcessSendCmdGet mask mark}
 | RANGE_ {ProcessSendCmdGet2 mask low high}
 | SYSTEM_ {ProcessSendCmdGet mask system}
 | TRANSPARENCY_ {ProcessSendCmdGet mask transparency}
 | BLEND_ {ProcessSendCmdGet mask blend}
 | COUNT_ {ProcessSendMaskIndexed count {}}
# one loaded mask, 1-based in load order
 | COLOR_ INT_ {ProcessSendMaskIndexed color $2}
 | MARK_ INT_ {ProcessSendMaskIndexed mark $2}
 | RANGE_ INT_ {ProcessSendMaskIndexed range $2}
 | VIEW_ INT_ {ProcessSendMaskIndexed view $2}
 | FILE_ INT_ {ProcessSendMaskIndexed file $2}
 ;

%%

proc masksend::yyerror {msg} {
     variable yycnt
     variable yy_current_buffer
     variable index_

     ParserError $msg $yycnt $yy_current_buffer $index_
}
