#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

/* ================================================================
   Node constructors
   ================================================================ */

static ASTNode *alloc_node(NodeKind k, const char *s) {
    ASTNode *n = calloc(1, sizeof *n);
    n->kind    = k;
    n->sval    = s ? strdup(s) : NULL;
    return n;
}

ASTNode *make_leaf(NodeKind k, const char *s)             { return alloc_node(k, s); }

ASTNode *make_binop(const char *op, ASTNode *l, ASTNode *r) {
    ASTNode *n = alloc_node(NODE_BINOP, op);
    n->left = l; n->right = r;
    return n;
}

ASTNode *make_unary(ASTNode *operand) {
    ASTNode *n = alloc_node(NODE_UNARY, "uminus");
    n->left = operand;
    return n;
}

ASTNode *make_assign(const char *id, ASTNode *expr) {
    ASTNode *n = alloc_node(NODE_ASSIGN, id);
    n->left = expr;
    return n;
}

ASTNode *make_cond(const char *rel, ASTNode *l, ASTNode *r) {
    ASTNode *n = alloc_node(NODE_COND, rel);
    n->left = l; n->right = r;
    return n;
}

ASTNode *make_if(ASTNode *cond, ASTNode *then_b, ASTNode *else_b) {
    ASTNode *n = alloc_node(NODE_IF, "if");
    n->left  = cond;
    n->right = then_b;
    n->extra = else_b;
    return n;
}

ASTNode *make_dowhile(ASTNode *body, ASTNode *cond) {
    ASTNode *n = alloc_node(NODE_DOWHILE, "do-while");
    n->left  = body;
    n->right = cond;
    return n;
}

ASTNode *make_seq(ASTNode *s1, ASTNode *s2) {
    ASTNode *n = alloc_node(NODE_SEQ, ";");
    n->left = s1; n->right = s2;
    return n;
}

/* ================================================================
   Pretty-printer  (indented tree view)
   ================================================================ */

static const char *kind_name[] = {
    "NUM", "ID", "BINOP", "UNARY", "ASSIGN",
    "COND", "IF", "DO-WHILE", "SEQ"
};

void print_ast(ASTNode *n, int depth) {
    if (!n) return;
    for (int i = 0; i < depth; i++) printf("  ");
    printf("[%s]", kind_name[n->kind]);
    if (n->sval) printf("  \"%s\"", n->sval);
    printf("\n");
    print_ast(n->left,  depth + 1);
    print_ast(n->right, depth + 1);
    print_ast(n->extra, depth + 1);
}

/* ================================================================
   Three-address IC generator   (quadruple format)

   Quadruple: (op, arg1, arg2, result)
   Labels:    (label, Lx, -, -)
   Gotos:     (goto,  Lx, -, -)
   Cond jump: (ifFalse, a rel b, -, Lx)
   ================================================================ */

static int tmp_count   = 0;
static int label_count = 0;

static char *new_temp(void) {
    char buf[16];
    snprintf(buf, sizeof buf, "t%d", tmp_count++);
    return strdup(buf);
}

static char *new_label(void) {
    char buf[16];
    snprintf(buf, sizeof buf, "L%d", label_count++);
    return strdup(buf);
}

static void emit4(const char *op, const char *a1,
                  const char *a2, const char *res) {
    printf("(%s, %s, %s, %s)\n",
           op,
           a1  ? a1  : "-",
           a2  ? a2  : "-",
           res ? res : "-");
}

static void emit_label(const char *lbl) { printf("(label, %s, -, -)\n", lbl); }
static void emit_goto (const char *lbl) { printf("(goto, %s, -, -)\n",  lbl); }

/* Negate a relational operator (used for ifFalse branching) */
static const char *negate_rel(const char *rel) {
    if (!strcmp(rel, "<"))  return ">=";
    if (!strcmp(rel, ">"))  return "<=";
    if (!strcmp(rel, "<=")) return ">";
    if (!strcmp(rel, ">=")) return "<";
    if (!strcmp(rel, "==")) return "!=";
    if (!strcmp(rel, "!=")) return "==";
    return "?";
}

/* Generate code for an arithmetic expression; return place string (caller frees) */
static char *gen_expr(ASTNode *n) {
    if (!n) return strdup("-");

    switch (n->kind) {
    case NODE_NUM:
    case NODE_ID:
        return strdup(n->sval);

    case NODE_UNARY: {
        char *inner = gen_expr(n->left);
        char *t     = new_temp();
        emit4("uminus", inner, NULL, t);
        free(inner);
        return t;
    }

    case NODE_BINOP: {
        char *l = gen_expr(n->left);
        char *r = gen_expr(n->right);
        char *t = new_temp();
        emit4(n->sval, l, r, t);
        free(l); free(r);
        return t;
    }

    default:
        return strdup("?");
    }
}

/*
 * gen_cond_false  -- emit a conditional branch to `false_label`
 *                    when condition C is FALSE.
 *
 * C is NODE_COND:  left  rel  right   (both are T_ID leaves)
 *
 * Quadruple emitted:
 *   (ifFalse, a neg_rel b, -, Lx)
 */
static void gen_cond_false(ASTNode *c, const char *false_label) {
    const char *a1  = c->left->sval;
    const char *rel = c->sval;
    const char *a2  = c->right->sval;
    /* build "a neg_rel b" as the arg1 string */
    char buf[64];
    snprintf(buf, sizeof buf, "%s %s %s", a1, negate_rel(rel), a2);
    printf("(ifFalse, %s, -, %s)\n", buf, false_label);
}

/*
 * gen_cond_true  -- emit a conditional branch to `true_label`
 *                   when condition C is TRUE.
 */
static void gen_cond_true(ASTNode *c, const char *true_label) {
    const char *a1  = c->left->sval;
    const char *rel = c->sval;
    const char *a2  = c->right->sval;
    char buf[64];
    snprintf(buf, sizeof buf, "%s %s %s", a1, rel, a2);
    printf("(ifTrue, %s, -, %s)\n", buf, true_label);
}

/* Main IC generation dispatch */
void gen_ic(ASTNode *n) {
    if (!n) return;

    switch (n->kind) {

    /* ---- assignment:  id = expr ---- */
    case NODE_ASSIGN: {
        char *place = gen_expr(n->left);
        emit4("=", place, NULL, n->sval);
        free(place);
        break;
    }

    /* ---- sequence ---- */
    case NODE_SEQ:
        gen_ic(n->left);
        gen_ic(n->right);
        break;

    /*
     * ---- if-else ----
     *
     *   if (C) { S1 } else { S2 }
     *
     *   ifFalse C  goto L_else
     *   <code S1>
     *   goto L_after
     * L_else:
     *   <code S2>
     * L_after:
     */
    case NODE_IF: {
        char *L_else  = new_label();
        char *L_after = new_label();

        gen_cond_false(n->left, L_else);   /* branch over then-block     */
        gen_ic(n->right);                  /* then-block S1              */
        emit_goto(L_after);                /* skip else-block            */
        emit_label(L_else);
        gen_ic(n->extra);                  /* else-block S2              */
        emit_label(L_after);

        free(L_else);
        free(L_after);
        break;
    }

    /*
     * ---- do-while ----
     *
     *   do { S } while (C);
     *
     * L_start:
     *   <code S>
     *   ifTrue C  goto L_start
     * L_after:
     */
    case NODE_DOWHILE: {
        char *L_start = new_label();
        char *L_after = new_label();

        emit_label(L_start);
        gen_ic(n->left);                   /* body S                     */
        gen_cond_true(n->right, L_start);  /* loop-back on true          */
        emit_label(L_after);               /* exit label (for break/ref) */

        free(L_start);
        free(L_after);
        break;
    }

    /* standalone expression (evaluate and discard result) */
    default: {
        char *p = gen_expr(n);
        free(p);
        break;
    }
    }
}