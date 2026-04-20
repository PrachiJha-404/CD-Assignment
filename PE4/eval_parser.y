%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SYM 256

typedef struct {
    char  name[64];
    char  type[16];
    double value;
    int   initialized;
} Symbol;

Symbol sym_table[MAX_SYM];
int sym_count = 0;

Symbol *lookup(const char *name) {
    for (int i = 0; i < sym_count; i++)
        if (strcmp(sym_table[i].name, name) == 0)
            return &sym_table[i];
    return NULL;
}

Symbol *declare(const char *name, const char *type) {
    if (lookup(name)) return lookup(name);
    strcpy(sym_table[sym_count].name, name);
    strcpy(sym_table[sym_count].type, type);
    sym_table[sym_count].value = 0;
    sym_table[sym_count].initialized = 0;
    return &sym_table[sym_count++];
}

void print_table() {
    printf("\n%-15s %-8s %-10s\n", "Name", "Type", "Value");
    printf("%-15s %-8s %-10s\n",  "----", "----", "-----");
    for (int i = 0; i < sym_count; i++) {
        if (sym_table[i].initialized)
            printf("%-15s %-8s %-10.4g\n", sym_table[i].name,
                   sym_table[i].type, sym_table[i].value);
        else
            printf("%-15s %-8s %-10s\n", sym_table[i].name,
                   sym_table[i].type, "uninitialized");
    }
}

extern int yylineno;
extern char *yytext;
void yyerror(const char *msg);
int yylex(void);

char cur_type[16] = "int";
%}

%union {
    double dval;
    char  *sval;
}

%token <sval> ID
%token <dval> NUM
%token INT FLOAT

%type <dval> expr

%right '='
%left '+' '-'
%left '*' '/'

%%

program:
    stmt_list { print_table(); }
    ;

stmt_list:
    /* empty */
    | stmt_list stmt
    ;

stmt:
    decl_stmt
    | assign_stmt
    ;

decl_stmt:
    type id_list ';'
    ;

type:
    INT   { strcpy(cur_type,"int"); }
    | FLOAT { strcpy(cur_type,"float"); }
    ;

id_list:
    id_item
    | id_list ',' id_item
    ;

id_item:
    ID              { declare($1, cur_type); free($1); }
    | ID '=' expr   {
        Symbol *s = declare($1, cur_type);
        s->value = $3;
        s->initialized = 1;
        free($1);
    }
    ;

assign_stmt:
    ID '=' expr ';' {
        Symbol *s = lookup($1);
        if (!s) {
            fprintf(stderr, "Error: variable '%s' not declared\n", $1);
        } else {
            s->value = $3;
            s->initialized = 1;
            printf("%s = %.4g\n", $1, s->value);
        }
        free($1);
    }
    ;

expr:
    expr '+' expr   { $$ = $1 + $3; }
    | expr '-' expr { $$ = $1 - $3; }
    | expr '*' expr { $$ = $1 * $3; }
    | expr '/' expr {
        if ($3 == 0) { fprintf(stderr, "Error: division by zero\n"); $$ = 0; }
        else $$ = $1 / $3;
    }
    | '(' expr ')'  { $$ = $2; }
    | ID            {
        Symbol *s = lookup($1);
        if (!s) { fprintf(stderr, "Error: variable '%s' not declared\n", $1); $$ = 0; }
        else if (!s->initialized) { fprintf(stderr, "Warning: '%s' used uninitialized\n", $1); $$ = 0; }
        else $$ = s->value;
        free($1);
    }
    | NUM           { $$ = $1; }
    ;

%%

void yyerror(const char *msg) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, msg);
}

int main() {
    yyparse();
    return 0;
}
