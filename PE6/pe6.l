%{
#include "pe6.tab.h"
#include <string.h>
%}
%option noyywrap yylineno

DIGIT   [0-9]
LETTER  [a-zA-Z_]
ALNUM   [a-zA-Z0-9_]
FLOAT   {DIGIT}*"."{DIGIT}+([eE][+-]?{DIGIT}+)?

%%
[ \t\r\n]+            { /* skip whitespace */ }
"//"[^\n]*            { /* skip line comments */ }

{DIGIT}+"."{DIGIT}*   { yylval.sval = strdup(yytext); return FNUM; }
{FLOAT}               { yylval.sval = strdup(yytext); return FNUM; }
{DIGIT}+              { yylval.sval = strdup(yytext); return INUM; }
{LETTER}{ALNUM}*      { yylval.sval = strdup(yytext); return ID;   }

"="   { return ASSIGN; }
"+"   { return PLUS;   }
"-"   { return MINUS;  }
"*"   { return STAR;   }
"/"   { return SLASH;  }
"%"   { return MOD;    }
"("   { return LPAREN; }
")"   { return RPAREN; }
";"   { return SEMI;   }

.     { fprintf(stderr, "Unknown char '%s'\n", yytext); }
%%
