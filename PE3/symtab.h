#ifndef SYMTAB_H
#define SYMTAB_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Enumerations ─────────────────────────────────────────────────── */
typedef enum {
    KIND_VAR, KIND_FUNC, KIND_PARAM, KIND_TYPEDEF,
    KIND_ENUM_CONST, KIND_STRUCT_TAG, KIND_UNION_TAG
} SymKind;

typedef enum {
    SC_AUTO, SC_STATIC, SC_EXTERN, SC_REGISTER, SC_NONE
} StorageClass;

typedef enum {
    BT_INT, BT_FLOAT, BT_CHAR, BT_DOUBLE, BT_VOID,
    BT_STRUCT, BT_UNION, BT_ENUM, BT_UNKNOWN
} BaseType;

/* ── Use-site list ────────────────────────────────────────────────── */
typedef struct UseNode {
    int line, col;
    struct UseNode *next;
} UseNode;

/* ── Symbol entry ─────────────────────────────────────────────────── */
typedef struct Symbol {
    char         *name;
    SymKind       kind;
    BaseType      base_type;
    char         *type_str;       /* human-readable full type */
    StorageClass  storage;
    int           size_bytes;     /* -1 = unknown/aggregate */
    int           scope_level;    /* 0 = global */
    char         *scope_name;     /* "global" / function name / "block" */
    int           def_line;
    int           def_col;
    char         *def_file;
    char         *init_value;     /* NULL if not a compile-time const */
    UseNode      *uses;
    struct Symbol *next;          /* hash-chain next */
} Symbol;

/* ── Scope stack ──────────────────────────────────────────────────── */
#define HASH_SIZE 256

typedef struct Scope {
    Symbol      *table[HASH_SIZE];
    int          level;
    char        *name;
    struct Scope *parent;
} Scope;

/* ── Public API ───────────────────────────────────────────────────── */
Scope  *scope_push(Scope *parent, const char *name);
Scope  *scope_pop(Scope *cur);
Symbol *sym_insert(Scope *sc, const char *name, SymKind kind,
                   BaseType bt, const char *type_str,
                   StorageClass storage, int size,
                   int line, int col, const char *file,
                   const char *init_val);
Symbol *sym_lookup(Scope *sc, const char *name);   /* walks parent chain */
void    sym_add_use(Symbol *s, int line, int col);
void    sym_table_print(Scope *sc);
void    sym_table_print_all(Scope *root);          /* prints whole hierarchy */

/* helpers */
const char *kind_str(SymKind k);
const char *sc_str(StorageClass s);
const char *bt_str(BaseType b);

#endif /* SYMTAB_H */
