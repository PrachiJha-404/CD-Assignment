%{
/*
 * PE1: Lexical Analyzer for C using FLEX
 * Recognizes all valid C tokens and prints them with type and lexeme.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int line_num = 1;
int col_num  = 1;
long token_count = 0;

/* Print a token record */
void print_token(const char *type, const char *lexeme) {
    token_count++;
    printf("%-25s : %s\n", type, lexeme);
}
%}

/* ── Options ─────────────────────────────────────────────────────────── */
%option noyywrap
%option yylineno

/* ── Definitions (named patterns) ────────────────────────────────────── */
DIGIT        [0-9]
NONZERO      [1-9]
OCTAL_DIGIT  [0-7]
HEX_DIGIT    [0-9a-fA-F]
LETTER       [a-zA-Z_]
ALNUM        [a-zA-Z0-9_]

/* Integer suffixes */
INT_SUFFIX   ([uU]?[lL]{0,2}|[lL]{0,2}[uU]?)

/* Decimal / Octal / Hex / Binary integer literals */
DEC_INT      {NONZERO}{DIGIT}*{INT_SUFFIX}?
OCT_INT      0{OCTAL_DIGIT}*{INT_SUFFIX}?
HEX_INT      0[xX]{HEX_DIGIT}+{INT_SUFFIX}?

/* Floating-point */
FLOAT_SUFFIX [fFlL]
EXP          [eE][+-]?{DIGIT}+
FLOAT1       {DIGIT}+{EXP}{FLOAT_SUFFIX}?
FLOAT2       {DIGIT}*"."{DIGIT}+({EXP})?{FLOAT_SUFFIX}?
FLOAT3       {DIGIT}+"."{DIGIT}*({EXP})?{FLOAT_SUFFIX}?
FLOAT_LIT    {FLOAT1}|{FLOAT2}|{FLOAT3}

/* Hex float (C99) */
HEX_EXP      [pP][+-]?{DIGIT}+
HEX_FLOAT    0[xX]({HEX_DIGIT}+"."|{HEX_DIGIT}*"."{HEX_DIGIT}+){HEX_EXP}{FLOAT_SUFFIX}?

/* Character and string escape sequences */
ESCAPE       \\(['"\\?abfnrtv]|{OCTAL_DIGIT}{1,3}|x{HEX_DIGIT}+|0)

/* Identifiers */
IDENT        {LETTER}{ALNUM}*

%%

 /* ─── Whitespace & Newlines ─────────────────────────────────────────── */
\n           { line_num++; col_num = 1; }
[ \t\r\f\v]+ { col_num += yyleng; }

 /* ─── Single-line Comments ──────────────────────────────────────────── */
"//"[^\n]*   { print_token("COMMENT_LINE", yytext); }

 /* ─── Multi-line Comments ───────────────────────────────────────────── */
"/*"([^*]|\*+[^/])*\*+"/"  { print_token("COMMENT_BLOCK", yytext); }

 /* ─── Preprocessor Directives ───────────────────────────────────────── */
^[ \t]*"#"[^\n]*  { print_token("PREPROCESSOR", yytext); }

 /* ─── Keywords ──────────────────────────────────────────────────────── */
"auto"       { print_token("KW_AUTO",       yytext); }
"break"      { print_token("KW_BREAK",      yytext); }
"case"       { print_token("KW_CASE",       yytext); }
"char"       { print_token("KW_CHAR",       yytext); }
"const"      { print_token("KW_CONST",      yytext); }
"continue"   { print_token("KW_CONTINUE",   yytext); }
"default"    { print_token("KW_DEFAULT",    yytext); }
"do"         { print_token("KW_DO",         yytext); }
"double"     { print_token("KW_DOUBLE",     yytext); }
"else"       { print_token("KW_ELSE",       yytext); }
"enum"       { print_token("KW_ENUM",       yytext); }
"extern"     { print_token("KW_EXTERN",     yytext); }
"float"      { print_token("KW_FLOAT",      yytext); }
"for"        { print_token("KW_FOR",        yytext); }
"goto"       { print_token("KW_GOTO",       yytext); }
"if"         { print_token("KW_IF",         yytext); }
"inline"     { print_token("KW_INLINE",     yytext); }
"int"        { print_token("KW_INT",        yytext); }
"long"       { print_token("KW_LONG",       yytext); }
"register"   { print_token("KW_REGISTER",   yytext); }
"restrict"   { print_token("KW_RESTRICT",   yytext); }
"return"     { print_token("KW_RETURN",     yytext); }
"short"      { print_token("KW_SHORT",      yytext); }
"signed"     { print_token("KW_SIGNED",     yytext); }
"sizeof"     { print_token("KW_SIZEOF",     yytext); }
"static"     { print_token("KW_STATIC",     yytext); }
"struct"     { print_token("KW_STRUCT",     yytext); }
"switch"     { print_token("KW_SWITCH",     yytext); }
"typedef"    { print_token("KW_TYPEDEF",    yytext); }
"union"      { print_token("KW_UNION",      yytext); }
"unsigned"   { print_token("KW_UNSIGNED",   yytext); }
"void"       { print_token("KW_VOID",       yytext); }
"volatile"   { print_token("KW_VOLATILE",   yytext); }
"while"      { print_token("KW_WHILE",      yytext); }
"_Bool"      { print_token("KW__BOOL",      yytext); }
"_Complex"   { print_token("KW__COMPLEX",   yytext); }
"_Imaginary" { print_token("KW__IMAGINARY", yytext); }

 /* ─── Identifiers ───────────────────────────────────────────────────── */
{IDENT}      { print_token("IDENTIFIER",    yytext); }

 /* ─── Numeric Literals ──────────────────────────────────────────────── */
{HEX_FLOAT}  { print_token("CONST_HEX_FLOAT", yytext); }
{FLOAT_LIT}  { print_token("CONST_FLOAT",   yytext); }
{HEX_INT}    { print_token("CONST_HEX_INT", yytext); }
{OCT_INT}    { print_token("CONST_OCT_INT", yytext); }
{DEC_INT}    { print_token("CONST_DEC_INT", yytext); }

 /* ─── Character Literals ────────────────────────────────────────────── */
L?'({ESCAPE}|[^'\\])+'   { print_token("CONST_CHAR", yytext); }

 /* ─── String Literals ───────────────────────────────────────────────── */
L?\"({ESCAPE}|[^"\\])*\"  { print_token("CONST_STRING", yytext); }

 /* ─── Operators ─────────────────────────────────────────────────────── */
"..."        { print_token("OP_ELLIPSIS",   yytext); }
">>="        { print_token("OP_SHR_ASSIGN", yytext); }
"<<="        { print_token("OP_SHL_ASSIGN", yytext); }
"+="         { print_token("OP_ADD_ASSIGN", yytext); }
"-="         { print_token("OP_SUB_ASSIGN", yytext); }
"*="         { print_token("OP_MUL_ASSIGN", yytext); }
"/="         { print_token("OP_DIV_ASSIGN", yytext); }
"%="         { print_token("OP_MOD_ASSIGN", yytext); }
"&="         { print_token("OP_AND_ASSIGN", yytext); }
"^="         { print_token("OP_XOR_ASSIGN", yytext); }
"|="         { print_token("OP_OR_ASSIGN",  yytext); }
">>"         { print_token("OP_SHR",        yytext); }
"<<"         { print_token("OP_SHL",        yytext); }
"++"         { print_token("OP_INC",        yytext); }
"--"         { print_token("OP_DEC",        yytext); }
"->"         { print_token("OP_ARROW",      yytext); }
"&&"         { print_token("OP_LOGICAL_AND",yytext); }
"||"         { print_token("OP_LOGICAL_OR", yytext); }
"<="         { print_token("OP_LE",         yytext); }
">="         { print_token("OP_GE",         yytext); }
"=="         { print_token("OP_EQ",         yytext); }
"!="         { print_token("OP_NEQ",        yytext); }
";"          { print_token("OP_SEMICOLON",  yytext); }
"{"          { print_token("OP_LBRACE",     yytext); }
"}"          { print_token("OP_RBRACE",     yytext); }
","          { print_token("OP_COMMA",      yytext); }
":"          { print_token("OP_COLON",      yytext); }
"="          { print_token("OP_ASSIGN",     yytext); }
"("          { print_token("OP_LPAREN",     yytext); }
")"          { print_token("OP_RPAREN",     yytext); }
"["          { print_token("OP_LBRACKET",   yytext); }
"]"          { print_token("OP_RBRACKET",   yytext); }
"."          { print_token("OP_DOT",        yytext); }
"&"          { print_token("OP_AMP",        yytext); }
"!"          { print_token("OP_LNOT",       yytext); }
"~"          { print_token("OP_BNOT",       yytext); }
"-"          { print_token("OP_MINUS",      yytext); }
"+"          { print_token("OP_PLUS",       yytext); }
"*"          { print_token("OP_STAR",       yytext); }
"/"          { print_token("OP_DIV",        yytext); }
"%"          { print_token("OP_MOD",        yytext); }
"<"          { print_token("OP_LT",         yytext); }
">"          { print_token("OP_GT",         yytext); }
"^"          { print_token("OP_XOR",        yytext); }
"|"          { print_token("OP_BOR",        yytext); }
"?"          { print_token("OP_TERNARY",    yytext); }
"#"          { print_token("OP_HASH",       yytext); }
"##"         { print_token("OP_HASHHASH",   yytext); }

 /* ─── Unknown / Error ───────────────────────────────────────────────── */
.            { fprintf(stderr, "LEXICAL_ERROR (line %d): unrecognized character '%s'\n",
                       line_num, yytext); }

%%

int main(int argc, char *argv[]) {
    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (!f) { perror(argv[1]); return 1; }
        yyin = f;
    }
    printf("%-25s   %s\n", "TOKEN_TYPE", "LEXEME");
    printf("%s\n", "------------------------------------------------------------");
    yylex();
    printf("------------------------------------------------------------\n");
    printf("Total tokens: %ld\n", token_count);
    return 0;
}
