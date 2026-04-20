%{
/*
 * PE3: Bison parser — builds a symbol table for a C-subset.
 */
#include "symtab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int   yylex(void);
extern int   yylineno;
extern int   yycolumn;
extern char *yytext;
extern FILE *yyin;
void yyerror(const char *s);

static Scope      *current_scope = NULL;
static const char *current_file  = "<stdin>";
static BaseType    cur_bt;
static StorageClass cur_sc;
static char        cur_type_buf[512];

/* All scopes accumulated for final print */
#define MAX_SCOPES 256
static Scope *all_scopes[MAX_SCOPES];
static int    scope_count = 0;

static int base_size(BaseType bt) {
    switch(bt) {
        case BT_CHAR:   return 1;
        case BT_INT:    return 4;
        case BT_FLOAT:  return 4;
        case BT_DOUBLE: return 8;
        default:        return -1;
    }
}

static void enter_scope(const char *name) {
    current_scope = scope_push(current_scope, name);
}

/* Pop scope but save it for printing at end */
static void leave_scope(void) {
    if (scope_count < MAX_SCOPES)
        all_scopes[scope_count++] = current_scope;
    current_scope = current_scope->parent;
}

static void print_all_saved_scopes(void) {
    for (int i = 0; i < scope_count; i++)
        sym_table_print(all_scopes[i]);
}
%}

%locations

%union {
    char *sval;
    int   ival;
}

%token <sval> ID NUM STR_LIT
%token INT FLOAT_T CHAR_T DOUBLE_T VOID_T UNSIGNED SIGNED LONG SHORT
%token AUTO STATIC EXTERN REGISTER TYPEDEF
%token STRUCT UNION ENUM SIZEOF
%token IF ELSE DO WHILE FOR SWITCH CASE DEFAULT BREAK RETURN CONTINUE
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET
%token SEMICOLON COMMA COLON DOT ARROW AMP
%token ASSIGN PLUS MINUS STAR SLASH MOD NOT
%token EQ NEQ LT GT LE GE AND OR INC DEC
%token ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN

%right ASSIGN ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%left  OR
%left  AND
%left  EQ NEQ
%left  LT GT LE GE
%left  PLUS MINUS
%left  STAR SLASH MOD
%right NOT UMINUS ADDR
%left  INC DEC
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%

program
    : { enter_scope("global"); }
      translation_unit
      { leave_scope(); print_all_saved_scopes(); }
    ;

translation_unit
    : /* empty */
    | translation_unit top_item
    ;

top_item
    : function_def
    | declaration
    | struct_or_union_spec SEMICOLON
    | enum_spec SEMICOLON
    | typedef_decl SEMICOLON
    ;

/* ── Storage class ─────────────────────────── */
storage_class_opt
    : /* empty */ { cur_sc = SC_NONE;     }
    | AUTO        { cur_sc = SC_AUTO;     }
    | STATIC      { cur_sc = SC_STATIC;   }
    | EXTERN      { cur_sc = SC_EXTERN;   }
    | REGISTER    { cur_sc = SC_REGISTER; }
    ;

/* ── Type specifiers (handles unsigned, long, etc.) ─ */
type_spec
    : INT        { cur_bt = BT_INT;    strcpy(cur_type_buf,"int");    }
    | FLOAT_T    { cur_bt = BT_FLOAT;  strcpy(cur_type_buf,"float");  }
    | CHAR_T     { cur_bt = BT_CHAR;   strcpy(cur_type_buf,"char");   }
    | DOUBLE_T   { cur_bt = BT_DOUBLE; strcpy(cur_type_buf,"double"); }
    | VOID_T     { cur_bt = BT_VOID;   strcpy(cur_type_buf,"void");   }
    | UNSIGNED INT    { cur_bt = BT_INT;  strcpy(cur_type_buf,"unsigned int"); }
    | UNSIGNED CHAR_T { cur_bt = BT_CHAR; strcpy(cur_type_buf,"unsigned char");}
    | UNSIGNED LONG INT { cur_bt=BT_INT;  strcpy(cur_type_buf,"unsigned long int"); }
    | UNSIGNED LONG LONG INT { cur_bt=BT_INT; strcpy(cur_type_buf,"unsigned long long"); }
    | UNSIGNED LONG   { cur_bt=BT_INT;  strcpy(cur_type_buf,"unsigned long"); }
    | SIGNED INT      { cur_bt=BT_INT;  strcpy(cur_type_buf,"signed int");    }
    | LONG INT        { cur_bt=BT_INT;  strcpy(cur_type_buf,"long int");       }
    | LONG LONG       { cur_bt=BT_INT;  strcpy(cur_type_buf,"long long");      }
    | LONG LONG INT   { cur_bt=BT_INT;  strcpy(cur_type_buf,"long long int");  }
    | LONG DOUBLE_T   { cur_bt=BT_DOUBLE; strcpy(cur_type_buf,"long double");  }
    | SHORT INT       { cur_bt=BT_INT;  strcpy(cur_type_buf,"short int");      }
    | SHORT           { cur_bt=BT_INT;  strcpy(cur_type_buf,"short");          }
    | LONG            { cur_bt=BT_INT;  strcpy(cur_type_buf,"long");           }
    | UNSIGNED        { cur_bt=BT_INT;  strcpy(cur_type_buf,"unsigned");       }
    | SIGNED          { cur_bt=BT_INT;  strcpy(cur_type_buf,"signed");         }
    | struct_or_union_spec { cur_bt = BT_STRUCT; }
    | enum_spec            { cur_bt = BT_ENUM;   }
    ;

decl_specs
    : storage_class_opt type_spec
    ;

/* ── Variable declarations ───────────────────── */
declaration
    : decl_specs declarator_list SEMICOLON
    ;

declarator_list
    : declarator
    | declarator_list COMMA declarator
    ;

declarator
    : pointer_stars ID
        {
            char ts[512]; snprintf(ts,sizeof(ts),"%s *",cur_type_buf);
            sym_insert(current_scope,$2,KIND_VAR,cur_bt,ts,cur_sc,8,
                       @2.first_line,@2.first_column,current_file,NULL);
            free($2);
        }
    | ID array_suffix
        {
            char ts[512]; snprintf(ts,sizeof(ts),"%s[]",cur_type_buf);
            sym_insert(current_scope,$1,KIND_VAR,cur_bt,ts,cur_sc,-1,
                       @1.first_line,@1.first_column,current_file,NULL);
            free($1);
        }
    | ID ASSIGN expr
        {
            sym_insert(current_scope,$1,KIND_VAR,cur_bt,cur_type_buf,cur_sc,
                       base_size(cur_bt),
                       @1.first_line,@1.first_column,current_file,"<init>");
            free($1);
        }
    | ID
        {
            sym_insert(current_scope,$1,KIND_VAR,cur_bt,cur_type_buf,cur_sc,
                       base_size(cur_bt),
                       @1.first_line,@1.first_column,current_file,NULL);
            free($1);
        }
    ;

pointer_stars : STAR | pointer_stars STAR ;

array_suffix
    : LBRACKET expr RBRACKET
    | array_suffix LBRACKET expr RBRACKET
    ;

/* ── typedef ──────────────────────────────────── */
typedef_decl
    : TYPEDEF type_spec ID
        {
            sym_insert(current_scope,$3,KIND_TYPEDEF,cur_bt,cur_type_buf,
                       SC_NONE,0,@3.first_line,@3.first_column,current_file,NULL);
            free($3);
        }
    ;

/* ── struct / union ───────────────────────────── */
struct_or_union_spec
    : STRUCT ID
        {
            sym_insert(current_scope,$2,KIND_STRUCT_TAG,BT_STRUCT,"struct",
                       SC_NONE,-1,@2.first_line,@2.first_column,current_file,NULL);
        }
      LBRACE { enter_scope($<sval>2); free($2); }
      struct_body RBRACE { leave_scope(); }
    | STRUCT LBRACE { enter_scope("anon-struct"); }
      struct_body RBRACE { leave_scope(); }
    | STRUCT ID { free($2); }      /* reference only */
    | UNION ID
        {
            sym_insert(current_scope,$2,KIND_UNION_TAG,BT_UNION,"union",
                       SC_NONE,-1,@2.first_line,@2.first_column,current_file,NULL);
        }
      LBRACE { enter_scope($<sval>2); free($2); }
      struct_body RBRACE { leave_scope(); }
    | UNION ID { free($2); }
    ;

struct_body
    : /* empty */
    | struct_body declaration
    ;

/* ── enum ─────────────────────────────────────── */
enum_spec
    : ENUM ID
        {
            sym_insert(current_scope,$2,KIND_STRUCT_TAG,BT_ENUM,"enum",
                       SC_NONE,4,@2.first_line,@2.first_column,current_file,NULL);
            free($2);
        }
      LBRACE enum_body RBRACE
    | ENUM LBRACE enum_body RBRACE
    | ENUM ID { free($2); }
    ;

enum_body
    : enumerator
    | enum_body COMMA enumerator
    | enum_body COMMA
    ;

enumerator
    : ID
        {
            sym_insert(current_scope,$1,KIND_ENUM_CONST,BT_INT,"int",
                       SC_NONE,4,@1.first_line,@1.first_column,current_file,NULL);
            free($1);
        }
    | ID ASSIGN expr
        {
            sym_insert(current_scope,$1,KIND_ENUM_CONST,BT_INT,"int",
                       SC_NONE,4,@1.first_line,@1.first_column,current_file,"<const>");
            free($1);
        }
    ;

/* ── Function definition ──────────────────────── */
function_def
    : decl_specs ID
        {
            char ts[512]; snprintf(ts,sizeof(ts),"%s()",cur_type_buf);
            sym_insert(current_scope,$2,KIND_FUNC,cur_bt,ts,cur_sc,0,
                       @2.first_line,@2.first_column,current_file,NULL);
        }
      LPAREN { enter_scope($2); free($2); }
      param_list RPAREN
      compound_stmt
      { leave_scope(); }
    ;

param_list
    : /* empty */
    | VOID_T
    | param_seq
    ;

param_seq
    : param_decl
    | param_seq COMMA param_decl
    ;

param_decl
    : decl_specs pointer_stars ID
        {
            char ts[512]; snprintf(ts,sizeof(ts),"%s *",cur_type_buf);
            sym_insert(current_scope,$3,KIND_PARAM,cur_bt,ts,SC_NONE,8,
                       @3.first_line,@3.first_column,current_file,NULL);
            free($3);
        }
    | decl_specs ID
        {
            sym_insert(current_scope,$2,KIND_PARAM,cur_bt,cur_type_buf,SC_NONE,
                       base_size(cur_bt),@2.first_line,@2.first_column,current_file,NULL);
            free($2);
        }
    | decl_specs
    ;

/* ── Compound statement (block scope) ─────────── */
compound_stmt
    : LBRACE { enter_scope("block"); } block_items RBRACE { leave_scope(); }
    ;

block_items
    : /* empty */
    | block_items block_item
    ;

block_item
    : declaration
    | statement
    | struct_or_union_spec SEMICOLON
    | enum_spec SEMICOLON
    | typedef_decl SEMICOLON
    ;

/* ── Statements ───────────────────────────────── */
statement
    : expr SEMICOLON
    | SEMICOLON
    | compound_stmt
    | IF LPAREN expr RPAREN statement                 %prec LOWER_THAN_ELSE
    | IF LPAREN expr RPAREN statement ELSE statement
    | WHILE LPAREN expr RPAREN statement
    | DO statement WHILE LPAREN expr RPAREN SEMICOLON
    | FOR LPAREN for_init for_cond for_upd RPAREN statement
    | SWITCH LPAREN expr RPAREN LBRACE switch_body RBRACE
    | BREAK SEMICOLON
    | CONTINUE SEMICOLON
    | RETURN SEMICOLON
    | RETURN expr SEMICOLON
    ;

for_init
    : SEMICOLON
    | expr SEMICOLON
    | decl_specs declarator_list SEMICOLON
    ;
for_cond : SEMICOLON | expr SEMICOLON ;
for_upd  : /* empty */ | comma_expr ;

comma_expr : expr | comma_expr COMMA expr ;

switch_body
    : /* empty */
    | switch_body CASE expr COLON block_items
    | switch_body DEFAULT COLON block_items
    ;

/* ── Expressions (record identifier uses) ──────── */
expr
    : expr PLUS  expr
    | expr MINUS expr
    | expr STAR  expr
    | expr SLASH expr
    | expr MOD   expr
    | expr LT    expr
    | expr GT    expr
    | expr LE    expr
    | expr GE    expr
    | expr EQ    expr
    | expr NEQ   expr
    | expr AND   expr
    | expr OR    expr
    | NOT  expr
    | MINUS expr                   %prec UMINUS
    | AMP   expr                   %prec ADDR
    | INC   expr
    | DEC   expr
    | expr  INC
    | expr  DEC
    | expr ASSIGN      expr
    | expr ADD_ASSIGN  expr
    | expr SUB_ASSIGN  expr
    | expr MUL_ASSIGN  expr
    | expr DIV_ASSIGN  expr
    | expr MOD_ASSIGN  expr
    | LPAREN type_spec RPAREN expr %prec UMINUS   /* cast */
    | LPAREN expr RPAREN
    | SIZEOF LPAREN type_spec RPAREN
    | SIZEOF LPAREN ID RPAREN      { free($3); }
    | ID DOT   ID                  { free($1); free($3); }
    | ID ARROW ID                  { free($1); free($3); }
    | ID LPAREN call_args RPAREN
        {
            Symbol *s = sym_lookup(current_scope,$1);
            if (s) sym_add_use(s,@1.first_line,@1.first_column);
            else fprintf(stderr,"Undeclared function '%s' at line %d\n",$1,@1.first_line);
            free($1);
        }
    | ID array_suffix
        {
            Symbol *s = sym_lookup(current_scope,$1);
            if (s) sym_add_use(s,@1.first_line,@1.first_column);
            free($1);
        }
    | ID
        {
            Symbol *s = sym_lookup(current_scope,$1);
            if (s) sym_add_use(s,@1.first_line,@1.first_column);
            else if (current_scope->level>0)
                fprintf(stderr,"Undeclared '%s' at line %d\n",$1,@1.first_line);
            free($1);
        }
    | NUM     { free($1); }
    | STR_LIT { free($1); }
    ;

call_args : /* empty */ | comma_expr ;

%%

void yyerror(const char *s) {
    fprintf(stderr,"Syntax error at line %d: %s (near '%s')\n",yylineno,s,yytext);
}

int main(int argc, char *argv[]) {
    if (argc>1) {
        FILE *f = fopen(argv[1],"r");
        if (!f) { perror(argv[1]); return 1; }
        yyin = f;
        current_file = argv[1];
    }
    printf("Symbol Table Analysis\n");
    printf("=====================\n");
    yyparse();
    return 0;
}
