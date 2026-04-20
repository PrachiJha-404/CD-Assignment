%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

void yyerror(const char *s) { fprintf(stderr, "Parse error: %s\n", s); }
int  yylex(void);

static ASTNode *root = NULL;
%}

/* ── value types ── */
%union {
    char    *sval;
    ASTNode *node;
}

/* ── tokens ── */
%token <sval> ID INUM FNUM REL
%token IF ELSE DO WHILE
%token ASSIGN PLUS MINUS STAR SLASH MOD
%token LPAREN RPAREN LBRACE RBRACE SEMI

/* ── non-terminal types ── */
%type <node> program stmt_list stmt expr term factor cond

/* ── operator precedence ── */
%right ASSIGN
%left  PLUS MINUS
%left  STAR SLASH MOD
%right UMINUS

%%

program
    : stmt_list   { root = $1; }
    ;

/* left-recursive sequence: builds a right-leaning SEQ tree */
stmt_list
    : stmt_list stmt  { $$ = make_seq($1, $2); }
    | stmt            { $$ = $1;               }
    ;

stmt
    /* assignment */
    : ID ASSIGN expr SEMI
        { $$ = make_assign($1, $3); }

    /* if (C) {S} else {S} S  –– the trailing S is in the outer stmt_list */
    | IF LPAREN cond RPAREN LBRACE stmt_list RBRACE
      ELSE LBRACE stmt_list RBRACE
        { $$ = make_if($3, $6, $10); }

    /* do {S} while (C); */
    | DO LBRACE stmt_list RBRACE WHILE LPAREN cond RPAREN SEMI
        { $$ = make_dowhile($3, $7); }
    ;

/* C → T_ID rel T_ID */
cond
    : ID REL ID
        { $$ = make_cond($2, make_leaf(NODE_ID,$1), make_leaf(NODE_ID,$3)); }
    ;

expr
    : expr PLUS  term  { $$ = make_binop("+", $1, $3); }
    | expr MINUS term  { $$ = make_binop("-", $1, $3); }
    | term             { $$ = $1; }
    ;

term
    : term STAR  factor { $$ = make_binop("*", $1, $3); }
    | term SLASH factor { $$ = make_binop("/", $1, $3); }
    | term MOD   factor { $$ = make_binop("%", $1, $3); }
    | factor            { $$ = $1; }
    ;

factor
    : LPAREN expr RPAREN  { $$ = $2; }
    | MINUS factor %prec UMINUS { $$ = make_unary($2); }
    | ID    { $$ = make_leaf(NODE_ID,  $1); }
    | INUM  { $$ = make_leaf(NODE_NUM, $1); }
    | FNUM  { $$ = make_leaf(NODE_NUM, $1); }
    ;

%%

int main(void) {
    printf("=== Assignment 2: AST + Three-Address IC (if-else / do-while) ===\n\n");
    yyparse();

    if (root) {
        printf("──────────────────────────────────\n");
        printf("Abstract Syntax Tree:\n");
        printf("──────────────────────────────────\n");
        print_ast(root, 0);

        printf("\n──────────────────────────────────\n");
        printf("Intermediate Code (Quadruples):\n");
        printf("──────────────────────────────────\n");
        gen_ic(root);
    }
    return 0;
}
