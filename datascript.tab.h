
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

/* "%code requires" blocks.  */

/* Line 1676 of yacc.c  */
#line 160 "datascript.y"

typedef struct ColList ColList;



/* Line 1676 of yacc.c  */
#line 46 "datascript.tab.h"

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
     ORDER = 270,
     DESC = 271,
     FIRST = 272,
     LAST = 273,
     SUMMARIZE = 274,
     RENAME = 275,
     COLUMN = 276,
     REMOVE = 277,
     SAVE = 278,
     TO = 279,
     GE = 280,
     LE = 281,
     NE = 282,
     EQEQ = 283,
     GT = 284,
     LT = 285,
     ASSIGN = 286,
     COMMA = 287,
     DOT = 288,
     NEWLINE = 289,
     INVALID = 290,
     IDENTIFIER = 291,
     STRING = 292,
     NUMBER = 293
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1676 of yacc.c  */
#line 164 "datascript.y"

    char* str;
    ColList* cols;



/* Line 1676 of yacc.c  */
#line 108 "datascript.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


