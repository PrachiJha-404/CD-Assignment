%{
#include "ast.h"
#include "a2.tab.h"
#include <string.h>
%}
%option noyywrap yylineno

DIGIT   [0-9]
LETTER  [a-zA-Z_]
ALNUM   [a-zA-Z0-9_]
FLOAT   {DIGIT}*"."{DIGIT}+([eE][+-]?{DIGIT}+)?

%%

[ \t\r\n]+          { }
"//"[^\n]*          { }

"if"                { return IF;    }
"else"              { return ELSE;  }
"do"                { return DO;    }
"while"             { return WHILE; }

{DIGIT}+"."{DIGIT}* { yylval.sval = strdup(yytext); return FNUM; }
{FLOAT}             { yylval.sval = strdup(yytext); return FNUM; }
{DIGIT}+            { yylval.sval = strdup(yytext); return INUM; }

{LETTER}{ALNUM}*    { yylval.sval = strdup(yytext); return ID;   }

"<="    { yylval.sval = strdup(yytext); return REL; }
">="    { yylval.sval = strdup(yytext); return REL; }
"=="    { yylval.sval = strdup(yytext); return REL; }
"!="    { yylval.sval = strdup(yytext); return REL; }
"<"     { yylval.sval = strdup(yytext); return REL; }
">"     { yylval.sval = strdup(yytext); return REL; }

"="     { return ASSIGN;  }
"+"     { return PLUS;    }
"-"     { return MINUS;   }
"*"     { return STAR;    }
"/"     { return SLASH;   }
"%"     { return MOD;     }
"("     { return LPAREN;  }
")"     { return RPAREN;  }
"{"     { return LBRACE;  }
"}"     { return RBRACE;  }
";"     { return SEMI;    }

.       { fprintf(stderr, "Unknown char '%s' at line %d\n", yytext, yylineno); }

%%
