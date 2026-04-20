%{
#include <stdio.h>
#include <stdlib.h>

/* Handle file input */
extern FILE *yyin; 
void yyerror(const char *s);
int yylex();
%}

%token INT FLOAT CHAR DOUBLE ID NUM IF ELSE DO WHILE RELOP
/* Resolve the dangling else ambiguity */
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

/* Operator Precedence */
%left '+' '-'
%left '*' '/'

%%

program:
    translation_unit { printf("\n--- Syntax Validated Successfully! ---\n"); }
    ;

translation_unit:
    statement
    | translation_unit statement
    ;

statement:
    declaration
    | if_statement
    | dowhile_statement
    | assignment_stmt
    | compound_stmt
    ;

/* Multiple variable declarations (e.g., int x, y, z;) */
declaration:
    type declarator_list ';'
    ;

type:
    INT | FLOAT | CHAR | DOUBLE
    ;

declarator_list:
    ID
    | declarator_list ',' ID
    ;

/* Control Statements with support for nested blocks */
if_statement:
    IF '(' condition ')' statement %prec LOWER_THAN_ELSE
    | IF '(' condition ')' statement ELSE statement
    ;

dowhile_statement:
    DO compound_stmt WHILE '(' condition ')' ';'
    ;

compound_stmt:
    '{' translation_unit '}'
    | '{' '}'
    ;

/* Expressions and Assignments */
assignment_stmt:
    ID '=' expression ';'
    ;

condition:
    expression RELOP expression
    ;

expression:
    expression '+' expression
    | expression '-' expression
    | expression '*' expression
    | expression '/' expression
    | '(' expression ')'
    | ID
    | NUM
    ;

%%

/* Custom error reporting */
void yyerror(const char *s) {
    fprintf(stderr, "Syntax Error: %s\n", s);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        FILE *fp = fopen(argv[1], "r");
        if (fp) {
            yyin = fp;
            printf("Validating file: %s\n", argv[1]);
        } else {
            perror("Error opening file");
            return 1;
        }
    } else {
        printf("No file provided. Enter code manually (Press Ctrl+Z then Enter to finish):\n");
    }

    return yyparse();
}