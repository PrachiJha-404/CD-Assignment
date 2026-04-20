%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── temporary generator ── */
static int tmp_count = 0;

char *new_temp(void) {
    char buf[16];
    snprintf(buf, sizeof buf, "t%d", tmp_count++);
    return strdup(buf);
}

/* emit a quadruple: (op, arg1, arg2, result) */
void emit(const char *op, const char *a1, const char *a2, const char *res) {
    printf("(%s, %s, %s, %s)\n", op, a1 ? a1 : "-", a2 ? a2 : "-", res);
}

void yyerror(const char *s) { fprintf(stderr, "Error: %s\n", s); }
int  yylex(void);
%}

%union {
    char *sval;
}

%token <sval> ID INUM FNUM
%token ASSIGN PLUS MINUS STAR SLASH MOD LPAREN RPAREN SEMI

%type  <sval> expr term factor stmt_list stmt

%left  PLUS MINUS
%left  STAR SLASH MOD
%right UMINUS

%%

program
    : stmt_list
    ;

stmt_list
    : stmt_list stmt
    | stmt
    ;

stmt
    : ID ASSIGN expr SEMI {
          emit("=", $3, NULL, $1);
          free($3);
          /* $1 owned by lexer strdup; keep for emit already done */
      }
    ;

expr
    : expr PLUS term  {
          char *t = new_temp();
          emit("+", $1, $3, t);
          free($1); free($3);
          $$ = t;
      }
    | expr MINUS term {
          char *t = new_temp();
          emit("-", $1, $3, t);
          free($1); free($3);
          $$ = t;
      }
    | term            { $$ = $1; }
    ;

term
    : term STAR factor  {
          char *t = new_temp();
          emit("*", $1, $3, t);
          free($1); free($3);
          $$ = t;
      }
    | term SLASH factor {
          char *t = new_temp();
          emit("/", $1, $3, t);
          free($1); free($3);
          $$ = t;
      }
    | term MOD factor   {
          char *t = new_temp();
          emit("%", $1, $3, t);
          free($1); free($3);
          $$ = t;
      }
    | factor            { $$ = $1; }
    ;

factor
    : LPAREN expr RPAREN { $$ = $2; }
    | MINUS factor %prec UMINUS {
          char *t = new_temp();
          emit("uminus", $2, NULL, t);
          free($2);
          $$ = t;
      }
    | ID    { $$ = $1; }
    | INUM  { $$ = $1; }
    | FNUM  { $$ = $1; }
    ;

%%

int main(void) {
    printf("=== PE6: Three-Address IC (Quadruple Format) ===\n\n");
    yyparse();
    return 0;
}
