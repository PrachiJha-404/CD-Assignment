
## PE1 — Lexical Analyzer for C (`PE1/`)

**Files:** `clexer.l`, `test_input.c`, `Makefile`

```bash
cd PE1
make
./clexer test_input.c        # tokenize a file
./clexer < yourfile.c        # from stdin
```

**What it recognizes:**
- All 32 C keywords (auto → while, plus C99 `_Bool`, `_Complex`, `_Imaginary`)
- Identifiers
- Integer literals (decimal, octal `0377`, hex `0xFF`) with ULL/LL/U suffixes
- Float literals including hex floats (C99)
- Character and string literals with full escape sequences
- All C operators (25+) including `>>=`, `<<=`, `++`, `->`, `...`
- Preprocessor directives
- Line and block comments

---

## PE2 + Assignment 1 — Syntax Validator (`PE2_A1/`)

**Files:** `lexer.l`, `parser.y`, `test_valid.c`, `Makefile`

```bash
cd PE2_A1
make
./parser test_valid.c        # validate a file
echo "int x = ;" | ./parser  # expect error
```

Doesn't show yet proper errors yet

**Grammar supports (PE2 baseline):**
- Variable declarations: `int a, b=5, c;`
- `if`, `if-else`, `do-while` with nested blocks

**Grammar supports (Assignment 1 extensions):**
- `for` with comma-expressions in all three clauses:
  `for(i=0, j=0; i<p && j<q; i++, j++)`
- `while` statement
- `switch` / `case` / `default`
- Variable initialization: `int a=5, b, c, d=10;`
- Array declarations (multi-dimensional):
  `int a[15];  int a[10][10];  int a[1][2][3][4];  int p[4][4], q[5];`
- Compound/nested blocks, function calls, postfix `++`/`--`

**Output:**
```
Syntax valid.
— or —
Syntax error at line 3, token ';': syntax error
```

---

## PE3 — Symbol Table (`PE3/`)

**Files:** `symtab.h`, `symtab.c`, `symtab_lexer.l`, `symtab_parser.y`,
           `test_symtab.c`, `Makefile`

```bash
cd PE3
make
./symtab test_symtab.c
```

**Records per identifier:**

| Field | Description |
|---|---|
| Name | lexeme |
| Kind | variable / function / parameter / typedef / enum-const / struct-tag / union-tag |
| Type | full type string (e.g. `unsigned long`, `int[]`, `double *`) |
| Storage class | auto / static / extern / register |
| Size | bytes (-1 for aggregates/arrays) |
| Scope | level + scope name (global / function / block) |
| Def location | line, column, file |
| Init value | `<init>` / `<const>` / `(none)` |
| Use-sites | every line:col where identifier is referenced |

**Features:**
- Scope stack: global → function → block (nested blocks supported)
- Scopes printed as they are popped (LIFO)
- Redeclaration warnings
- Undeclared-variable warnings on use
- Handles: `unsigned long long`, `long double`, `signed`, `short`, struct/union/enum/typedef

---

## PE4 — Expression Evaluator (`PE4/`)

**Files:** `eval_lexer.l`, `eval_parser.y`, `test_eval.txt`, `test_errors.txt`, `Makefile`

```bash
cd PE4
make
./eval test_eval.txt         # from file
./eval                       # from stdin (type expressions)
```

**Input format:**
```
int a, b, c, d;
a = 5;
b = 8;
c = 9;
d = a + b * c;
```

**Output:**
```
  [*] 8 * 9 = 72
  [+] 5 + 72 = 77
  d = 77

┌──────────────────────────────────────────────┐
│ Name   Type    Value        Initialized      │
│ d      int     77           yes              │
└──────────────────────────────────────────────┘
```

**Errors detected:**
- Undeclared variable: `ERROR: Variable 'z' not declared`
- Division by zero: `ERROR: Division by zero`
- Type mismatch (float → int): `Warning: type mismatch — assigning float/double to 'a' (type int); truncating`

---

## PE5 — AST + Postorder (RPN) Traversal (`PE5/`)

**Files:** `ast_lexer.l`, `ast_parser.y`, `test_ast.txt`, `Makefile`

```bash
cd PE5
make
./ast test_ast.txt
./ast                        # interactive — type expressions
```

**Input:** arithmetic expressions separated by `;`

**Output per expression — visual AST + RPN:**
```
─── Expression 1 ─────────────────────────────
AST:
└── +
    ├── a
    └── *
        ├── b
        └── c
Postorder (RPN): a b c * +

─── Expression 3 ─────────────────────────────
AST:
└── =
    ├── d
    └── +
        ├── a
        └── *
            ├── b
            └── c
Postorder (RPN): d a b c * + =
```

**Operators:** `+  -  *  /  %  =  (unary -)` — proper precedence and associativity.

---

## Quick build-and-test all

```bash
# From the compiler/ root directory:
for d in PE1 PE2_A1 PE3 PE4 PE5; do
    echo "=== $d ===" && cd $d && make -s && make -s test && cd ..
done
```


# Compiler Construction: PE6 & Assignment 2

LEX/FLEX + YACC/Bison implementations of:

- **PE6** — Three-address Intermediate Code generation for arithmetic expressions and assignments
- **Assignment 2** — AST construction + full IC generation extended with `if-else` and `do-while`

---

## Directory Layout

```
compiler/
├── pe6/          ← PE6: arithmetic ICG only
│   ├── pe6.l     lexer
│   ├── pe6.y     parser + IC emitter
│   └── Makefile
│
├── a2/           ← Assignment 2: AST + full ICG
│   ├── a2.l      lexer  (extends PE5)
│   ├── a2.y      parser (builds AST)
│   ├── ast.h     AST node types and API
│   ├── ast.c     constructors, pretty-printer, IC generator
│   └── Makefile
│
└── README.md     (this file)
```

---

## Background Concepts

### Three-Address Code (TAC) and Quadruples

**Three-address code** is an intermediate representation (IR) used between the front end (parsing) and back end (code generation) of a compiler. Every instruction has at most three operands:

```
result = arg1  op  arg2
```

A **quadruple** is one standard way to store a TAC instruction as a 4-tuple:

```
(op, arg1, arg2, result)
```

| op       | arg1  | arg2  | result | Meaning                  |
|----------|-------|-------|--------|--------------------------|
| `+`      | `a`   | `b`   | `t0`   | `t0 = a + b`             |
| `*`      | `t0`  | `c`   | `t1`   | `t1 = t0 * c`            |
| `=`      | `t1`  | `-`   | `x`    | `x  = t1`                |
| `uminus` | `b`   | `-`   | `t0`   | `t0 = -b`                |
| `label`  | `L0`  | `-`   | `-`    | defines jump target `L0` |
| `goto`   | `L1`  | `-`   | `-`    | unconditional jump       |
| `ifFalse`| `a>=b`| `-`   | `L2`   | if NOT (a<b) jump to L2  |
| `ifTrue` | `a<b` | `-`   | `L0`   | if (a<b) jump to L0      |

Dashes (`-`) represent unused operand slots.

### Temporaries

A **temporary** (`t0`, `t1`, …) is a compiler-generated variable that holds the result of an intermediate computation. The function `new_temp()` allocates them sequentially. In a real compiler these are later mapped to CPU registers by a register allocator.

### Labels

**Labels** (`L0`, `L1`, …) mark positions in the instruction stream. `goto` and conditional-branch instructions reference labels to implement control flow.

---

## PE6 — Arithmetic + Assignment IC

### Grammar

```
program  → stmt_list
stmt     → ID = expr ;
expr     → expr + term | expr - term | term
term     → term * factor | term / factor | term % factor | factor
factor   → ( expr ) | - factor | ID | INUM | FNUM
```

### How it works

1. **Lexer** (`pe6.l`) tokenises identifiers, integer/float literals, and operators.
2. **Parser** (`pe6.y`) uses YACC semantic actions to emit a quadruple every time a binary operation or assignment is reduced.
3. Each rule for `expr`, `term`, and `factor` returns a **place** string (the name of the variable or temporary that holds the value). The place is threaded up the grammar to be used as an argument in the parent rule's quadruple.

### Example

Input:
```
x = a + b * c - d;
```

Output:
```
(*, b, c, t0)
(+, a, t0, t1)
(-, t1, d, t2)
(=, t2, -, x)
```

Precedence is handled by the grammar: `*` binds tighter than `+`, so `b * c` is evaluated first into `t0`.

---

## Assignment 2 — AST Construction + Extended IC

Extends PE6 (IC generation) and PE5 (AST construction) to handle `if-else` and `do-while`.

### Additional Grammar Productions

```
S  →  if (C) {S} else {S}   |   do {S} while (C);   |   assignment
C  →  ID  rel  ID
rel → <  |  >  |  <=  |  >=  |  ==  |  !=
```

### Abstract Syntax Tree

The parser builds an explicit **AST** before generating code. This separates concerns: parsing → tree, tree → IC.

AST node kinds:

| Kind       | Children                        | Meaning                    |
|------------|---------------------------------|----------------------------|
| `NUM`      | —                               | numeric literal             |
| `ID`       | —                               | variable name               |
| `BINOP`    | left, right                     | arithmetic operation        |
| `UNARY`    | left                            | unary minus                 |
| `ASSIGN`   | left (expr)                     | `sval = expr`               |
| `COND`     | left (ID), right (ID)           | `left rel right`            |
| `IF`       | left (cond), right (then), extra (else) | if-else statement  |
| `DO-WHILE` | left (body), right (cond)       | do-while loop               |
| `SEQ`      | left (stmt1), right (stmt2)     | statement sequence          |

### IC Generation for Control Flow

#### if-else

```
if (C) { S1 } else { S2 }
```

```
(ifFalse, a neg_rel b, -, L_else)   ← skip S1 if C is false
  <IC for S1>
(goto, L_after, -, -)
(label, L_else, -, -)
  <IC for S2>
(label, L_after, -, -)
```

The condition is **negated** so we can use a single forward branch. If `C` is `a < b`, the branch uses `a >= b` (fall through = then-block executes).

#### do-while

```
do { S } while (C);
```

```
(label, L_start, -, -)
  <IC for S>
(ifTrue, a rel b, -, L_start)       ← loop back if C is true
(label, L_after, -, -)
```

For do-while, the body always executes at least once, then the condition is tested. The loop-back branch uses the condition **as-is** (true → continue looping).

### Example: nested do-while + if-else

Input:
```c
do {
    if (i < n) { sum = sum + i; }
    else       { sum = sum - i; }
    i = i + 1;
} while (i < n);
```

AST (indented):
```
[DO-WHILE]  "do-while"
  [SEQ]  ";"
    [IF]  "if"
      [COND]  "<"
        [ID]  "i"
        [ID]  "n"
      [ASSIGN]  "sum"  ← then-block
        [BINOP]  "+"
          [ID]  "sum"
          [ID]  "i"
      [ASSIGN]  "sum"  ← else-block
        [BINOP]  "-"
          [ID]  "sum"
          [ID]  "i"
    [ASSIGN]  "i"
      [BINOP]  "+"
        [ID]  "i"
        [NUM]  "1"
  [COND]  "<"
    [ID]  "i"
    [ID]  "n"
```

IC output:
```
(label, L0, -, -)
(ifFalse, i >= n, -, L2)
(+, sum, i, t0)
(=, t0, -, sum)
(goto, L3, -, -)
(label, L2, -, -)
(-, sum, i, t1)
(=, t1, -, sum)
(label, L3, -, -)
(+, i, 1, t2)
(=, t2, -, i)
(ifTrue, i < n, -, L0)
(label, L1, -, -)
```

---

## Build & Run

### Prerequisites

```bash
sudo apt install flex bison gcc   # Ubuntu/Debian
brew install flex bison gcc       # macOS (Homebrew)
```

### PE6

```bash
cd pe6
make
echo "result = (x + 2) * (y - z);" | ./pe6
```

### Assignment 2

```bash
cd a2
make

# Individual tests
make test-assign    # arithmetic assignment
make test-if        # if-else
make test-dowhile   # do-while
make test-combined  # nested do-while + if-else

# Or pipe your own input:
printf 'if (a != b) { x = a; } else { x = b; }\n' | ./a2
```

---

## Key Files Quick Reference

| File      | Role |
|-----------|------|
| `pe6.l`   | Flex lexer for PE6 — tokenises arithmetic input |
| `pe6.y`   | Bison grammar for PE6 — emits quadruples directly in semantic actions |
| `a2.l`    | Flex lexer for A2 — adds `if`/`else`/`do`/`while` keywords, `{}`/`}`, relops |
| `a2.y`    | Bison grammar for A2 — builds AST nodes via `make_*` constructors |
| `ast.h`   | AST node struct, `NodeKind` enum, constructor/traversal declarations |
| `ast.c`   | `print_ast()` tree printer + `gen_ic()` IC generator with label management |
