%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct StrList StrList;
typedef struct OrderSpecList OrderSpecList;
typedef struct Expr Expr;
typedef struct Stmt Stmt;

#include "datascript.tab.h"

int yycolumn = 1;

#define YY_USER_ACTION yycolumn += yyleng;

static char* strip_quotes(const char* text)
{
    size_t len = strlen(text);
    if (len >= 2) {
        char* s = (char*)malloc(len - 1);
        if (!s) return NULL;
        memcpy(s, text + 1, len - 2);
        s[len - 2] = '\0';
        return s;
    }
    return strdup(text);
}
%}

%option noyywrap yylineno caseless
%option nodefault

ID      [a-zA-Z_][a-zA-Z0-9_]*
NUM     [0-9]+(\.[0-9]+)?
STR     \'([^\'\\\n]|(\\.))*\'|\"([^\"\\\n]|(\\.))*\"

%%

[ \t\r]+            ;
\#[^\n]*             ;
\n                  { yycolumn = 1; return NEWLINE; }

"LOAD"              { return LOAD; }
"FILE"              { return FILE_KW; }
"AS"                { return AS; }
"SHOW"              { return SHOW; }
"ROWS"              { return ROWS; }
"WHERE"             { return WHERE; }
"CHOOSE"            { return CHOOSE; }
"COLUMNS"           { return COLUMNS; }
"GROUP"             { return GROUP; }
"BY"                { return BY; }
"SUM"               { return SUM; }
"COUNT"             { return COUNT; }
"AVG"               { return AVG; }
"MIN"               { return MIN_KW; }
"MAX"               { return MAX_KW; }
"ORDER"             { return ORDER; }
"DESC"              { return DESC; }
"FIRST"             { return FIRST; }
"LAST"              { return LAST; }
"TABLE"             { return TABLE_KW; }
"SUMMARIZE"         { return SUMMARIZE; }
"RENAME"            { return RENAME; }
"COLUMN"            { return COLUMN; }
"REMOVE"            { return REMOVE; }
"SAVE"              { return SAVE; }
"TO"                { return TO; }
"AND"               { return AND; }
"OR"                { return OR; }
"NOT"               { return NOT; }
"JOIN"              { return JOIN; }
"WITH"              { return WITH; }
"ON"                { return ON; }
"LIMIT"             { return LIMIT; }
"OFFSET"            { return OFFSET; }
"COMPUTE"           { return COMPUTE; }

">="                { return GE; }
"<="                { return LE; }
"!="                { return NE; }
"=="                { return EQEQ; }
">"                 { return GT; }
"<"                 { return LT; }
"="                 { return ASSIGN; }
","                 { return COMMA; }
"."                 { return DOT; }
"("                 { return LPAREN; }
")"                 { return RPAREN; }
"+"                 { return PLUS; }
"-"                 { return MINUS; }
"*"                 { return STAR; }
"/"                 { return SLASH; }

{NUM}               { yylval.str = strdup(yytext); return NUMBER; }
{STR}               { yylval.str = strip_quotes(yytext); return STRING; }
{ID}                { yylval.str = strdup(yytext); return IDENTIFIER; }

.                   { return INVALID; }

%%