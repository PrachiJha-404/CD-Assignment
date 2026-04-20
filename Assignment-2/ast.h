#ifndef AST_H
#define AST_H

/* ── node types ── */
typedef enum {
    NODE_NUM,        /* integer or float literal          */
    NODE_ID,         /* variable identifier               */
    NODE_BINOP,      /* binary arithmetic op              */
    NODE_UNARY,      /* unary minus                       */
    NODE_ASSIGN,     /* assignment  lhs = rhs             */
    NODE_COND,       /* relational condition  a rel b     */
    NODE_IF,         /* if (cond) {then} else {els}       */
    NODE_DOWHILE,    /* do {body} while (cond)            */
    NODE_SEQ         /* sequence of two statements        */
} NodeKind;

typedef struct ASTNode {
    NodeKind kind;
    char    *sval;          /* literal text / op / rel string  */
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *extra;  /* third child (else-branch / cond) */
} ASTNode;

/* constructors */
ASTNode *make_leaf (NodeKind k, const char *s);
ASTNode *make_binop(const char *op, ASTNode *l, ASTNode *r);
ASTNode *make_unary(ASTNode *operand);
ASTNode *make_assign(const char *id, ASTNode *expr);
ASTNode *make_cond  (const char *rel, ASTNode *l, ASTNode *r);
ASTNode *make_if    (ASTNode *cond, ASTNode *then_b, ASTNode *else_b);
ASTNode *make_dowhile(ASTNode *body, ASTNode *cond);
ASTNode *make_seq   (ASTNode *s1, ASTNode *s2);

/* traversals */
void print_ast(ASTNode *n, int depth);
void gen_ic   (ASTNode *n);          /* three-address IC generator */

#endif /* AST_H */