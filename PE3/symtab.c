/*
 * PE3: Symbol Table implementation
 */
#include "symtab.h"

/* ── Hash function ───────────────────────────────────────────────── */
static unsigned int hash(const char *s) {
    unsigned int h = 5381;
    while (*s) h = ((h << 5) + h) ^ (unsigned char)(*s++);
    return h % HASH_SIZE;
}

/* ── String helpers ──────────────────────────────────────────────── */
const char *kind_str(SymKind k) {
    switch(k) {
        case KIND_VAR:        return "variable";
        case KIND_FUNC:       return "function";
        case KIND_PARAM:      return "parameter";
        case KIND_TYPEDEF:    return "typedef";
        case KIND_ENUM_CONST: return "enum-const";
        case KIND_STRUCT_TAG: return "struct-tag";
        case KIND_UNION_TAG:  return "union-tag";
        default:              return "?";
    }
}

const char *sc_str(StorageClass s) {
    switch(s) {
        case SC_AUTO:     return "auto";
        case SC_STATIC:   return "static";
        case SC_EXTERN:   return "extern";
        case SC_REGISTER: return "register";
        case SC_NONE:     return "-";
        default:          return "?";
    }
}

const char *bt_str(BaseType b) {
    switch(b) {
        case BT_INT:     return "int";
        case BT_FLOAT:   return "float";
        case BT_CHAR:    return "char";
        case BT_DOUBLE:  return "double";
        case BT_VOID:    return "void";
        case BT_STRUCT:  return "struct";
        case BT_UNION:   return "union";
        case BT_ENUM:    return "enum";
        default:         return "unknown";
    }
}

/* ── Scope management ────────────────────────────────────────────── */
Scope *scope_push(Scope *parent, const char *name) {
    Scope *sc = calloc(1, sizeof(Scope));
    sc->level  = parent ? parent->level + 1 : 0;
    sc->name   = strdup(name ? name : "block");
    sc->parent = parent;
    return sc;
}

Scope *scope_pop(Scope *cur) {
    if (!cur) return NULL;
    sym_table_print(cur);           /* print scope before leaving */
    Scope *parent = cur->parent;
    free(cur->name);
    free(cur);
    return parent;
}

/* ── Symbol insertion ────────────────────────────────────────────── */
Symbol *sym_insert(Scope *sc, const char *name, SymKind kind,
                   BaseType bt, const char *type_str,
                   StorageClass storage, int size,
                   int line, int col, const char *file,
                   const char *init_val)
{
    unsigned int h = hash(name);

    /* Check for duplicate in this scope only */
    Symbol *existing = sc->table[h];
    while (existing) {
        if (strcmp(existing->name, name) == 0) {
            fprintf(stderr,
                "Warning: '%s' redeclared in same scope (line %d, prev at %d)\n",
                name, line, existing->def_line);
            return existing;
        }
        existing = existing->next;
    }

    Symbol *s = calloc(1, sizeof(Symbol));
    s->name      = strdup(name);
    s->kind      = kind;
    s->base_type = bt;
    s->type_str  = type_str  ? strdup(type_str)  : strdup(bt_str(bt));
    s->storage   = storage;
    s->size_bytes= size;
    s->scope_level = sc->level;
    s->scope_name  = strdup(sc->name);
    s->def_line  = line;
    s->def_col   = col;
    s->def_file  = strdup(file ? file : "<stdin>");
    s->init_value= init_val ? strdup(init_val) : NULL;
    s->uses      = NULL;

    s->next      = sc->table[h];
    sc->table[h] = s;
    return s;
}

/* ── Symbol lookup (walks parent chain) ──────────────────────────── */
Symbol *sym_lookup(Scope *sc, const char *name) {
    for (Scope *cur = sc; cur; cur = cur->parent) {
        unsigned int h = hash(name);
        Symbol *s = cur->table[h];
        while (s) {
            if (strcmp(s->name, name) == 0) return s;
            s = s->next;
        }
    }
    return NULL;
}

/* ── Record a use-site ───────────────────────────────────────────── */
void sym_add_use(Symbol *s, int line, int col) {
    UseNode *u = malloc(sizeof(UseNode));
    u->line = line; u->col = col; u->next = NULL;
    UseNode **pp = &s->uses;
    while (*pp) pp = &(*pp)->next;
    *pp = u;
}

/* ── Print a single scope ────────────────────────────────────────── */
void sym_table_print(Scope *sc) {
    int has_sym = 0;
    for (int i = 0; i < HASH_SIZE; i++)
        if (sc->table[i]) { has_sym = 1; break; }
    if (!has_sym) return;

    printf("\n╔══ Scope: %-12s  Level: %d ══════════════════════════════════════════════════╗\n",
           sc->name, sc->level);
    printf("║ %-16s %-12s %-20s %-8s %-6s %-6s %-12s %-10s ║\n",
           "Name","Kind","Type","Storage","Size","Line","Scope","InitVal");
    printf("║%s║\n", "─────────────────────────────────────────────────────────────────────────────────────");

    for (int i = 0; i < HASH_SIZE; i++) {
        for (Symbol *s = sc->table[i]; s; s = s->next) {
            printf("║ %-16s %-12s %-20s %-8s %-6d %-6d %-12s %-10s ║\n",
                   s->name,
                   kind_str(s->kind),
                   s->type_str,
                   sc_str(s->storage),
                   s->size_bytes,
                   s->def_line,
                   s->scope_name,
                   s->init_value ? s->init_value : "(none)");

            /* Print use-sites */
            if (s->uses) {
                printf("║   uses: ");
                for (UseNode *u = s->uses; u; u = u->next)
                    printf("line %d:%d  ", u->line, u->col);
                printf("\n");
            }
        }
    }
    printf("╚══════════════════════════════════════════════════════════════════════════════════════╝\n");
}
