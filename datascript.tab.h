
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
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


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     LOAD = 258,
     FILE_KW = 259,
     AS = 260,
     SHOW = 261,
     ROWS = 262,
     WHERE = 263,
     TABLE_KW = 264,
     CHOOSE = 265,
     COLUMNS = 266,
     GROUP = 267,
     BY = 268,
     SUM = 269,
     COUNT = 270,
     AVG = 271,
     MIN_KW = 272,
     MAX_KW = 273,
     ORDER = 274,
     DESC = 275,
     FIRST = 276,
     LAST = 277,
     SUMMARIZE = 278,
     RENAME = 279,
     COLUMN = 280,
     REMOVE = 281,
     SAVE = 282,
     TO = 283,
     JOIN = 284,
     WITH = 285,
     ON = 286,
     LIMIT = 287,
     OFFSET = 288,
     COMPUTE = 289,
     AND = 290,
     OR = 291,
     NOT = 292,
     GE = 293,
     LE = 294,
     NE = 295,
     EQEQ = 296,
     GT = 297,
     LT = 298,
     ASSIGN = 299,
     COMMA = 300,
     DOT = 301,
     LPAREN = 302,
     RPAREN = 303,
     PLUS = 304,
     MINUS = 305,
     STAR = 306,
     SLASH = 307,
     NEWLINE = 308,
     INVALID = 309,
     IDENTIFIER = 310,
     STRING = 311,
     NUMBER = 312
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1676 of yacc.c  */
#line 1358 "datascript.y"

    char* str;
    StrList* slist;
    OrderSpecList* olist;
    Expr* expr;
    Stmt* stmt;



/* Line 1676 of yacc.c  */
#line 119 "datascript.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


