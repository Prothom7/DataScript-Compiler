%{
#include <stdio.h>
%}

/* Tell flex we will handle yywrap ourselves */
%option noyywrap

%%

"LOAD"       { printf("Keyword: LOAD\n"); }
"FILE"       { printf("Keyword: FILE\n"); }
"AS"         { printf("Keyword: AS\n"); }
"SHOW"       { printf("Keyword: SHOW\n"); }
"ROWS"       { printf("Keyword: ROWS\n"); }
"WHERE"      { printf("Keyword: WHERE\n"); }
"CHOOSE"     { printf("Keyword: CHOOSE\n"); }
"COLUMNS"    { printf("Keyword: COLUMNS\n"); }
"GROUP"      { printf("Keyword: GROUP\n"); }
"BY"         { printf("Keyword: BY\n"); }
"SUM"        { printf("Keyword: SUM\n"); }
"ORDER"      { printf("Keyword: ORDER\n"); }
"DESC"       { printf("Keyword: DESC\n"); }
"FIRST"      { printf("Keyword: FIRST\n"); }
"LAST"       { printf("Keyword: LAST\n"); }
"SUMMARIZE"  { printf("Keyword: SUMMARIZE\n"); }
"RENAME"     { printf("Keyword: RENAME\n"); }
"COLUMN"     { printf("Keyword: COLUMN\n"); }
"REMOVE"     { printf("Keyword: REMOVE\n"); }
"TO"         { printf("Keyword: TO\n"); }

">="         { printf("Operator: >=\n"); }
"<="         { printf("Operator: <=\n"); }
"!="         { printf("Operator: !=\n"); }
">"          { printf("Operator: >\n"); }
"<"          { printf("Operator: <\n"); }
"="          { printf("Operator: =\n"); }

[0-9]+(\.[0-9]+)?   { printf("Number: %s\n", yytext); }

[a-zA-Z_][a-zA-Z0-9_]*   { printf("Identifier: %s\n", yytext); }

\'[^\']*\'      { printf("String: %s\n", yytext); }

[ \t\n]+        { /* Ignore whitespace */ }

.               { printf("Unknown token: %s\n", yytext); }

%%

int main() {
    printf("Enter your DataScript command:\n");
    yylex();
    return 0;
}
