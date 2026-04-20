%{
#include "eval_parser.tab.h"
#include <string.h>
%}
%option noyywrap yylineno

DIGIT  [0-9]
LETTER [a-zA-Z_]
ALNUM  [a-zA-Z0-9_]
FLOAT  {DIGIT}*"."{DIGIT}+([eE][+-]?{DIGIT}+)?

%%
[ \t\r\n]+   { }
"//"[^\n]*   { }

"int"        { return TINT;   }
"float"      { return TFLOAT; }
"double"     { return TDOUBLE;}
"char"       { return TCHAR;  }

{DIGIT}+"."{DIGIT}*  { yylval.dval = atof(yytext); return FNUM; }
{FLOAT}              { yylval.dval = atof(yytext); return FNUM; }
{DIGIT}+             { yylval.ival = atoi(yytext); return INUM; }

{LETTER}{ALNUM}*     { yylval.sval = strdup(yytext); return ID; }

"=="   { return EQ;  }
"!="   { return NEQ; }
"<="   { return LE;  }
">="   { return GE;  }
"&&"   { return AND; }
"||"   { return OR;  }
"="    { return ASSIGN; }
"+"    { return PLUS;   }
"-"    { return MINUS;  }
"*"    { return STAR;   }
"/"    { return SLASH;  }
"%"    { return MOD;    }
"<"    { return LT;     }
">"    { return GT;     }
"!"    { return NOT;    }
"("    { return LPAREN; }
")"    { return RPAREN; }
","    { return COMMA;  }
";"    { return SEMI;   }
.      { fprintf(stderr,"Unknown char: %s\n",yytext); }
%%
