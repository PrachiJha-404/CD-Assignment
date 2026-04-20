%{
/*
 * PE5: AST Builder + Postorder (Reverse Polish) Traversal
 *
 * For each statement (expr SEMI), the parser builds a full AST and
 * then prints its postorder traversal — i.e. Reverse Polish Notation.
 *
 * Example:  a + b * c  →  a b c * +
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── AST node ───────────────────────────────────────────── */
typedef enum {
    ND_NUM,    /* integer literal  */
    ND_FNUM,   /* float literal    */
    ND_ID,     /* identifier       */
    ND_ASSIGN, /* =                */
    ND_ADD,    /* +                */
    ND_SUB,    /* -                */
    ND_MUL,    /* *                */
    ND_DIV,    /* /                */
    ND_MOD,    /* %                */
    ND_NEG,    /* unary minus      */
} NodeKind;

typedef struct ASTNode {
    NodeKind       kind;
    char          *lexeme;   /* for literals / identifiers */
    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

/* Allocate a new node */
static ASTNode *mknode(NodeKind kind, const char *lex,
                        ASTNode *left, ASTNode *right) {
    ASTNode *n  = malloc(sizeof(ASTNode));
    n->kind     = kind;
    n->lexeme   = lex ? strdup(lex) : NULL;
    n->left     = left;
    n->right    = right;
    return n;
}

/* Free an AST */
static void free_ast(ASTNode *n) {
    if (!n) return;
    free_ast(n->left);
    free_ast(n->right);
    if (n->lexeme) free(n->lexeme);
    free(n);
}

/* ─── Postorder (RPN) traversal ─────────────────────────── */
static void postorder(ASTNode *n) {
    if (!n) return;
    postorder(n->left);
    postorder(n->right);
    switch (n->kind) {
        case ND_NUM:
        case ND_FNUM:
        case ND_ID:
            printf("%s ", n->lexeme);
            break;
        case ND_ASSIGN: printf("= ");  break;
        case ND_ADD:    printf("+ ");  break;
        case ND_SUB:    printf("- ");  break;
        case ND_MUL:    printf("* ");  break;
        case ND_DIV:    printf("/ ");  break;
        case ND_MOD:    printf("%% "); break;
        case ND_NEG:    printf("NEG "); break;
    }
}

/* ─── Visual tree printer (bonus) ─────────────────────────── */
static const char *node_label(ASTNode *n) {
    if (!n) return "";
    switch (n->kind) {
        case ND_NUM:    return n->lexeme;
        case ND_FNUM:   return n->lexeme;
        case ND_ID:     return n->lexeme;
        case ND_ASSIGN: return "=";
        case ND_ADD:    return "+";
        case ND_SUB:    return "-";
        case ND_MUL:    return "*";
        case ND_DIV:    return "/";
        case ND_MOD:    return "%";
        case ND_NEG:    return "NEG";
        default:        return "?";
    }
}

/* Indented ASCII tree */
static void print_tree(ASTNode *n, const char *prefix, int is_left) {
    if (!n) return;
    printf("%s%s── %s\n", prefix, is_left ? "├" : "└", node_label(n));
    char new_prefix[1024];
    snprintf(new_prefix, sizeof(new_prefix), "%s%s",
             prefix, is_left ? "│   " : "    ");
    if (n->left || n->right) {
        if (n->left)  print_tree(n->left,  new_prefix, 1);
        if (n->right) print_tree(n->right, new_prefix, 0);
    }
}

static int expr_num = 0;

static void process_expr(ASTNode *root) {
    expr_num++;
    printf("\n─── Expression %d ────────────────────────────────────────\n", expr_num);

    /* Print AST visually */
    printf("AST:\n└── %s\n", node_label(root));
    char prefix[4] = "    ";
    if (root->left || root->right) {
        if (root->left)  print_tree(root->left,  prefix, (root->right != NULL));
        if (root->right) print_tree(root->right, prefix, 0);
    }

    /* Postorder (RPN) */
    printf("Postorder (RPN): ");
    postorder(root);
    printf("\n");

    free_ast(root);
}

extern int   yylex(void);
extern int   yylineno;
extern char *yytext;
void yyerror(const char *s);
%}

%union {
    char          *sval;
    struct ASTNode *node;
}

%token <sval> ID INUM FNUM
%token ASSIGN PLUS MINUS STAR SLASH MOD LPAREN RPAREN SEMI

%type <node> expr

%right ASSIGN
%left  PLUS MINUS
%left  STAR SLASH MOD
%right UMINUS

%%

program
    : stmt_list
    ;

stmt_list
    : /* empty */
    | stmt_list stmt
    ;

stmt
    : expr SEMI
        { process_expr($1); }
    | SEMI
    ;

expr
    : expr ASSIGN expr  { $$ = mknode(ND_ASSIGN, NULL, $1, $3); }
    | expr PLUS  expr   { $$ = mknode(ND_ADD,    NULL, $1, $3); }
    | expr MINUS expr   { $$ = mknode(ND_SUB,    NULL, $1, $3); }
    | expr STAR  expr   { $$ = mknode(ND_MUL,    NULL, $1, $3); }
    | expr SLASH expr   { $$ = mknode(ND_DIV,    NULL, $1, $3); }
    | expr MOD   expr   { $$ = mknode(ND_MOD,    NULL, $1, $3); }
    | MINUS expr        %prec UMINUS
                        { $$ = mknode(ND_NEG,    NULL, $2, NULL); }
    | LPAREN expr RPAREN{ $$ = $2; }
    | ID                { $$ = mknode(ND_ID,   $1, NULL, NULL); free($1); }
    | INUM              { $$ = mknode(ND_NUM,  $1, NULL, NULL); free($1); }
    | FNUM              { $$ = mknode(ND_FNUM, $1, NULL, NULL); free($1); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Parse error at line %d: %s (near '%s')\n",
            yylineno, s, yytext);
}

int main(int argc, char *argv[]) {
    extern FILE *yyin;
    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (!f) { perror(argv[1]); return 1; }
        yyin = f;
    }
    printf("PE5: AST Builder & Postorder (RPN) Traversal\n");
    printf("=============================================\n");
    yyparse();
    printf("\nDone.\n");
    return 0;
}
