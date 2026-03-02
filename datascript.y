%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(const char *s);
extern FILE* yyin;

extern int yylineno;

#define MAX_DF 128
#define MAX_COLS 256

typedef struct ColList {
    char* items[MAX_COLS];
    int count;
} ColList;

typedef struct {
    char name[64];
    char source_file[256];
    char columns[MAX_COLS][64];
    int col_count;
} DataFrameInfo;

static DataFrameInfo tables[MAX_DF];
static int table_count = 0;
static FILE* pyout = NULL;

static DataFrameInfo* find_table(const char* name)
{
    int i;
    for (i = 0; i < table_count; i++) {
        if (strcmp(tables[i].name, name) == 0) {
            return &tables[i];
        }
    }
    return NULL;
}

static DataFrameInfo* require_table(const char* name)
{
    DataFrameInfo* t = find_table(name);
    if (!t) {
        fprintf(stderr, "Semantic Error (line %d): dataframe '%s' not found\n", yylineno, name);
        exit(1);
    }
    return t;
}

static void add_table(const char* name, const char* file)
{
    if (find_table(name)) {
        fprintf(stderr, "Semantic Error (line %d): dataframe '%s' already exists\n", yylineno, name);
        exit(1);
    }
    if (table_count >= MAX_DF) {
        fprintf(stderr, "Semantic Error: too many dataframes\n");
        exit(1);
    }
    strncpy(tables[table_count].name, name, sizeof(tables[table_count].name) - 1);
    tables[table_count].name[sizeof(tables[table_count].name) - 1] = '\0';
    strncpy(tables[table_count].source_file, file, sizeof(tables[table_count].source_file) - 1);
    tables[table_count].source_file[sizeof(tables[table_count].source_file) - 1] = '\0';
    tables[table_count].col_count = 0;
    table_count++;
}

static int has_column(DataFrameInfo* t, const char* col)
{
    int i;
    for (i = 0; i < t->col_count; i++) {
        if (strcmp(t->columns[i], col) == 0) {
            return 1;
        }
    }
    return 0;
}

static void add_column(DataFrameInfo* t, const char* col)
{
    if (has_column(t, col)) return;
    if (t->col_count >= MAX_COLS) {
        fprintf(stderr, "Semantic Error: too many columns tracked for '%s'\n", t->name);
        exit(1);
    }
    strncpy(t->columns[t->col_count], col, sizeof(t->columns[t->col_count]) - 1);
    t->columns[t->col_count][sizeof(t->columns[t->col_count]) - 1] = '\0';
    t->col_count++;
}

static void require_or_learn_column(DataFrameInfo* t, const char* col)
{
    if (t->col_count > 0 && !has_column(t, col)) {
        fprintf(stderr, "Semantic Error (line %d): column '%s' not found in dataframe '%s'\n", yylineno, col, t->name);
        exit(1);
    }
    add_column(t, col);
}

static void remove_column(DataFrameInfo* t, const char* col)
{
    int i;
    for (i = 0; i < t->col_count; i++) {
        if (strcmp(t->columns[i], col) == 0) {
            int j;
            for (j = i; j < t->col_count - 1; j++) {
                strcpy(t->columns[j], t->columns[j + 1]);
            }
            t->col_count--;
            return;
        }
    }
}

static ColList* make_col_list(const char* first)
{
    ColList* list = (ColList*)malloc(sizeof(ColList));
    if (!list) {
        fprintf(stderr, "Out of memory\n");
        exit(1);
    }
    list->count = 0;
    list->items[list->count++] = strdup(first);
    return list;
}

static ColList* append_col(ColList* list, const char* col)
{
    if (list->count >= MAX_COLS) {
        fprintf(stderr, "Too many columns in list\n");
        exit(1);
    }
    list->items[list->count++] = strdup(col);
    return list;
}

static void free_col_list(ColList* list)
{
    int i;
    for (i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list);
}

static void emit_header(void)
{
    fprintf(pyout, "import pandas as pd\n");
    fprintf(pyout, "import matplotlib.pyplot as plt\n\n");
}

static const char* py_op(const char* op)
{
    return op;
}
%}

%code requires {
typedef struct ColList ColList;
}

%union {
    char* str;
    ColList* cols;
}

%token LOAD FILE_KW AS
%token SHOW ROWS WHERE TABLE_KW
%token CHOOSE COLUMNS
%token GROUP BY SUM
%token ORDER DESC
%token FIRST LAST
%token SUMMARIZE
%token RENAME COLUMN REMOVE
%token SAVE TO
%token GE LE NE EQEQ GT LT ASSIGN COMMA DOT
%token NEWLINE INVALID
%token <str> IDENTIFIER STRING NUMBER

%type <str> relop
%type <cols> column_list

%%

program
    : program line
    | line
    ;

line
    : NEWLINE
    | statement NEWLINE
    ;

statement
    : LOAD FILE_KW STRING AS IDENTIFIER
      {
          add_table($5, $3);
          fprintf(pyout, "%s = pd.read_csv('%s')\n", $5, $3);
          free($3); free($5);
      }
    | SHOW ROWS WHERE IDENTIFIER DOT IDENTIFIER relop NUMBER
      {
          DataFrameInfo* t = require_table($4);
          require_or_learn_column(t, $6);
          fprintf(pyout, "print(%s[%s['%s'] %s %s])\n", $4, $4, $6, py_op($7), $8);
          free($4); free($6); free($7); free($8);
      }
    | SHOW ROWS WHERE IDENTIFIER DOT IDENTIFIER relop STRING
      {
          DataFrameInfo* t = require_table($4);
          require_or_learn_column(t, $6);
          fprintf(pyout, "print(%s[%s['%s'] %s '%s'])\n", $4, $4, $6, py_op($7), $8);
          free($4); free($6); free($7); free($8);
      }
    | CHOOSE COLUMNS IDENTIFIER column_list
      {
          int i;
          DataFrameInfo* t = require_table($3);
          fprintf(pyout, "print(%s[[", $3);
          for (i = 0; i < $4->count; i++) {
              require_or_learn_column(t, $4->items[i]);
              fprintf(pyout, "'%s'%s", $4->items[i], (i == $4->count - 1) ? "" : ", ");
          }
          fprintf(pyout, "]])\n");
          free($3);
          free_col_list($4);
      }
    | GROUP BY IDENTIFIER BY IDENTIFIER SUM IDENTIFIER
      {
          DataFrameInfo* t = require_table($3);
          require_or_learn_column(t, $5);
          require_or_learn_column(t, $7);
          fprintf(pyout, "print(%s.groupby('%s', as_index=False)['%s'].sum())\n", $3, $5, $7);
          free($3); free($5); free($7);
      }
    | ORDER BY IDENTIFIER BY IDENTIFIER
      {
          DataFrameInfo* t = require_table($3);
          require_or_learn_column(t, $5);
          fprintf(pyout, "%s = %s.sort_values(by='%s', ascending=True)\n", $3, $3, $5);
          free($3); free($5);
      }
    | ORDER BY IDENTIFIER BY IDENTIFIER DESC
      {
          DataFrameInfo* t = require_table($3);
          require_or_learn_column(t, $5);
          fprintf(pyout, "%s = %s.sort_values(by='%s', ascending=False)\n", $3, $3, $5);
          free($3); free($5);
      }
    | SHOW TABLE_KW IDENTIFIER
      {
          require_table($3);
          fprintf(pyout, "print(%s)\n", $3);
          free($3);
      }
    | SHOW FIRST IDENTIFIER NUMBER
      {
          require_table($3);
          fprintf(pyout, "print(%s.head(%s))\n", $3, $4);
          free($3); free($4);
      }
    | SHOW LAST IDENTIFIER NUMBER
      {
          require_table($3);
          fprintf(pyout, "print(%s.tail(%s))\n", $3, $4);
          free($3); free($4);
      }
    | SUMMARIZE IDENTIFIER
      {
          require_table($2);
          fprintf(pyout, "print(%s.describe(include='all'))\n", $2);
          free($2);
      }
    | RENAME COLUMN IDENTIFIER IDENTIFIER ASSIGN IDENTIFIER
      {
          DataFrameInfo* t = require_table($3);
          require_or_learn_column(t, $4);
          if (t->col_count > 0 && has_column(t, $6)) {
              fprintf(stderr, "Semantic Error (line %d): target column '%s' already exists in dataframe '%s'\n", yylineno, $6, $3);
              exit(1);
          }
          remove_column(t, $4);
          add_column(t, $6);
          fprintf(pyout, "%s = %s.rename(columns={'%s': '%s'})\n", $3, $3, $4, $6);
          free($3); free($4); free($6);
      }
    | REMOVE COLUMN IDENTIFIER IDENTIFIER
      {
          DataFrameInfo* t = require_table($3);
          require_or_learn_column(t, $4);
          remove_column(t, $4);
          fprintf(pyout, "%s = %s.drop(columns=['%s'])\n", $3, $3, $4);
          free($3); free($4);
      }
    | SAVE TO FILE_KW IDENTIFIER STRING
      {
          require_table($4);
          fprintf(pyout, "%s.to_csv('%s', index=False)\n", $4, $5);
          free($4); free($5);
      }
    ;

column_list
    : IDENTIFIER
      {
          $$ = make_col_list($1);
          free($1);
      }
    | column_list COMMA IDENTIFIER
      {
          $$ = append_col($1, $3);
          free($3);
      }
    ;

relop
    : GT   { $$ = strdup(">"); }
    | LT   { $$ = strdup("<"); }
    | GE   { $$ = strdup(">="); }
    | LE   { $$ = strdup("<="); }
    | NE   { $$ = strdup("!="); }
    | EQEQ { $$ = strdup("=="); }
    ;

%%

void yyerror(const char *s)
{
    fprintf(stderr, "Syntax Error (line %d): %s\n", yylineno, s);
}

int main(int argc, char** argv)
{
    FILE* in = NULL;

    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <input.ds> [output.py|-]\n", argv[0]);
        fprintf(stderr, "  output.py : write generated python to file\n");
        fprintf(stderr, "  -         : print generated python to terminal\n");
        return 1;
    }

    in = fopen(argv[1], "r");
    if (!in) {
        perror("Cannot open input script");
        return 1;
    }

    if (argc == 3 && strcmp(argv[2], "-") != 0) {
        pyout = fopen(argv[2], "w");
        if (!pyout) {
            perror("Cannot open output file");
            fclose(in);
            return 1;
        }
    } else {
        pyout = stdout;
    }

    yyin = in;
    emit_header();

    if (yyparse() == 0) {
        if (pyout != stdout) {
            printf("Compilation successful. Python code written to %s\n", argv[2]);
        }
    } else {
        fprintf(stderr, "Compilation failed.\n");
    }

    fclose(in);
    if (pyout != stdout) fclose(pyout);
    return 0;
}
