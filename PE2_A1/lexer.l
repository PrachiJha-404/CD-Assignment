%{
#include "parser.tab.h"
#include <stdio.h>
int line_no = 1;
%}

%%
"int"       { return INT; }
"float"     { return FLOAT; }
"char"      { return CHAR; }
"double"    { return DOUBLE; }
"if"        { return IF; }
"else"      { return ELSE; }
"do"        { return DO; }
"while"     { return WHILE; }

[a-zA-Z_][a-zA-Z0-9_]* { return ID; }
[0-9]+(\.[0-9]+)?      { return NUM; }

"=="|"!="|"<="|">="|"<"|">" { return RELOP; }

"+" |
"-" |
"*" |
"/" |
"=" |
"," |
";" |
"(" |
")" |
"{" |
"}" { return yytext[0]; }

\n          { line_no++; }
[ \t\r]+    ; /* skip whitespace and carriage returns */
.           { printf("Unknown character: %s on line %d\n", yytext, line_no); }

%%

int yywrap() { return 1; }