/* A Bison parser, made by GNU Bison 2.7.  */

/* Bison implementation for Yacc-like parsers in C
   
      Copyright (C) 1984, 1989-1990, 2000-2012 Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.7"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* Copy the first part of user declarations.  */
/* Line 371 of yacc.c  */
#line 1 "symtab_parser.y"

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

/* Line 371 of yacc.c  */
#line 122 "symtab_parser.tab.c"

# ifndef YY_NULL
#  if defined __cplusplus && 201103L <= __cplusplus
#   define YY_NULL nullptr
#  else
#   define YY_NULL 0
#  endif
# endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* In a future release of Bison, this section will be replaced
   by #include "symtab_parser.tab.h".  */
#ifndef YY_YY_SYMTAB_PARSER_TAB_H_INCLUDED
# define YY_YY_SYMTAB_PARSER_TAB_H_INCLUDED
/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     ID = 258,
     NUM = 259,
     STR_LIT = 260,
     INT = 261,
     FLOAT_T = 262,
     CHAR_T = 263,
     DOUBLE_T = 264,
     VOID_T = 265,
     UNSIGNED = 266,
     SIGNED = 267,
     LONG = 268,
     SHORT = 269,
     AUTO = 270,
     STATIC = 271,
     EXTERN = 272,
     REGISTER = 273,
     TYPEDEF = 274,
     STRUCT = 275,
     UNION = 276,
     ENUM = 277,
     SIZEOF = 278,
     IF = 279,
     ELSE = 280,
     DO = 281,
     WHILE = 282,
     FOR = 283,
     SWITCH = 284,
     CASE = 285,
     DEFAULT = 286,
     BREAK = 287,
     RETURN = 288,
     CONTINUE = 289,
     LPAREN = 290,
     RPAREN = 291,
     LBRACE = 292,
     RBRACE = 293,
     LBRACKET = 294,
     RBRACKET = 295,
     SEMICOLON = 296,
     COMMA = 297,
     COLON = 298,
     DOT = 299,
     ARROW = 300,
     AMP = 301,
     ASSIGN = 302,
     PLUS = 303,
     MINUS = 304,
     STAR = 305,
     SLASH = 306,
     MOD = 307,
     NOT = 308,
     EQ = 309,
     NEQ = 310,
     LT = 311,
     GT = 312,
     LE = 313,
     GE = 314,
     AND = 315,
     OR = 316,
     INC = 317,
     DEC = 318,
     ADD_ASSIGN = 319,
     SUB_ASSIGN = 320,
     MUL_ASSIGN = 321,
     DIV_ASSIGN = 322,
     MOD_ASSIGN = 323,
     ADDR = 324,
     UMINUS = 325,
     LOWER_THAN_ELSE = 326
   };
#endif


#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{
/* Line 387 of yacc.c  */
#line 57 "symtab_parser.y"

    char *sval;
    int   ival;


/* Line 387 of yacc.c  */
#line 242 "symtab_parser.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
} YYLTYPE;
# define yyltype YYLTYPE /* obsolescent; will be withdrawn */
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;
extern YYLTYPE yylloc;
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */

#endif /* !YY_YY_SYMTAB_PARSER_TAB_H_INCLUDED  */

/* Copy the second part of user declarations.  */

/* Line 390 of yacc.c  */
#line 283 "symtab_parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(E) ((void) (E))
#else
# define YYUSE(E) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(N) (N)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
	     && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE) + sizeof (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, (Count) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYSIZE_T yyi;                         \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (YYID (0))
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   977

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  72
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  43
/* YYNRULES -- Number of rules.  */
#define YYNRULES  155
/* YYNRULES -- Number of states.  */
#define YYNSTATES  269

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   326

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     4,     7,     8,    11,    13,    15,    18,
      21,    24,    25,    27,    29,    31,    33,    35,    37,    39,
      41,    43,    46,    49,    53,    58,    61,    64,    67,    70,
      74,    77,    80,    82,    84,    86,    88,    90,    92,    95,
      99,   101,   105,   108,   111,   115,   117,   119,   122,   126,
     131,   135,   136,   137,   145,   146,   152,   155,   156,   157,
     165,   168,   169,   172,   173,   180,   185,   188,   190,   194,
     197,   199,   203,   204,   205,   214,   215,   217,   219,   221,
     225,   229,   232,   234,   235,   240,   241,   244,   246,   248,
     251,   254,   257,   260,   262,   264,   270,   278,   284,   292,
     300,   308,   311,   314,   317,   321,   323,   326,   330,   332,
     335,   336,   338,   340,   344,   345,   351,   356,   360,   364,
     368,   372,   376,   380,   384,   388,   392,   396,   400,   404,
     408,   411,   414,   417,   420,   423,   426,   429,   433,   437,
     441,   445,   449,   453,   458,   462,   467,   472,   476,   480,
     485,   488,   490,   492,   494,   495
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      73,     0,    -1,    -1,    74,    75,    -1,    -1,    75,    76,
      -1,    97,    -1,    80,    -1,    86,    41,    -1,    93,    41,
      -1,    85,    41,    -1,    -1,    15,    -1,    16,    -1,    17,
      -1,    18,    -1,     6,    -1,     7,    -1,     8,    -1,     9,
      -1,    10,    -1,    11,     6,    -1,    11,     8,    -1,    11,
      13,     6,    -1,    11,    13,    13,     6,    -1,    11,    13,
      -1,    12,     6,    -1,    13,     6,    -1,    13,    13,    -1,
      13,    13,     6,    -1,    13,     9,    -1,    14,     6,    -1,
      14,    -1,    13,    -1,    11,    -1,    12,    -1,    86,    -1,
      93,    -1,    77,    78,    -1,    79,    81,    41,    -1,    82,
      -1,    81,    42,    82,    -1,    83,     3,    -1,     3,    84,
      -1,     3,    47,   113,    -1,     3,    -1,    50,    -1,    83,
      50,    -1,    39,   113,    40,    -1,    84,    39,   113,    40,
      -1,    19,    78,     3,    -1,    -1,    -1,    20,     3,    87,
      37,    88,    92,    38,    -1,    -1,    20,    37,    89,    92,
      38,    -1,    20,     3,    -1,    -1,    -1,    21,     3,    90,
      37,    91,    92,    38,    -1,    21,     3,    -1,    -1,    92,
      80,    -1,    -1,    22,     3,    94,    37,    95,    38,    -1,
      22,    37,    95,    38,    -1,    22,     3,    -1,    96,    -1,
      95,    42,    96,    -1,    95,    42,    -1,     3,    -1,     3,
      47,   113,    -1,    -1,    -1,    79,     3,    98,    35,    99,
     100,    36,   103,    -1,    -1,    10,    -1,   101,    -1,   102,
      -1,   101,    42,   102,    -1,    79,    83,     3,    -1,    79,
       3,    -1,    79,    -1,    -1,    37,   104,   105,    38,    -1,
      -1,   105,   106,    -1,    80,    -1,   107,    -1,    86,    41,
      -1,    93,    41,    -1,    85,    41,    -1,   113,    41,    -1,
      41,    -1,   103,    -1,    24,    35,   113,    36,   107,    -1,
      24,    35,   113,    36,   107,    25,   107,    -1,    27,    35,
     113,    36,   107,    -1,    26,   107,    27,    35,   113,    36,
      41,    -1,    28,    35,   108,   109,   110,    36,   107,    -1,
      29,    35,   113,    36,    37,   112,    38,    -1,    32,    41,
      -1,    34,    41,    -1,    33,    41,    -1,    33,   113,    41,
      -1,    41,    -1,   113,    41,    -1,    79,    81,    41,    -1,
      41,    -1,   113,    41,    -1,    -1,   111,    -1,   113,    -1,
     111,    42,   113,    -1,    -1,   112,    30,   113,    43,   105,
      -1,   112,    31,    43,   105,    -1,   113,    48,   113,    -1,
     113,    49,   113,    -1,   113,    50,   113,    -1,   113,    51,
     113,    -1,   113,    52,   113,    -1,   113,    56,   113,    -1,
     113,    57,   113,    -1,   113,    58,   113,    -1,   113,    59,
     113,    -1,   113,    54,   113,    -1,   113,    55,   113,    -1,
     113,    60,   113,    -1,   113,    61,   113,    -1,    53,   113,
      -1,    49,   113,    -1,    46,   113,    -1,    62,   113,    -1,
      63,   113,    -1,   113,    62,    -1,   113,    63,    -1,   113,
      47,   113,    -1,   113,    64,   113,    -1,   113,    65,   113,
      -1,   113,    66,   113,    -1,   113,    67,   113,    -1,   113,
      68,   113,    -1,    35,    78,    36,   113,    -1,    35,   113,
      36,    -1,    23,    35,    78,    36,    -1,    23,    35,     3,
      36,    -1,     3,    44,     3,    -1,     3,    45,     3,    -1,
       3,    35,   114,    36,    -1,     3,    84,    -1,     3,    -1,
       4,    -1,     5,    -1,    -1,   111,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    88,    88,    88,    93,    95,    99,   100,   101,   102,
     103,   108,   109,   110,   111,   112,   117,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   129,   130,
     131,   132,   133,   134,   135,   136,   137,   138,   142,   147,
     151,   152,   156,   163,   170,   177,   186,   186,   189,   190,
     195,   206,   210,   205,   212,   212,   214,   216,   220,   215,
     222,   225,   227,   233,   232,   239,   240,   244,   245,   246,
     250,   256,   267,   272,   266,   278,   280,   281,   285,   286,
     290,   297,   303,   308,   308,   311,   313,   317,   318,   319,
     320,   321,   326,   327,   328,   329,   330,   331,   332,   333,
     334,   335,   336,   337,   338,   342,   343,   344,   346,   346,
     347,   347,   349,   349,   351,   353,   354,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   387,   388,   389,   390,   391,
     398,   404,   412,   413,   416,   416
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || 0
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "ID", "NUM", "STR_LIT", "INT", "FLOAT_T",
  "CHAR_T", "DOUBLE_T", "VOID_T", "UNSIGNED", "SIGNED", "LONG", "SHORT",
  "AUTO", "STATIC", "EXTERN", "REGISTER", "TYPEDEF", "STRUCT", "UNION",
  "ENUM", "SIZEOF", "IF", "ELSE", "DO", "WHILE", "FOR", "SWITCH", "CASE",
  "DEFAULT", "BREAK", "RETURN", "CONTINUE", "LPAREN", "RPAREN", "LBRACE",
  "RBRACE", "LBRACKET", "RBRACKET", "SEMICOLON", "COMMA", "COLON", "DOT",
  "ARROW", "AMP", "ASSIGN", "PLUS", "MINUS", "STAR", "SLASH", "MOD", "NOT",
  "EQ", "NEQ", "LT", "GT", "LE", "GE", "AND", "OR", "INC", "DEC",
  "ADD_ASSIGN", "SUB_ASSIGN", "MUL_ASSIGN", "DIV_ASSIGN", "MOD_ASSIGN",
  "ADDR", "UMINUS", "LOWER_THAN_ELSE", "$accept", "program", "$@1",
  "translation_unit", "top_item", "storage_class_opt", "type_spec",
  "decl_specs", "declaration", "declarator_list", "declarator",
  "pointer_stars", "array_suffix", "typedef_decl", "struct_or_union_spec",
  "$@2", "$@3", "$@4", "$@5", "$@6", "struct_body", "enum_spec", "$@7",
  "enum_body", "enumerator", "function_def", "$@8", "$@9", "param_list",
  "param_seq", "param_decl", "compound_stmt", "$@10", "block_items",
  "block_item", "statement", "for_init", "for_cond", "for_upd",
  "comma_expr", "switch_body", "expr", "call_args", YY_NULL
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    72,    74,    73,    75,    75,    76,    76,    76,    76,
      76,    77,    77,    77,    77,    77,    78,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,    79,    80,
      81,    81,    82,    82,    82,    82,    83,    83,    84,    84,
      85,    87,    88,    86,    89,    86,    86,    90,    91,    86,
      86,    92,    92,    94,    93,    93,    93,    95,    95,    95,
      96,    96,    98,    99,    97,   100,   100,   100,   101,   101,
     102,   102,   102,   104,   103,   105,   105,   106,   106,   106,
     106,   106,   107,   107,   107,   107,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   108,   108,   108,   109,   109,
     110,   110,   111,   111,   112,   112,   112,   113,   113,   113,
     113,   113,   113,   113,   113,   113,   113,   113,   113,   113,
     113,   113,   113,   113,   113,   113,   113,   113,   113,   113,
     113,   113,   113,   113,   113,   113,   113,   113,   113,   113,
     113,   113,   113,   113,   114,   114
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     2,     0,     2,     1,     1,     2,     2,
       2,     0,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     3,     4,     2,     2,     2,     2,     3,
       2,     2,     1,     1,     1,     1,     1,     1,     2,     3,
       1,     3,     2,     2,     3,     1,     1,     2,     3,     4,
       3,     0,     0,     7,     0,     5,     2,     0,     0,     7,
       2,     0,     2,     0,     6,     4,     2,     1,     3,     2,
       1,     3,     0,     0,     8,     0,     1,     1,     1,     3,
       3,     2,     1,     0,     4,     0,     2,     1,     1,     2,
       2,     2,     2,     1,     1,     5,     7,     5,     7,     7,
       7,     2,     2,     2,     3,     1,     2,     3,     1,     2,
       0,     1,     1,     3,     0,     5,     4,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       2,     2,     2,     2,     2,     2,     2,     3,     3,     3,
       3,     3,     3,     4,     3,     4,     4,     3,     3,     4,
       2,     1,     1,     1,     0,     1
};

/* YYDEFACT[STATE-NAME] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       2,     0,     4,     1,    11,    12,    13,    14,    15,     0,
       0,     0,     0,     5,     0,     0,     7,     0,     0,     0,
       6,    16,    17,    18,    19,    20,    34,    35,    33,    32,
       0,    36,    37,    56,    54,    60,    66,     0,    38,    45,
      46,     0,    40,     0,    10,     8,     9,    21,    22,    25,
      26,    27,    30,    28,    31,    50,     0,    61,     0,     0,
      70,     0,    67,     0,     0,    43,     0,    39,     0,    42,
      47,    23,     0,    29,    52,    11,    58,     0,     0,    65,
      69,   151,   152,   153,     0,     0,     0,     0,     0,     0,
       0,     0,    44,     0,    73,    45,    41,    24,    61,    55,
       0,    62,    61,     0,    71,    68,   154,     0,     0,   150,
       0,     0,     0,   132,   131,   130,   133,   134,    48,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   135,   136,     0,     0,     0,     0,     0,
       0,    11,    11,    11,    64,   155,   112,     0,   147,   148,
       0,     0,     0,   144,   137,   117,   118,   119,   120,   121,
     126,   127,   122,   123,   124,   125,   128,   129,   138,   139,
     140,   141,   142,    49,    76,    82,     0,    77,    78,    53,
      59,     0,   149,   146,   145,   143,    81,     0,     0,    11,
     113,    80,    83,    74,    79,    85,    11,     0,     0,     0,
       0,     0,     0,     0,     0,    84,    93,    87,     0,     0,
       0,    94,    86,    88,     0,     0,     0,     0,    11,     0,
     101,   103,     0,   102,    91,    89,    90,    92,     0,     0,
       0,   105,     0,     0,     0,     0,   104,     0,     0,     0,
       0,   108,   110,     0,   106,     0,    95,     0,    97,   107,
       0,   111,   109,   114,     0,     0,     0,     0,    96,    98,
      99,     0,     0,   100,     0,    85,    85,    11,    11
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,     4,    13,    14,    30,   100,   101,    41,
      42,    43,    65,   208,    31,    56,    98,    57,    58,   102,
      75,    32,    59,    61,    62,    20,    66,   141,   176,   177,
     178,   211,   195,   196,   212,   213,   233,   242,   250,   145,
     257,   214,   147
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -174
static const yytype_int16 yypact[] =
{
    -174,     3,  -174,  -174,   259,  -174,  -174,  -174,  -174,   907,
       9,    16,    12,  -174,   907,     4,  -174,   -25,    79,    90,
    -174,  -174,  -174,  -174,  -174,  -174,    39,    44,   161,   126,
     131,  -174,  -174,    98,  -174,    99,   105,   141,  -174,    51,
    -174,    34,  -174,     5,  -174,  -174,  -174,  -174,  -174,    47,
    -174,  -174,  -174,   146,  -174,  -174,   121,  -174,   129,   135,
     130,   -24,  -174,   456,   456,   142,   148,  -174,     6,  -174,
    -174,  -174,   162,  -174,  -174,   133,  -174,   141,   456,  -174,
     141,   134,  -174,  -174,   156,   329,   456,   456,   456,   456,
     456,   635,   824,   456,  -174,    -5,  -174,  -174,  -174,  -174,
       6,  -174,  -174,   -21,   824,  -174,   456,   179,   190,   142,
     890,   159,   474,    20,    20,    20,  -174,  -174,  -174,   456,
     456,   456,   456,   456,   456,   456,   456,   456,   456,   456,
     456,   456,   456,  -174,  -174,   456,   456,   456,   456,   456,
     664,    23,   138,   147,  -174,   155,   824,   163,  -174,  -174,
     164,   165,   456,  -174,   824,    77,    77,    20,    20,    20,
     914,   914,   -26,   -26,   -26,   -26,   898,   882,   824,   824,
     824,   824,   824,  -174,  -174,     7,   166,   167,  -174,  -174,
    -174,   456,  -174,  -174,  -174,    20,  -174,     8,   168,   172,
     824,  -174,  -174,  -174,  -174,  -174,   268,   169,   376,   171,
     173,   178,   157,   321,   175,  -174,  -174,  -174,   176,   177,
     180,  -174,  -174,  -174,   692,   456,   187,   456,   427,   456,
    -174,  -174,   720,  -174,  -174,  -174,  -174,  -174,   507,   184,
     540,  -174,     6,   451,   748,   573,  -174,   376,   456,   376,
      55,  -174,   456,   776,  -174,   170,   195,   606,  -174,  -174,
     196,   155,  -174,  -174,   376,   202,   376,    13,  -174,  -174,
    -174,   456,   203,  -174,   802,  -174,  -174,    84,   207
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -174,  -174,  -174,  -174,  -174,  -174,    -1,    -3,    -4,    15,
     181,    75,   174,   247,    -2,  -174,  -174,  -174,  -174,  -174,
      -7,     0,  -174,   185,   213,  -174,  -174,  -174,  -174,  -174,
      63,    66,  -174,  -173,  -174,  -113,  -174,  -174,  -174,    19,
    -174,   -58,  -174
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -117
static const yytype_int16 yytable[] =
{
      16,    15,    18,     3,    19,    91,    92,    39,    69,    95,
     186,   191,    33,    38,    79,    36,    44,   144,    80,    35,
     104,    80,   120,   121,   122,   123,   124,   112,   113,   114,
     115,   116,   117,   174,    63,   140,   133,   134,     5,     6,
       7,     8,    64,   261,   262,    47,    34,    48,   146,    37,
      50,   263,    49,    71,    40,    70,    40,    40,    70,   -75,
      72,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,    67,    68,   168,   169,   170,
     171,   172,   133,   134,   111,   216,   -72,    81,    82,    83,
      63,   142,   267,   268,   185,   143,   249,    68,    64,     5,
       6,     7,     8,     9,    10,    11,    12,    84,   197,   151,
     198,   199,   200,   201,  -116,  -116,   202,   203,   204,    85,
      45,   192,  -116,   190,   246,   206,   248,   122,   123,   124,
      86,    46,    54,    87,    55,   -51,   -57,    88,   175,   133,
     134,   258,   -63,   260,    60,   222,    89,    90,     5,     6,
       7,     8,    73,     5,     6,     7,     8,   228,    74,   230,
     234,   235,     5,     6,     7,     8,    76,    51,    97,   106,
      52,    99,    77,    63,    53,   243,   179,    78,   107,   108,
     247,    93,   148,    94,   146,   180,   175,     5,     6,     7,
       8,   110,   207,   149,   209,   152,   210,   181,   220,   182,
     183,   184,   188,   264,   215,   192,   217,   253,   218,   189,
      81,    82,    83,   219,   229,   232,   223,   224,   225,   238,
     254,   226,     5,     6,     7,     8,     9,    10,    11,    12,
      84,   197,   256,   198,   199,   200,   201,  -115,  -115,   202,
     203,   204,    85,   259,   192,  -115,   265,   240,   206,    96,
     187,    17,   194,    86,   193,   109,    87,     0,     0,    -3,
      88,   251,   103,   207,   207,   209,   209,   210,   210,    89,
      90,    81,    82,    83,     5,     6,     7,     8,     9,    10,
      11,    12,     0,     5,     6,     7,     8,     9,    10,    11,
      12,    84,   197,   105,   198,   199,   200,   201,     0,     0,
     202,   203,   204,    85,     0,   192,   205,     0,     0,   206,
       0,     0,     0,     0,    86,     0,     0,    87,     0,     0,
       0,    88,     0,     0,    81,    82,    83,     0,     0,     0,
      89,    90,    81,    82,    83,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    84,     0,     0,     0,     0,    10,
      11,    12,    84,     0,     0,     0,    85,     0,     0,     0,
       0,     0,   221,     0,    85,     0,     0,    86,     0,     0,
      87,     0,     0,     0,    88,    86,     0,     0,    87,    81,
      82,    83,    88,    89,    90,     0,     0,     0,     0,     0,
       0,    89,    90,     0,     0,     0,     0,     0,     0,    84,
     197,     0,   198,   199,   200,   201,     0,     0,   202,   203,
     204,    85,     0,   192,     0,     0,     0,   206,     0,     0,
       0,     0,    86,     0,     0,    87,     0,     0,     0,    88,
      81,    82,    83,     0,     0,     0,     0,     0,    89,    90,
       0,     0,     5,     6,     7,     8,     0,     0,     0,     0,
      84,     0,     0,     0,    81,    82,    83,     0,     0,    81,
      82,    83,    85,     0,     0,     0,     0,     0,   231,     0,
       0,     0,     0,    86,    84,     0,    87,     0,     0,    84,
      88,     0,     0,     0,     0,     0,    85,     0,     0,    89,
      90,    85,   241,     0,     0,     0,     0,    86,     0,     0,
      87,     0,    86,     0,    88,    87,     0,     0,     0,    88,
     153,     0,     0,    89,    90,     0,     0,     0,    89,    90,
       0,   119,   120,   121,   122,   123,   124,     0,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   139,   237,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   119,   120,   121,   122,   123,   124,
       0,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   239,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   119,   120,   121,
     122,   123,   124,     0,   125,   126,   127,   128,   129,   130,
     131,   132,   133,   134,   135,   136,   137,   138,   139,   245,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     119,   120,   121,   122,   123,   124,     0,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   255,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   119,   120,   121,   122,   123,   124,     0,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   118,     0,     0,     0,     0,
       0,     0,   119,   120,   121,   122,   123,   124,     0,   125,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   173,     0,     0,     0,     0,     0,
       0,   119,   120,   121,   122,   123,   124,     0,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   139,   227,     0,     0,     0,     0,     0,   119,
     120,   121,   122,   123,   124,     0,   125,   126,   127,   128,
     129,   130,   131,   132,   133,   134,   135,   136,   137,   138,
     139,   236,     0,     0,     0,     0,     0,   119,   120,   121,
     122,   123,   124,     0,   125,   126,   127,   128,   129,   130,
     131,   132,   133,   134,   135,   136,   137,   138,   139,   244,
       0,     0,     0,     0,     0,   119,   120,   121,   122,   123,
     124,     0,   125,   126,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   137,   138,   139,   252,     0,     0,
       0,     0,     0,   119,   120,   121,   122,   123,   124,     0,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   266,     0,     0,     0,   119,
     120,   121,   122,   123,   124,     0,   125,   126,   127,   128,
     129,   130,   131,   132,   133,   134,   135,   136,   137,   138,
     139,   119,   120,   121,   122,   123,   124,     0,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   139,   150,     0,     0,    21,    22,    23,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
      10,    11,    12,    21,    22,    23,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,    10,    11,    12,
     120,   121,   122,   123,   124,     0,   125,   126,   127,   128,
     129,   130,   131,     0,   133,   134,   120,   121,   122,   123,
     124,     0,   125,   126,   127,   128,   129,   130,     0,     0,
     133,   134,   120,   121,   122,   123,   124,     0,     0,     0,
     127,   128,   129,   130,     0,     0,   133,   134
};

#define yypact_value_is_default(Yystate) \
  (!!((Yystate) == (-174)))

#define yytable_value_is_error(Yytable_value) \
  YYID (0)

static const yytype_int16 yycheck[] =
{
       4,     4,     4,     0,     4,    63,    64,     3,     3,     3,
       3,     3,     3,    14,    38,     3,    41,    38,    42,     3,
      78,    42,    48,    49,    50,    51,    52,    85,    86,    87,
      88,    89,    90,    10,    39,    93,    62,    63,    15,    16,
      17,    18,    47,    30,    31,     6,    37,     8,   106,    37,
       6,    38,    13,     6,    50,    50,    50,    50,    50,    36,
      13,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   131,   132,    41,    42,   135,   136,   137,
     138,   139,    62,    63,    85,   198,    35,     3,     4,     5,
      39,    98,   265,   266,   152,   102,    41,    42,    47,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,   110,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      41,    37,    38,   181,   237,    41,   239,    50,    51,    52,
      46,    41,     6,    49,     3,    37,    37,    53,   141,    62,
      63,   254,    37,   256,     3,   203,    62,    63,    15,    16,
      17,    18,     6,    15,    16,    17,    18,   215,    37,   217,
     218,   219,    15,    16,    17,    18,    37,     6,     6,    35,
       9,    38,    37,    39,    13,   233,    38,    47,    44,    45,
     238,    39,     3,    35,   242,    38,   189,    15,    16,    17,
      18,    35,   196,     3,   196,    36,   196,    42,    41,    36,
      36,    36,    36,   261,    35,    37,    35,    37,    35,    42,
       3,     4,     5,    35,    27,   218,    41,    41,    41,    35,
      25,    41,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    36,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    41,    37,    38,    43,   232,    41,    68,
     175,     4,   189,    46,   188,    81,    49,    -1,    -1,     0,
      53,   242,    77,   267,   268,   267,   268,   267,   268,    62,
      63,     3,     4,     5,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    80,    26,    27,    28,    29,    -1,    -1,
      32,    33,    34,    35,    -1,    37,    38,    -1,    -1,    41,
      -1,    -1,    -1,    -1,    46,    -1,    -1,    49,    -1,    -1,
      -1,    53,    -1,    -1,     3,     4,     5,    -1,    -1,    -1,
      62,    63,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    23,    -1,    -1,    -1,    -1,    20,
      21,    22,    23,    -1,    -1,    -1,    35,    -1,    -1,    -1,
      -1,    -1,    41,    -1,    35,    -1,    -1,    46,    -1,    -1,
      49,    -1,    -1,    -1,    53,    46,    -1,    -1,    49,     3,
       4,     5,    53,    62,    63,    -1,    -1,    -1,    -1,    -1,
      -1,    62,    63,    -1,    -1,    -1,    -1,    -1,    -1,    23,
      24,    -1,    26,    27,    28,    29,    -1,    -1,    32,    33,
      34,    35,    -1,    37,    -1,    -1,    -1,    41,    -1,    -1,
      -1,    -1,    46,    -1,    -1,    49,    -1,    -1,    -1,    53,
       3,     4,     5,    -1,    -1,    -1,    -1,    -1,    62,    63,
      -1,    -1,    15,    16,    17,    18,    -1,    -1,    -1,    -1,
      23,    -1,    -1,    -1,     3,     4,     5,    -1,    -1,     3,
       4,     5,    35,    -1,    -1,    -1,    -1,    -1,    41,    -1,
      -1,    -1,    -1,    46,    23,    -1,    49,    -1,    -1,    23,
      53,    -1,    -1,    -1,    -1,    -1,    35,    -1,    -1,    62,
      63,    35,    41,    -1,    -1,    -1,    -1,    46,    -1,    -1,
      49,    -1,    46,    -1,    53,    49,    -1,    -1,    -1,    53,
      36,    -1,    -1,    62,    63,    -1,    -1,    -1,    62,    63,
      -1,    47,    48,    49,    50,    51,    52,    -1,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    36,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    47,    48,    49,    50,    51,    52,
      -1,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    36,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    48,    49,
      50,    51,    52,    -1,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    36,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      47,    48,    49,    50,    51,    52,    -1,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    47,    48,    49,    50,    51,    52,    -1,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    47,    48,    49,    50,    51,    52,    -1,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    47,    48,    49,    50,    51,    52,    -1,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    41,    -1,    -1,    -1,    -1,    -1,    47,
      48,    49,    50,    51,    52,    -1,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    41,    -1,    -1,    -1,    -1,    -1,    47,    48,    49,
      50,    51,    52,    -1,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    41,
      -1,    -1,    -1,    -1,    -1,    47,    48,    49,    50,    51,
      52,    -1,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    41,    -1,    -1,
      -1,    -1,    -1,    47,    48,    49,    50,    51,    52,    -1,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    43,    -1,    -1,    -1,    47,
      48,    49,    50,    51,    52,    -1,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    47,    48,    49,    50,    51,    52,    -1,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,     3,    -1,    -1,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    -1,    -1,    -1,    -1,    -1,
      20,    21,    22,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    -1,    -1,    -1,    -1,    -1,    20,    21,    22,
      48,    49,    50,    51,    52,    -1,    54,    55,    56,    57,
      58,    59,    60,    -1,    62,    63,    48,    49,    50,    51,
      52,    -1,    54,    55,    56,    57,    58,    59,    -1,    -1,
      62,    63,    48,    49,    50,    51,    52,    -1,    -1,    -1,
      56,    57,    58,    59,    -1,    -1,    62,    63
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    73,    74,     0,    75,    15,    16,    17,    18,    19,
      20,    21,    22,    76,    77,    79,    80,    85,    86,    93,
      97,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      78,    86,    93,     3,    37,     3,     3,    37,    78,     3,
      50,    81,    82,    83,    41,    41,    41,     6,     8,    13,
       6,     6,     9,    13,     6,     3,    87,    89,    90,    94,
       3,    95,    96,    39,    47,    84,    98,    41,    42,     3,
      50,     6,    13,     6,    37,    92,    37,    37,    47,    38,
      42,     3,     4,     5,    23,    35,    46,    49,    53,    62,
      63,   113,   113,    39,    35,     3,    82,     6,    88,    38,
      79,    80,    91,    95,   113,    96,    35,    44,    45,    84,
      35,    78,   113,   113,   113,   113,   113,   113,    40,    47,
      48,    49,    50,    51,    52,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
     113,    99,    92,    92,    38,   111,   113,   114,     3,     3,
       3,    78,    36,    36,   113,   113,   113,   113,   113,   113,
     113,   113,   113,   113,   113,   113,   113,   113,   113,   113,
     113,   113,   113,    40,    10,    79,   100,   101,   102,    38,
      38,    42,    36,    36,    36,   113,     3,    83,    36,    42,
     113,     3,    37,   103,   102,   104,   105,    24,    26,    27,
      28,    29,    32,    33,    34,    38,    41,    80,    85,    86,
      93,   103,   106,   107,   113,    35,   107,    35,    35,    35,
      41,    41,   113,    41,    41,    41,    41,    41,   113,    27,
     113,    41,    79,   108,   113,   113,    41,    36,    35,    36,
      81,    41,   109,   113,    41,    36,   107,   113,   107,    41,
     110,   111,    41,    37,    25,    36,    36,   112,   107,    41,
     107,    30,    31,    38,   113,    43,    43,   105,   105
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  However,
   YYFAIL appears to be in use.  Nevertheless, it is formally deprecated
   in Bison 2.4.2's NEWS entry, where a plan to phase it out is
   discussed.  */

#define YYFAIL		goto yyerrlab
#if defined YYFAIL
  /* This is here to suppress warnings from the GCC cpp's
     -Wunused-macros.  Normally we don't worry about that warning, but
     some users do, and we want to make it easy for users to remove
     YYFAIL uses, which will produce warnings from Bison 2.5.  */
#endif

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                  \
do                                                              \
  if (yychar == YYEMPTY)                                        \
    {                                                           \
      yychar = (Token);                                         \
      yylval = (Value);                                         \
      YYPOPSTACK (yylen);                                       \
      yystate = *yyssp;                                         \
      goto yybackup;                                            \
    }                                                           \
  else                                                          \
    {                                                           \
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))

/* Error token number */
#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (YYID (N))                                                     \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (YYID (0))
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef __attribute__
/* This feature is available in gcc versions 2.5 and later.  */
# if (! defined __GNUC__ || __GNUC__ < 2 \
      || (__GNUC__ == 2 && __GNUC_MINOR__ < 5))
#  define __attribute__(Spec) /* empty */
# endif
#endif

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

__attribute__((__unused__))
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static unsigned
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
#else
static unsigned
yy_location_print_ (yyo, yylocp)
    FILE *yyo;
    YYLTYPE const * const yylocp;
#endif
{
  unsigned res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += fprintf (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += fprintf (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += fprintf (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += fprintf (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += fprintf (yyo, "-%d", end_col);
    }
  return res;
 }

#  define YY_LOCATION_PRINT(File, Loc)          \
  yy_location_print_ (File, &(Loc))

# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */
#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value, Location); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    YYLTYPE const * const yylocationp;
#endif
{
  FILE *yyo = yyoutput;
  YYUSE (yyo);
  if (!yyvaluep)
    return;
  YYUSE (yylocationp);
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
        break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    YYLTYPE const * const yylocationp;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  YY_LOCATION_PRINT (yyoutput, *yylocationp);
  YYFPRINTF (yyoutput, ": ");
  yy_symbol_value_print (yyoutput, yytype, yyvaluep, yylocationp);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, YYLTYPE *yylsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yylsp, yyrule)
    YYSTYPE *yyvsp;
    YYLTYPE *yylsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       , &(yylsp[(yyi + 1) - (yynrhs)])		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, yylsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return 1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return 2 if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYSIZE_T *yymsg_alloc, char **yymsg,
                yytype_int16 *yyssp, int yytoken)
{
  YYSIZE_T yysize0 = yytnamerr (YY_NULL, yytname[yytoken]);
  YYSIZE_T yysize = yysize0;
  enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULL;
  /* Arguments of yyformat. */
  char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
  /* Number of reported tokens (one for the "unexpected", one per
     "expected"). */
  int yycount = 0;

  /* There are many possibilities here to consider:
     - Assume YYFAIL is not used.  It's too flawed to consider.  See
       <http://lists.gnu.org/archive/html/bison-patches/2009-12/msg00024.html>
       for details.  YYERROR is fine as it does not invoke this
       function.
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yytoken != YYEMPTY)
    {
      int yyn = yypact[*yyssp];
      yyarg[yycount++] = yytname[yytoken];
      if (!yypact_value_is_default (yyn))
        {
          /* Start YYX at -YYN if negative to avoid negative indexes in
             YYCHECK.  In other words, skip the first -YYN actions for
             this state because they are default actions.  */
          int yyxbegin = yyn < 0 ? -yyn : 0;
          /* Stay within bounds of both yycheck and yytname.  */
          int yychecklim = YYLAST - yyn + 1;
          int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
          int yyx;

          for (yyx = yyxbegin; yyx < yyxend; ++yyx)
            if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR
                && !yytable_value_is_error (yytable[yyx + yyn]))
              {
                if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
                  {
                    yycount = 1;
                    yysize = yysize0;
                    break;
                  }
                yyarg[yycount++] = yytname[yyx];
                {
                  YYSIZE_T yysize1 = yysize + yytnamerr (YY_NULL, yytname[yyx]);
                  if (! (yysize <= yysize1
                         && yysize1 <= YYSTACK_ALLOC_MAXIMUM))
                    return 2;
                  yysize = yysize1;
                }
              }
        }
    }

  switch (yycount)
    {
# define YYCASE_(N, S)                      \
      case N:                               \
        yyformat = S;                       \
      break
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
# undef YYCASE_
    }

  {
    YYSIZE_T yysize1 = yysize + yystrlen (yyformat);
    if (! (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM))
      return 2;
    yysize = yysize1;
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return 1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yyarg[yyi++]);
          yyformat += 2;
        }
      else
        {
          yyp++;
          yyformat++;
        }
  }
  return 0;
}
#endif /* YYERROR_VERBOSE */

/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
#else
static void
yydestruct (yymsg, yytype, yyvaluep, yylocationp)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
    YYLTYPE *yylocationp;
#endif
{
  YYUSE (yyvaluep);
  YYUSE (yylocationp);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
        break;
    }
}




/* The lookahead symbol.  */
int yychar;


#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval YY_INITIAL_VALUE(yyval_default);

/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;


/* Number of syntax errors so far.  */
int yynerrs;


/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.
       `yyls': related to locations.

       Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    /* The location stack.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls;
    YYLTYPE *yylsp;

    /* The locations where the error started and ended.  */
    YYLTYPE yyerror_range[3];

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken = 0;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yyssp = yyss = yyssa;
  yyvsp = yyvs = yyvsa;
  yylsp = yyls = yylsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */
  yylsp[0] = yylloc;
  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;
	YYLTYPE *yyls1 = yyls;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yyls1, yysize * sizeof (*yylsp),
		    &yystacksize);

	yyls = yyls1;
	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
	YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location.  */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
/* Line 1792 of yacc.c  */
#line 88 "symtab_parser.y"
    { enter_scope("global"); }
    break;

  case 3:
/* Line 1792 of yacc.c  */
#line 90 "symtab_parser.y"
    { leave_scope(); print_all_saved_scopes(); }
    break;

  case 11:
/* Line 1792 of yacc.c  */
#line 108 "symtab_parser.y"
    { cur_sc = SC_NONE;     }
    break;

  case 12:
/* Line 1792 of yacc.c  */
#line 109 "symtab_parser.y"
    { cur_sc = SC_AUTO;     }
    break;

  case 13:
/* Line 1792 of yacc.c  */
#line 110 "symtab_parser.y"
    { cur_sc = SC_STATIC;   }
    break;

  case 14:
/* Line 1792 of yacc.c  */
#line 111 "symtab_parser.y"
    { cur_sc = SC_EXTERN;   }
    break;

  case 15:
/* Line 1792 of yacc.c  */
#line 112 "symtab_parser.y"
    { cur_sc = SC_REGISTER; }
    break;

  case 16:
/* Line 1792 of yacc.c  */
#line 117 "symtab_parser.y"
    { cur_bt = BT_INT;    strcpy(cur_type_buf,"int");    }
    break;

  case 17:
/* Line 1792 of yacc.c  */
#line 118 "symtab_parser.y"
    { cur_bt = BT_FLOAT;  strcpy(cur_type_buf,"float");  }
    break;

  case 18:
/* Line 1792 of yacc.c  */
#line 119 "symtab_parser.y"
    { cur_bt = BT_CHAR;   strcpy(cur_type_buf,"char");   }
    break;

  case 19:
/* Line 1792 of yacc.c  */
#line 120 "symtab_parser.y"
    { cur_bt = BT_DOUBLE; strcpy(cur_type_buf,"double"); }
    break;

  case 20:
/* Line 1792 of yacc.c  */
#line 121 "symtab_parser.y"
    { cur_bt = BT_VOID;   strcpy(cur_type_buf,"void");   }
    break;

  case 21:
/* Line 1792 of yacc.c  */
#line 122 "symtab_parser.y"
    { cur_bt = BT_INT;  strcpy(cur_type_buf,"unsigned int"); }
    break;

  case 22:
/* Line 1792 of yacc.c  */
#line 123 "symtab_parser.y"
    { cur_bt = BT_CHAR; strcpy(cur_type_buf,"unsigned char");}
    break;

  case 23:
/* Line 1792 of yacc.c  */
#line 124 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"unsigned long int"); }
    break;

  case 24:
/* Line 1792 of yacc.c  */
#line 125 "symtab_parser.y"
    { cur_bt=BT_INT; strcpy(cur_type_buf,"unsigned long long"); }
    break;

  case 25:
/* Line 1792 of yacc.c  */
#line 126 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"unsigned long"); }
    break;

  case 26:
/* Line 1792 of yacc.c  */
#line 127 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"signed int");    }
    break;

  case 27:
/* Line 1792 of yacc.c  */
#line 128 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"long int");       }
    break;

  case 28:
/* Line 1792 of yacc.c  */
#line 129 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"long long");      }
    break;

  case 29:
/* Line 1792 of yacc.c  */
#line 130 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"long long int");  }
    break;

  case 30:
/* Line 1792 of yacc.c  */
#line 131 "symtab_parser.y"
    { cur_bt=BT_DOUBLE; strcpy(cur_type_buf,"long double");  }
    break;

  case 31:
/* Line 1792 of yacc.c  */
#line 132 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"short int");      }
    break;

  case 32:
/* Line 1792 of yacc.c  */
#line 133 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"short");          }
    break;

  case 33:
/* Line 1792 of yacc.c  */
#line 134 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"long");           }
    break;

  case 34:
/* Line 1792 of yacc.c  */
#line 135 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"unsigned");       }
    break;

  case 35:
/* Line 1792 of yacc.c  */
#line 136 "symtab_parser.y"
    { cur_bt=BT_INT;  strcpy(cur_type_buf,"signed");         }
    break;

  case 36:
/* Line 1792 of yacc.c  */
#line 137 "symtab_parser.y"
    { cur_bt = BT_STRUCT; }
    break;

  case 37:
/* Line 1792 of yacc.c  */
#line 138 "symtab_parser.y"
    { cur_bt = BT_ENUM;   }
    break;

  case 42:
/* Line 1792 of yacc.c  */
#line 157 "symtab_parser.y"
    {
            char ts[512]; snprintf(ts,sizeof(ts),"%s *",cur_type_buf);
            sym_insert(current_scope,(yyvsp[(2) - (2)].sval),KIND_VAR,cur_bt,ts,cur_sc,8,
                       (yylsp[(2) - (2)]).first_line,(yylsp[(2) - (2)]).first_column,current_file,NULL);
            free((yyvsp[(2) - (2)].sval));
        }
    break;

  case 43:
/* Line 1792 of yacc.c  */
#line 164 "symtab_parser.y"
    {
            char ts[512]; snprintf(ts,sizeof(ts),"%s[]",cur_type_buf);
            sym_insert(current_scope,(yyvsp[(1) - (2)].sval),KIND_VAR,cur_bt,ts,cur_sc,-1,
                       (yylsp[(1) - (2)]).first_line,(yylsp[(1) - (2)]).first_column,current_file,NULL);
            free((yyvsp[(1) - (2)].sval));
        }
    break;

  case 44:
/* Line 1792 of yacc.c  */
#line 171 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(1) - (3)].sval),KIND_VAR,cur_bt,cur_type_buf,cur_sc,
                       base_size(cur_bt),
                       (yylsp[(1) - (3)]).first_line,(yylsp[(1) - (3)]).first_column,current_file,"<init>");
            free((yyvsp[(1) - (3)].sval));
        }
    break;

  case 45:
/* Line 1792 of yacc.c  */
#line 178 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(1) - (1)].sval),KIND_VAR,cur_bt,cur_type_buf,cur_sc,
                       base_size(cur_bt),
                       (yylsp[(1) - (1)]).first_line,(yylsp[(1) - (1)]).first_column,current_file,NULL);
            free((yyvsp[(1) - (1)].sval));
        }
    break;

  case 50:
/* Line 1792 of yacc.c  */
#line 196 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(3) - (3)].sval),KIND_TYPEDEF,cur_bt,cur_type_buf,
                       SC_NONE,0,(yylsp[(3) - (3)]).first_line,(yylsp[(3) - (3)]).first_column,current_file,NULL);
            free((yyvsp[(3) - (3)].sval));
        }
    break;

  case 51:
/* Line 1792 of yacc.c  */
#line 206 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(2) - (2)].sval),KIND_STRUCT_TAG,BT_STRUCT,"struct",
                       SC_NONE,-1,(yylsp[(2) - (2)]).first_line,(yylsp[(2) - (2)]).first_column,current_file,NULL);
        }
    break;

  case 52:
/* Line 1792 of yacc.c  */
#line 210 "symtab_parser.y"
    { enter_scope((yyvsp[(2) - (4)].sval)); free((yyvsp[(2) - (4)].sval)); }
    break;

  case 53:
/* Line 1792 of yacc.c  */
#line 211 "symtab_parser.y"
    { leave_scope(); }
    break;

  case 54:
/* Line 1792 of yacc.c  */
#line 212 "symtab_parser.y"
    { enter_scope("anon-struct"); }
    break;

  case 55:
/* Line 1792 of yacc.c  */
#line 213 "symtab_parser.y"
    { leave_scope(); }
    break;

  case 56:
/* Line 1792 of yacc.c  */
#line 214 "symtab_parser.y"
    { free((yyvsp[(2) - (2)].sval)); }
    break;

  case 57:
/* Line 1792 of yacc.c  */
#line 216 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(2) - (2)].sval),KIND_UNION_TAG,BT_UNION,"union",
                       SC_NONE,-1,(yylsp[(2) - (2)]).first_line,(yylsp[(2) - (2)]).first_column,current_file,NULL);
        }
    break;

  case 58:
/* Line 1792 of yacc.c  */
#line 220 "symtab_parser.y"
    { enter_scope((yyvsp[(2) - (4)].sval)); free((yyvsp[(2) - (4)].sval)); }
    break;

  case 59:
/* Line 1792 of yacc.c  */
#line 221 "symtab_parser.y"
    { leave_scope(); }
    break;

  case 60:
/* Line 1792 of yacc.c  */
#line 222 "symtab_parser.y"
    { free((yyvsp[(2) - (2)].sval)); }
    break;

  case 63:
/* Line 1792 of yacc.c  */
#line 233 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(2) - (2)].sval),KIND_STRUCT_TAG,BT_ENUM,"enum",
                       SC_NONE,4,(yylsp[(2) - (2)]).first_line,(yylsp[(2) - (2)]).first_column,current_file,NULL);
            free((yyvsp[(2) - (2)].sval));
        }
    break;

  case 66:
/* Line 1792 of yacc.c  */
#line 240 "symtab_parser.y"
    { free((yyvsp[(2) - (2)].sval)); }
    break;

  case 70:
/* Line 1792 of yacc.c  */
#line 251 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(1) - (1)].sval),KIND_ENUM_CONST,BT_INT,"int",
                       SC_NONE,4,(yylsp[(1) - (1)]).first_line,(yylsp[(1) - (1)]).first_column,current_file,NULL);
            free((yyvsp[(1) - (1)].sval));
        }
    break;

  case 71:
/* Line 1792 of yacc.c  */
#line 257 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(1) - (3)].sval),KIND_ENUM_CONST,BT_INT,"int",
                       SC_NONE,4,(yylsp[(1) - (3)]).first_line,(yylsp[(1) - (3)]).first_column,current_file,"<const>");
            free((yyvsp[(1) - (3)].sval));
        }
    break;

  case 72:
/* Line 1792 of yacc.c  */
#line 267 "symtab_parser.y"
    {
            char ts[512]; snprintf(ts,sizeof(ts),"%s()",cur_type_buf);
            sym_insert(current_scope,(yyvsp[(2) - (2)].sval),KIND_FUNC,cur_bt,ts,cur_sc,0,
                       (yylsp[(2) - (2)]).first_line,(yylsp[(2) - (2)]).first_column,current_file,NULL);
        }
    break;

  case 73:
/* Line 1792 of yacc.c  */
#line 272 "symtab_parser.y"
    { enter_scope((yyvsp[(2) - (4)].sval)); free((yyvsp[(2) - (4)].sval)); }
    break;

  case 74:
/* Line 1792 of yacc.c  */
#line 275 "symtab_parser.y"
    { leave_scope(); }
    break;

  case 80:
/* Line 1792 of yacc.c  */
#line 291 "symtab_parser.y"
    {
            char ts[512]; snprintf(ts,sizeof(ts),"%s *",cur_type_buf);
            sym_insert(current_scope,(yyvsp[(3) - (3)].sval),KIND_PARAM,cur_bt,ts,SC_NONE,8,
                       (yylsp[(3) - (3)]).first_line,(yylsp[(3) - (3)]).first_column,current_file,NULL);
            free((yyvsp[(3) - (3)].sval));
        }
    break;

  case 81:
/* Line 1792 of yacc.c  */
#line 298 "symtab_parser.y"
    {
            sym_insert(current_scope,(yyvsp[(2) - (2)].sval),KIND_PARAM,cur_bt,cur_type_buf,SC_NONE,
                       base_size(cur_bt),(yylsp[(2) - (2)]).first_line,(yylsp[(2) - (2)]).first_column,current_file,NULL);
            free((yyvsp[(2) - (2)].sval));
        }
    break;

  case 83:
/* Line 1792 of yacc.c  */
#line 308 "symtab_parser.y"
    { enter_scope("block"); }
    break;

  case 84:
/* Line 1792 of yacc.c  */
#line 308 "symtab_parser.y"
    { leave_scope(); }
    break;

  case 146:
/* Line 1792 of yacc.c  */
#line 388 "symtab_parser.y"
    { free((yyvsp[(3) - (4)].sval)); }
    break;

  case 147:
/* Line 1792 of yacc.c  */
#line 389 "symtab_parser.y"
    { free((yyvsp[(1) - (3)].sval)); free((yyvsp[(3) - (3)].sval)); }
    break;

  case 148:
/* Line 1792 of yacc.c  */
#line 390 "symtab_parser.y"
    { free((yyvsp[(1) - (3)].sval)); free((yyvsp[(3) - (3)].sval)); }
    break;

  case 149:
/* Line 1792 of yacc.c  */
#line 392 "symtab_parser.y"
    {
            Symbol *s = sym_lookup(current_scope,(yyvsp[(1) - (4)].sval));
            if (s) sym_add_use(s,(yylsp[(1) - (4)]).first_line,(yylsp[(1) - (4)]).first_column);
            else fprintf(stderr,"Undeclared function '%s' at line %d\n",(yyvsp[(1) - (4)].sval),(yylsp[(1) - (4)]).first_line);
            free((yyvsp[(1) - (4)].sval));
        }
    break;

  case 150:
/* Line 1792 of yacc.c  */
#line 399 "symtab_parser.y"
    {
            Symbol *s = sym_lookup(current_scope,(yyvsp[(1) - (2)].sval));
            if (s) sym_add_use(s,(yylsp[(1) - (2)]).first_line,(yylsp[(1) - (2)]).first_column);
            free((yyvsp[(1) - (2)].sval));
        }
    break;

  case 151:
/* Line 1792 of yacc.c  */
#line 405 "symtab_parser.y"
    {
            Symbol *s = sym_lookup(current_scope,(yyvsp[(1) - (1)].sval));
            if (s) sym_add_use(s,(yylsp[(1) - (1)]).first_line,(yylsp[(1) - (1)]).first_column);
            else if (current_scope->level>0)
                fprintf(stderr,"Undeclared '%s' at line %d\n",(yyvsp[(1) - (1)].sval),(yylsp[(1) - (1)]).first_line);
            free((yyvsp[(1) - (1)].sval));
        }
    break;

  case 152:
/* Line 1792 of yacc.c  */
#line 412 "symtab_parser.y"
    { free((yyvsp[(1) - (1)].sval)); }
    break;

  case 153:
/* Line 1792 of yacc.c  */
#line 413 "symtab_parser.y"
    { free((yyvsp[(1) - (1)].sval)); }
    break;


/* Line 1792 of yacc.c  */
#line 2442 "symtab_parser.tab.c"
      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYEMPTY : YYTRANSLATE (yychar);

  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
# define YYSYNTAX_ERROR yysyntax_error (&yymsg_alloc, &yymsg, \
                                        yyssp, yytoken)
      {
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = YYSYNTAX_ERROR;
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == 1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = (char *) YYSTACK_ALLOC (yymsg_alloc);
            if (!yymsg)
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = 2;
              }
            else
              {
                yysyntax_error_status = YYSYNTAX_ERROR;
                yymsgp = yymsg;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == 2)
          goto yyexhaustedlab;
      }
# undef YYSYNTAX_ERROR
#endif
    }

  yyerror_range[1] = yylloc;

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval, &yylloc);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  yyerror_range[1] = yylsp[1-yylen];
  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  /* Using YYLLOC is tempting, but would change the location of
     the lookahead.  YYLOC is available though.  */
  YYLLOC_DEFAULT (yyloc, yyerror_range, 2);
  *++yylsp = yyloc;

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined yyoverflow || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


/* Line 2055 of yacc.c  */
#line 418 "symtab_parser.y"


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
