%option yylineno

%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
%}

%x AUX_CODE

digit       [0-9]
letter      [a-zA-Z]
id          {letter}({letter}|{digit}|_)*
float       {digit}+"."{digit}+([eE][-+]?{digit}+)?
integer     {digit}+

%%
"%{"                { BEGIN(AUX_CODE); return AUXCODE_START; }
<AUX_CODE>"%}"      { BEGIN(INITIAL); return AUXCODE_END; }
<AUX_CODE>[^%\n]+   { yylval.str = strdup(yytext); return AUX_TEXT; }
<AUX_CODE>\n        { yylval.str = strdup("\n"); return AUX_TEXT; }
<AUX_CODE>.         { yylval.str = strdup(yytext); return AUX_TEXT; }

"scalar"            { return SCALAR; }
"vector"            { return VECTOR; }
"set_color"         { return SET_COLOR; }
"draw_vector"       { return DRAW_VECTOR; }

{float}             { yylval.fval = atof(yytext); return NUMBER; }
{integer}           { yylval.fval = atof(yytext); return NUMBER; }

"="                 { return '='; }
"+"                 { return '+'; }
"-"                 { return '-'; }
"*"                 { return '*'; }
"."                 { return '.'; }
";"                 { return ';'; }
"/"                 { return '/'; }
","                 { return ','; }
"("                 { return '('; }
")"                 { return ')'; }
"{"                 { return '{'; }
"}"                 { return '}'; }
"["                 { return '['; }
"]"                 { return ']'; }
"if"                { return IF; }
"else"              { return ELSE; }
"while"             { return WHILE; }
"for"               { return FOR; }
"cross"             { return CROSS; }

{id}                { yylval.str = strdup(yytext); return IDENTIFIER; }

[ \t\r\n]+          ;  // Skip whitespace
.                   { printf("Unknown character: %s\n", yytext); }

%%
int yywrap() { return 1; }
