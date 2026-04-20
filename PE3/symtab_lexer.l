%{
#include "symtab.h"
#include "symtab_parser.tab.h"
#include <string.h>

int yycolumn = 1;
#define YY_USER_ACTION \
    yylloc.first_line = yylloc.last_line = yylineno; \
    yylloc.first_column = yycolumn; \
    yylloc.last_column  = yycolumn + yyleng - 1; \
    yycolumn += yyleng;
%}

%option noyywrap yylineno

DIGIT  [0-9]
LETTER [a-zA-Z_]
ALNUM  [a-zA-Z0-9_]
EXP    [eE][+-]?{DIGIT}+
FLOAT  ({DIGIT}+{EXP}|{DIGIT}*"."{DIGIT}+({EXP})?|{DIGIT}+"."{DIGIT}*({EXP})?)[fFlL]?
INT_S  ([uU]?[lL]{0,2}|[lL]{0,2}[uU]?)

%%
[ \t\r\f]+                        { }
\n                                { yycolumn = 1; }
"//"[^\n]*                        { }
"/*"([^*]|\*+[^/])*\*+"/"         { }

"auto"                            { return AUTO;      }
"static"                          { return STATIC;    }
"extern"                          { return EXTERN;    }
"register"                        { return REGISTER;  }
"typedef"                         { return TYPEDEF;   }
"struct"                          { return STRUCT;    }
"union"                           { return UNION;     }
"enum"                            { return ENUM;      }
"unsigned"                        { return UNSIGNED;  }
"signed"                          { return SIGNED;    }
"long"                            { return LONG;      }
"short"                           { return SHORT;     }
"int"                             { return INT;       }
"float"                           { return FLOAT_T;   }
"char"                            { return CHAR_T;    }
"double"                          { return DOUBLE_T;  }
"void"                            { return VOID_T;    }
"if"                              { return IF;        }
"else"                            { return ELSE;      }
"while"                           { return WHILE;     }
"do"                              { return DO;        }
"for"                             { return FOR;       }
"switch"                          { return SWITCH;    }
"case"                            { return CASE;      }
"default"                         { return DEFAULT;   }
"break"                           { return BREAK;     }
"continue"                        { return CONTINUE;  }
"return"                          { return RETURN;    }
"sizeof"                          { return SIZEOF;    }

{DIGIT}+{INT_S}?                  { yylval.sval = strdup(yytext); return NUM;     }
{FLOAT}                           { yylval.sval = strdup(yytext); return NUM;     }
'([^'\\]|\\.)'                    { yylval.sval = strdup(yytext); return NUM;     }
\"([^"\\]|\\.)*\"                 { yylval.sval = strdup(yytext); return STR_LIT; }
{LETTER}{ALNUM}*                  { yylval.sval = strdup(yytext); return ID;      }

"=="                              { return EQ;         }
"!="                              { return NEQ;        }
"<="                              { return LE;         }
">="                              { return GE;         }
"&&"                              { return AND;        }
"||"                              { return OR;         }
"++"                              { return INC;        }
"--"                              { return DEC;        }
"+="                              { return ADD_ASSIGN; }
"-="                              { return SUB_ASSIGN; }
"*="                              { return MUL_ASSIGN; }
"/="                              { return DIV_ASSIGN; }
"%="                              { return MOD_ASSIGN; }
"->"                              { return ARROW;      }
"<"                               { return LT;         }
">"                               { return GT;         }
"="                               { return ASSIGN;     }
"+"                               { return PLUS;       }
"-"                               { return MINUS;      }
"*"                               { return STAR;       }
"/"                               { return SLASH;      }
"%"                               { return MOD;        }
"!"                               { return NOT;        }
"&"                               { return AMP;        }
"("                               { return LPAREN;     }
")"                               { return RPAREN;     }
"{"                               { return LBRACE;     }
"}"                               { return RBRACE;     }
"["                               { return LBRACKET;   }
"]"                               { return RBRACKET;   }
";"                               { return SEMICOLON;  }
","                               { return COMMA;      }
":"                               { return COLON;      }
"."                               { return DOT;        }
.                                 { }
%%
