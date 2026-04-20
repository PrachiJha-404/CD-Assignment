/* A Bison parser, made by GNU Bison 2.7.  */

/* Bison interface for Yacc-like parsers in C
   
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
/* Line 2058 of yacc.c  */
#line 57 "symtab_parser.y"

    char *sval;
    int   ival;


/* Line 2058 of yacc.c  */
#line 134 "symtab_parser.tab.h"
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
