
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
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
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "datascript.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

typedef struct StrList StrList;
typedef struct OrderSpecList OrderSpecList;
typedef struct Expr Expr;
typedef struct Stmt Stmt;

int yylex();
void yyerror(const char *s);
extern FILE* yyin;
extern int yylineno;
extern int yycolumn;

#define MAX_DF 128
#define MAX_COLS 256
#define MAX_STMTS 1024

typedef enum {
    COLTYPE_UNKNOWN = 0,
    COLTYPE_NUMBER,
    COLTYPE_STRING
} ColType;

typedef struct {
    char name[64];
    char source_file[256];
    char columns[MAX_COLS][64];
    ColType col_types[MAX_COLS];
    int col_count;
} DataFrameInfo;

struct StrList {
    char* items[MAX_COLS];
    int count;
};

typedef struct {
    char* column;
    int descending;
} OrderSpec;

struct OrderSpecList {
    OrderSpec items[MAX_COLS];
    int count;
};

typedef enum {
    EXPR_COMPARE = 1,
    EXPR_AND,
    EXPR_OR,
    EXPR_NOT
} ExprKind;

struct Expr {
    ExprKind kind;
    union {
        struct {
            char* table;
            char* column;
            char* op;
            char* value;
            int is_string;
        } cmp;
        struct {
            Expr* left;
            Expr* right;
        } bin;
        Expr* unary;
    } as;
};

typedef enum {
    STMT_LOAD = 1,
    STMT_SHOW_FILTER,
    STMT_CHOOSE,
    STMT_GROUP,
    STMT_ORDER,
    STMT_SHOW_TABLE,
    STMT_SHOW_FIRST,
    STMT_SHOW_LAST,
    STMT_SUMMARIZE,
    STMT_RENAME,
    STMT_REMOVE,
    STMT_SAVE,
    STMT_JOIN,
    STMT_LIMIT,
    STMT_OFFSET,
    STMT_COMPUTE
} StmtKind;

struct Stmt {
    StmtKind kind;
    union {
        struct {
            char* table;
            char* file;
        } load;
        struct {
            Expr* where;
        } show_filter;
        struct {
            char* table;
            StrList* cols;
        } choose;
        struct {
            char* table;
            StrList* keys;
            char* agg;
            char* value_col;
        } group;
        struct {
            char* table;
            OrderSpecList* specs;
        } order;
        struct {
            char* table;
        } show_table;
        struct {
            char* table;
            int n;
        } show_n;
        struct {
            char* table;
        } summarize;
        struct {
            char* table;
            char* old_name;
            char* new_name;
        } rename;
        struct {
            char* table;
            char* column;
        } remove;
        struct {
            char* table;
            char* file;
        } save;
        struct {
            char* left_table;
            char* right_table;
            char* left_on_table;
            char* left_on_col;
            char* right_on_table;
            char* right_on_col;
            char* out_table;
        } join;
        struct {
            char* table;
            int n;
        } limit_or_offset;
        struct {
            char* table;
            char* new_col;
            char* src_table;
            char* src_col;
            char* op;
            char* number;
        } compute;
    } as;
};

static DataFrameInfo tables[MAX_DF];
static int table_count = 0;
static Stmt* stmts[MAX_STMTS];
static int stmt_count = 0;
static FILE* pyout = NULL;
static int flag_emit_ast = 0;
static int flag_emit_ir = 0;
static int flag_check_only = 0;
static int opt_level = 0;

static void fatal_error(const char* fmt, ...)
{
    va_list args;
    fprintf(stderr, "Error (line %d, col %d): ", yylineno, yycolumn);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
    exit(1);
}

static char* xstrdup(const char* s)
{
    char* out = strdup(s);
    if (!out) {
        fatal_error("Out of memory");
    }
    return out;
}

static char* xasprintf(const char* fmt, ...)
{
    va_list args;
    va_list args_copy;
    int size;
    char* out;

    va_start(args, fmt);
    va_copy(args_copy, args);
    size = vsnprintf(NULL, 0, fmt, args_copy);
    va_end(args_copy);
    if (size < 0) {
        va_end(args);
        fatal_error("Formatting failure");
    }

    out = (char*)malloc((size_t)size + 1);
    if (!out) {
        va_end(args);
        fatal_error("Out of memory");
    }
    vsnprintf(out, (size_t)size + 1, fmt, args);
    va_end(args);
    return out;
}

static StrList* make_str_list(const char* first)
{
    StrList* list = (StrList*)malloc(sizeof(StrList));
    if (!list) fatal_error("Out of memory");
    list->count = 0;
    list->items[list->count++] = xstrdup(first);
    return list;
}

static StrList* append_str_list(StrList* list, const char* value)
{
    if (list->count >= MAX_COLS) {
        fatal_error("Too many list items");
    }
    list->items[list->count++] = xstrdup(value);
    return list;
}

static void free_str_list(StrList* list)
{
    int i;
    if (!list) return;
    for (i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list);
}

static OrderSpecList* make_order_spec_list(const char* column, int descending)
{
    OrderSpecList* list = (OrderSpecList*)malloc(sizeof(OrderSpecList));
    if (!list) fatal_error("Out of memory");
    list->count = 0;
    list->items[list->count].column = xstrdup(column);
    list->items[list->count].descending = descending;
    list->count++;
    return list;
}

static OrderSpecList* append_order_spec(OrderSpecList* list, const char* column, int descending)
{
    if (list->count >= MAX_COLS) {
        fatal_error("Too many order-by columns");
    }
    list->items[list->count].column = xstrdup(column);
    list->items[list->count].descending = descending;
    list->count++;
    return list;
}

static void free_order_spec_list(OrderSpecList* list)
{
    int i;
    if (!list) return;
    for (i = 0; i < list->count; i++) {
        free(list->items[i].column);
    }
    free(list);
}

static Expr* make_expr_compare(const char* table, const char* column, const char* op, const char* value, int is_string)
{
    Expr* e = (Expr*)malloc(sizeof(Expr));
    if (!e) fatal_error("Out of memory");
    e->kind = EXPR_COMPARE;
    e->as.cmp.table = xstrdup(table);
    e->as.cmp.column = xstrdup(column);
    e->as.cmp.op = xstrdup(op);
    e->as.cmp.value = xstrdup(value);
    e->as.cmp.is_string = is_string;
    return e;
}

static Expr* make_expr_bin(ExprKind kind, Expr* left, Expr* right)
{
    Expr* e = (Expr*)malloc(sizeof(Expr));
    if (!e) fatal_error("Out of memory");
    e->kind = kind;
    e->as.bin.left = left;
    e->as.bin.right = right;
    return e;
}

static Expr* make_expr_not(Expr* child)
{
    Expr* e = (Expr*)malloc(sizeof(Expr));
    if (!e) fatal_error("Out of memory");
    e->kind = EXPR_NOT;
    e->as.unary = child;
    return e;
}

static void free_expr(Expr* e)
{
    if (!e) return;
    switch (e->kind) {
        case EXPR_COMPARE:
            free(e->as.cmp.table);
            free(e->as.cmp.column);
            free(e->as.cmp.op);
            free(e->as.cmp.value);
            break;
        case EXPR_AND:
        case EXPR_OR:
            free_expr(e->as.bin.left);
            free_expr(e->as.bin.right);
            break;
        case EXPR_NOT:
            free_expr(e->as.unary);
            break;
        default:
            break;
    }
    free(e);
}

static Stmt* new_stmt(StmtKind kind)
{
    Stmt* s = (Stmt*)calloc(1, sizeof(Stmt));
    if (!s) fatal_error("Out of memory");
    s->kind = kind;
    return s;
}

static Stmt* make_stmt_load(const char* table, const char* file)
{
    Stmt* s = new_stmt(STMT_LOAD);
    s->as.load.table = xstrdup(table);
    s->as.load.file = xstrdup(file);
    return s;
}

static Stmt* make_stmt_show_filter(Expr* where)
{
    Stmt* s = new_stmt(STMT_SHOW_FILTER);
    s->as.show_filter.where = where;
    return s;
}

static Stmt* make_stmt_choose(const char* table, StrList* cols)
{
    Stmt* s = new_stmt(STMT_CHOOSE);
    s->as.choose.table = xstrdup(table);
    s->as.choose.cols = cols;
    return s;
}

static Stmt* make_stmt_group(const char* table, StrList* keys, const char* agg, const char* value_col)
{
    Stmt* s = new_stmt(STMT_GROUP);
    s->as.group.table = xstrdup(table);
    s->as.group.keys = keys;
    s->as.group.agg = xstrdup(agg);
    s->as.group.value_col = xstrdup(value_col);
    return s;
}

static Stmt* make_stmt_order(const char* table, OrderSpecList* specs)
{
    Stmt* s = new_stmt(STMT_ORDER);
    s->as.order.table = xstrdup(table);
    s->as.order.specs = specs;
    return s;
}

static Stmt* make_stmt_show_table(const char* table)
{
    Stmt* s = new_stmt(STMT_SHOW_TABLE);
    s->as.show_table.table = xstrdup(table);
    return s;
}

static Stmt* make_stmt_show_first(const char* table, int n)
{
    Stmt* s = new_stmt(STMT_SHOW_FIRST);
    s->as.show_n.table = xstrdup(table);
    s->as.show_n.n = n;
    return s;
}

static Stmt* make_stmt_show_last(const char* table, int n)
{
    Stmt* s = new_stmt(STMT_SHOW_LAST);
    s->as.show_n.table = xstrdup(table);
    s->as.show_n.n = n;
    return s;
}

static Stmt* make_stmt_summarize(const char* table)
{
    Stmt* s = new_stmt(STMT_SUMMARIZE);
    s->as.summarize.table = xstrdup(table);
    return s;
}

static Stmt* make_stmt_rename(const char* table, const char* old_name, const char* new_name)
{
    Stmt* s = new_stmt(STMT_RENAME);
    s->as.rename.table = xstrdup(table);
    s->as.rename.old_name = xstrdup(old_name);
    s->as.rename.new_name = xstrdup(new_name);
    return s;
}

static Stmt* make_stmt_remove(const char* table, const char* column)
{
    Stmt* s = new_stmt(STMT_REMOVE);
    s->as.remove.table = xstrdup(table);
    s->as.remove.column = xstrdup(column);
    return s;
}

static Stmt* make_stmt_save(const char* table, const char* file)
{
    Stmt* s = new_stmt(STMT_SAVE);
    s->as.save.table = xstrdup(table);
    s->as.save.file = xstrdup(file);
    return s;
}

static Stmt* make_stmt_join(
    const char* left_table,
    const char* right_table,
    const char* left_on_table,
    const char* left_on_col,
    const char* right_on_table,
    const char* right_on_col,
    const char* out_table)
{
    Stmt* s = new_stmt(STMT_JOIN);
    s->as.join.left_table = xstrdup(left_table);
    s->as.join.right_table = xstrdup(right_table);
    s->as.join.left_on_table = xstrdup(left_on_table);
    s->as.join.left_on_col = xstrdup(left_on_col);
    s->as.join.right_on_table = xstrdup(right_on_table);
    s->as.join.right_on_col = xstrdup(right_on_col);
    s->as.join.out_table = xstrdup(out_table);
    return s;
}

static Stmt* make_stmt_limit(const char* table, int n)
{
    Stmt* s = new_stmt(STMT_LIMIT);
    s->as.limit_or_offset.table = xstrdup(table);
    s->as.limit_or_offset.n = n;
    return s;
}

static Stmt* make_stmt_offset(const char* table, int n)
{
    Stmt* s = new_stmt(STMT_OFFSET);
    s->as.limit_or_offset.table = xstrdup(table);
    s->as.limit_or_offset.n = n;
    return s;
}

static Stmt* make_stmt_compute(const char* table, const char* new_col, const char* src_table, const char* src_col, const char* op, const char* number)
{
    Stmt* s = new_stmt(STMT_COMPUTE);
    s->as.compute.table = xstrdup(table);
    s->as.compute.new_col = xstrdup(new_col);
    s->as.compute.src_table = xstrdup(src_table);
    s->as.compute.src_col = xstrdup(src_col);
    s->as.compute.op = xstrdup(op);
    s->as.compute.number = xstrdup(number);
    return s;
}

static void free_stmt(Stmt* s)
{
    if (!s) return;
    switch (s->kind) {
        case STMT_LOAD:
            free(s->as.load.table);
            free(s->as.load.file);
            break;
        case STMT_SHOW_FILTER:
            free_expr(s->as.show_filter.where);
            break;
        case STMT_CHOOSE:
            free(s->as.choose.table);
            free_str_list(s->as.choose.cols);
            break;
        case STMT_GROUP:
            free(s->as.group.table);
            free_str_list(s->as.group.keys);
            free(s->as.group.agg);
            free(s->as.group.value_col);
            break;
        case STMT_ORDER:
            free(s->as.order.table);
            free_order_spec_list(s->as.order.specs);
            break;
        case STMT_SHOW_TABLE:
            free(s->as.show_table.table);
            break;
        case STMT_SHOW_FIRST:
        case STMT_SHOW_LAST:
            free(s->as.show_n.table);
            break;
        case STMT_SUMMARIZE:
            free(s->as.summarize.table);
            break;
        case STMT_RENAME:
            free(s->as.rename.table);
            free(s->as.rename.old_name);
            free(s->as.rename.new_name);
            break;
        case STMT_REMOVE:
            free(s->as.remove.table);
            free(s->as.remove.column);
            break;
        case STMT_SAVE:
            free(s->as.save.table);
            free(s->as.save.file);
            break;
        case STMT_JOIN:
            free(s->as.join.left_table);
            free(s->as.join.right_table);
            free(s->as.join.left_on_table);
            free(s->as.join.left_on_col);
            free(s->as.join.right_on_table);
            free(s->as.join.right_on_col);
            free(s->as.join.out_table);
            break;
        case STMT_LIMIT:
        case STMT_OFFSET:
            free(s->as.limit_or_offset.table);
            break;
        case STMT_COMPUTE:
            free(s->as.compute.table);
            free(s->as.compute.new_col);
            free(s->as.compute.src_table);
            free(s->as.compute.src_col);
            free(s->as.compute.op);
            free(s->as.compute.number);
            break;
        default:
            break;
    }
    free(s);
}

static void append_stmt(Stmt* s)
{
    if (stmt_count >= MAX_STMTS) {
        fatal_error("Too many statements");
    }
    stmts[stmt_count++] = s;
}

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
        fatal_error("Semantic Error: dataframe '%s' not found", name);
    }
    return t;
}

static void add_table(const char* name, const char* file)
{
    if (find_table(name)) {
        fatal_error("Semantic Error: dataframe '%s' already exists", name);
    }
    if (table_count >= MAX_DF) {
        fatal_error("Semantic Error: too many dataframes");
    }
    strncpy(tables[table_count].name, name, sizeof(tables[table_count].name) - 1);
    tables[table_count].name[sizeof(tables[table_count].name) - 1] = '\0';
    strncpy(tables[table_count].source_file, file, sizeof(tables[table_count].source_file) - 1);
    tables[table_count].source_file[sizeof(tables[table_count].source_file) - 1] = '\0';
    tables[table_count].col_count = 0;
    table_count++;
}

static int column_index(DataFrameInfo* t, const char* col)
{
    int i;
    for (i = 0; i < t->col_count; i++) {
        if (strcmp(t->columns[i], col) == 0) {
            return i;
        }
    }
    return -1;
}

static int add_column(DataFrameInfo* t, const char* col)
{
    int idx = column_index(t, col);
    if (idx >= 0) return idx;
    if (t->col_count >= MAX_COLS) {
        fatal_error("Semantic Error: too many columns tracked for '%s'", t->name);
    }
    strncpy(t->columns[t->col_count], col, sizeof(t->columns[t->col_count]) - 1);
    t->columns[t->col_count][sizeof(t->columns[t->col_count]) - 1] = '\0';
    t->col_types[t->col_count] = COLTYPE_UNKNOWN;
    t->col_count++;
    return t->col_count - 1;
}

static int require_or_learn_column(DataFrameInfo* t, const char* col)
{
    return add_column(t, col);
}

static void remove_column(DataFrameInfo* t, const char* col)
{
    int i = column_index(t, col);
    if (i < 0) {
        return;
    }
    for (; i < t->col_count - 1; i++) {
        strcpy(t->columns[i], t->columns[i + 1]);
        t->col_types[i] = t->col_types[i + 1];
    }
    t->col_count--;
}

static void learn_or_validate_column_type(DataFrameInfo* t, int col_idx, ColType ty)
{
    ColType current = t->col_types[col_idx];
    if (current == COLTYPE_UNKNOWN) {
        t->col_types[col_idx] = ty;
        return;
    }
    if (current != ty) {
        fatal_error("Type Error: column '%s' in dataframe '%s' used with conflicting types", t->columns[col_idx], t->name);
    }
}

static ColType literal_type_from_expr(Expr* e)
{
    if (e->kind != EXPR_COMPARE) return COLTYPE_UNKNOWN;
    return e->as.cmp.is_string ? COLTYPE_STRING : COLTYPE_NUMBER;
}

static void semantic_check_expr(Expr* e)
{
    DataFrameInfo* t;
    int idx;
    if (!e) return;

    switch (e->kind) {
        case EXPR_COMPARE:
            t = require_table(e->as.cmp.table);
            idx = require_or_learn_column(t, e->as.cmp.column);
            learn_or_validate_column_type(t, idx, literal_type_from_expr(e));
            break;
        case EXPR_AND:
        case EXPR_OR:
            semantic_check_expr(e->as.bin.left);
            semantic_check_expr(e->as.bin.right);
            break;
        case EXPR_NOT:
            semantic_check_expr(e->as.unary);
            break;
        default:
            break;
    }
}

static const char* expr_base_table(Expr* e)
{
    const char* left;
    const char* right;
    if (!e) return NULL;
    if (e->kind == EXPR_COMPARE) {
        return e->as.cmp.table;
    }
    if (e->kind == EXPR_NOT) {
        return expr_base_table(e->as.unary);
    }
    left = expr_base_table(e->as.bin.left);
    right = expr_base_table(e->as.bin.right);
    if (left && right && strcmp(left, right) != 0) {
        fatal_error("Semantic Error: WHERE expression mixes multiple dataframes (%s and %s)", left, right);
    }
    return left ? left : right;
}

static void semantic_check_statement(Stmt* s)
{
    int i;
    DataFrameInfo* t;
    int old_idx;
    int new_idx;

    switch (s->kind) {
        case STMT_LOAD:
            add_table(s->as.load.table, s->as.load.file);
            break;
        case STMT_SHOW_FILTER:
            semantic_check_expr(s->as.show_filter.where);
            (void)require_table(expr_base_table(s->as.show_filter.where));
            break;
        case STMT_CHOOSE:
            t = require_table(s->as.choose.table);
            for (i = 0; i < s->as.choose.cols->count; i++) {
                require_or_learn_column(t, s->as.choose.cols->items[i]);
            }
            break;
        case STMT_GROUP:
            t = require_table(s->as.group.table);
            for (i = 0; i < s->as.group.keys->count; i++) {
                require_or_learn_column(t, s->as.group.keys->items[i]);
            }
            old_idx = require_or_learn_column(t, s->as.group.value_col);
            if (strcmp(s->as.group.agg, "count") != 0) {
                learn_or_validate_column_type(t, old_idx, COLTYPE_NUMBER);
            }
            break;
        case STMT_ORDER:
            t = require_table(s->as.order.table);
            for (i = 0; i < s->as.order.specs->count; i++) {
                require_or_learn_column(t, s->as.order.specs->items[i].column);
            }
            break;
        case STMT_SHOW_TABLE:
            (void)require_table(s->as.show_table.table);
            break;
        case STMT_SHOW_FIRST:
        case STMT_SHOW_LAST:
            (void)require_table(s->as.show_n.table);
            if (s->as.show_n.n < 0) {
                fatal_error("Semantic Error: row count cannot be negative");
            }
            break;
        case STMT_SUMMARIZE:
            (void)require_table(s->as.summarize.table);
            break;
        case STMT_RENAME:
            t = require_table(s->as.rename.table);
            old_idx = require_or_learn_column(t, s->as.rename.old_name);
            new_idx = column_index(t, s->as.rename.new_name);
            if (new_idx >= 0 && strcmp(s->as.rename.old_name, s->as.rename.new_name) != 0) {
                fatal_error("Semantic Error: target column '%s' already exists in dataframe '%s'", s->as.rename.new_name, s->as.rename.table);
            }
            remove_column(t, s->as.rename.old_name);
            new_idx = add_column(t, s->as.rename.new_name);
            t->col_types[new_idx] = t->col_types[old_idx];
            break;
        case STMT_REMOVE:
            t = require_table(s->as.remove.table);
            require_or_learn_column(t, s->as.remove.column);
            remove_column(t, s->as.remove.column);
            break;
        case STMT_SAVE:
            (void)require_table(s->as.save.table);
            break;
        case STMT_JOIN:
            (void)require_table(s->as.join.left_table);
            (void)require_table(s->as.join.right_table);
            if (strcmp(s->as.join.left_table, s->as.join.left_on_table) != 0) {
                fatal_error("Semantic Error: JOIN left ON table '%s' does not match left dataframe '%s'", s->as.join.left_on_table, s->as.join.left_table);
            }
            if (strcmp(s->as.join.right_table, s->as.join.right_on_table) != 0) {
                fatal_error("Semantic Error: JOIN right ON table '%s' does not match right dataframe '%s'", s->as.join.right_on_table, s->as.join.right_table);
            }
            add_table(s->as.join.out_table, "<join>");
            break;
        case STMT_LIMIT:
        case STMT_OFFSET:
            (void)require_table(s->as.limit_or_offset.table);
            if (s->as.limit_or_offset.n < 0) {
                fatal_error("Semantic Error: LIMIT/OFFSET cannot be negative");
            }
            break;
        case STMT_COMPUTE:
            t = require_table(s->as.compute.table);
            if (strcmp(s->as.compute.table, s->as.compute.src_table) != 0) {
                fatal_error("Semantic Error: COMPUTE source dataframe '%s' must match target dataframe '%s'", s->as.compute.src_table, s->as.compute.table);
            }
            old_idx = require_or_learn_column(t, s->as.compute.src_col);
            learn_or_validate_column_type(t, old_idx, COLTYPE_NUMBER);
            new_idx = add_column(t, s->as.compute.new_col);
            learn_or_validate_column_type(t, new_idx, COLTYPE_NUMBER);
            break;
        default:
            break;
    }
}

static void semantic_check_program(void)
{
    int i;
    for (i = 0; i < stmt_count; i++) {
        semantic_check_statement(stmts[i]);
    }
}

static char* py_quote(const char* raw)
{
    size_t i;
    size_t extra = 0;
    char* out;
    size_t p = 0;

    for (i = 0; raw[i] != '\0'; i++) {
        if (raw[i] == '\'' || raw[i] == '\\') {
            extra++;
        }
    }

    out = (char*)malloc(i + extra + 3);
    if (!out) fatal_error("Out of memory");

    out[p++] = '\'';
    for (i = 0; raw[i] != '\0'; i++) {
        if (raw[i] == '\'' || raw[i] == '\\') {
            out[p++] = '\\';
        }
        out[p++] = raw[i];
    }
    out[p++] = '\'';
    out[p] = '\0';
    return out;
}

static char* expr_to_python(Expr* e)
{
    char* left;
    char* right;
    char* out;
    char* lit;

    if (!e) {
        return xstrdup("True");
    }

    switch (e->kind) {
        case EXPR_COMPARE:
            if (e->as.cmp.is_string) {
                lit = py_quote(e->as.cmp.value);
                out = xasprintf("%s['%s'] %s %s", e->as.cmp.table, e->as.cmp.column, e->as.cmp.op, lit);
                free(lit);
                return out;
            }
            return xasprintf("%s['%s'] %s %s", e->as.cmp.table, e->as.cmp.column, e->as.cmp.op, e->as.cmp.value);
        case EXPR_AND:
            left = expr_to_python(e->as.bin.left);
            right = expr_to_python(e->as.bin.right);
            out = xasprintf("(%s) & (%s)", left, right);
            free(left);
            free(right);
            return out;
        case EXPR_OR:
            left = expr_to_python(e->as.bin.left);
            right = expr_to_python(e->as.bin.right);
            out = xasprintf("(%s) | (%s)", left, right);
            free(left);
            free(right);
            return out;
        case EXPR_NOT:
            left = expr_to_python(e->as.unary);
            out = xasprintf("~(%s)", left);
            free(left);
            return out;
        default:
            return xstrdup("True");
    }
}

static void emit_header(void)
{
    fprintf(pyout, "import pandas as pd\n");
    fprintf(pyout, "import matplotlib.pyplot as plt\n\n");
}

static void emit_ast_expr(FILE* out, Expr* e)
{
    if (!e) {
        fprintf(out, "<empty>");
        return;
    }
    switch (e->kind) {
        case EXPR_COMPARE:
            fprintf(out, "%s.%s %s %s", e->as.cmp.table, e->as.cmp.column, e->as.cmp.op, e->as.cmp.value);
            break;
        case EXPR_AND:
            fprintf(out, "(");
            emit_ast_expr(out, e->as.bin.left);
            fprintf(out, " AND ");
            emit_ast_expr(out, e->as.bin.right);
            fprintf(out, ")");
            break;
        case EXPR_OR:
            fprintf(out, "(");
            emit_ast_expr(out, e->as.bin.left);
            fprintf(out, " OR ");
            emit_ast_expr(out, e->as.bin.right);
            fprintf(out, ")");
            break;
        case EXPR_NOT:
            fprintf(out, "NOT(");
            emit_ast_expr(out, e->as.unary);
            fprintf(out, ")");
            break;
        default:
            fprintf(out, "<expr?>");
            break;
    }
}

static void ast_indent(int depth)
{
    int i;
    for (i = 0; i < depth; i++) {
        fprintf(stdout, "  ");
    }
}

static void emit_ast_expr_tree(Expr* e, int depth)
{
    if (!e) {
        ast_indent(depth);
        fprintf(stdout, "- <empty expr>\n");
        return;
    }

    switch (e->kind) {
        case EXPR_COMPARE:
            ast_indent(depth);
            fprintf(stdout, "- COMPARE\n");
            ast_indent(depth + 1);
            fprintf(stdout, "- table: %s\n", e->as.cmp.table);
            ast_indent(depth + 1);
            fprintf(stdout, "- column: %s\n", e->as.cmp.column);
            ast_indent(depth + 1);
            fprintf(stdout, "- op: %s\n", e->as.cmp.op);
            ast_indent(depth + 1);
            fprintf(stdout, "- value: %s%s%s\n", e->as.cmp.is_string ? "\"" : "", e->as.cmp.value, e->as.cmp.is_string ? "\"" : "");
            break;
        case EXPR_AND:
            ast_indent(depth);
            fprintf(stdout, "- AND\n");
            ast_indent(depth + 1);
            fprintf(stdout, "- left\n");
            emit_ast_expr_tree(e->as.bin.left, depth + 2);
            ast_indent(depth + 1);
            fprintf(stdout, "- right\n");
            emit_ast_expr_tree(e->as.bin.right, depth + 2);
            break;
        case EXPR_OR:
            ast_indent(depth);
            fprintf(stdout, "- OR\n");
            ast_indent(depth + 1);
            fprintf(stdout, "- left\n");
            emit_ast_expr_tree(e->as.bin.left, depth + 2);
            ast_indent(depth + 1);
            fprintf(stdout, "- right\n");
            emit_ast_expr_tree(e->as.bin.right, depth + 2);
            break;
        case EXPR_NOT:
            ast_indent(depth);
            fprintf(stdout, "- NOT\n");
            ast_indent(depth + 1);
            fprintf(stdout, "- child\n");
            emit_ast_expr_tree(e->as.unary, depth + 2);
            break;
        default:
            ast_indent(depth);
            fprintf(stdout, "- <expr?>\n");
            break;
    }
}

static void emit_ast(void)
{
    int i;
    int j;
    fprintf(stdout, "AST:\n");
    fprintf(stdout, "- PROGRAM\n");
    for (i = 0; i < stmt_count; i++) {
        Stmt* s = stmts[i];
        ast_indent(1);
        fprintf(stdout, "- STATEMENT[%d]\n", i + 1);
        switch (s->kind) {
            case STMT_LOAD:
                ast_indent(2);
                fprintf(stdout, "- kind: LOAD\n");
                ast_indent(2);
                fprintf(stdout, "- file: %s\n", s->as.load.file);
                ast_indent(2);
                fprintf(stdout, "- as: %s\n", s->as.load.table);
                break;
            case STMT_SHOW_FILTER:
                ast_indent(2);
                fprintf(stdout, "- kind: SHOW_FILTER\n");
                ast_indent(2);
                fprintf(stdout, "- where\n");
                emit_ast_expr_tree(s->as.show_filter.where, 3);
                break;
            case STMT_CHOOSE:
                ast_indent(2);
                fprintf(stdout, "- kind: CHOOSE\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.choose.table);
                ast_indent(2);
                fprintf(stdout, "- columns\n");
                for (j = 0; j < s->as.choose.cols->count; j++) {
                    ast_indent(3);
                    fprintf(stdout, "- %s\n", s->as.choose.cols->items[j]);
                }
                break;
            case STMT_GROUP:
                ast_indent(2);
                fprintf(stdout, "- kind: GROUP\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.group.table);
                ast_indent(2);
                fprintf(stdout, "- keys\n");
                for (j = 0; j < s->as.group.keys->count; j++) {
                    ast_indent(3);
                    fprintf(stdout, "- %s\n", s->as.group.keys->items[j]);
                }
                ast_indent(2);
                fprintf(stdout, "- agg: %s\n", s->as.group.agg);
                ast_indent(2);
                fprintf(stdout, "- value_col: %s\n", s->as.group.value_col);
                break;
            case STMT_ORDER:
                ast_indent(2);
                fprintf(stdout, "- kind: ORDER\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.order.table);
                ast_indent(2);
                fprintf(stdout, "- keys\n");
                for (j = 0; j < s->as.order.specs->count; j++) {
                    ast_indent(3);
                    fprintf(stdout, "- %s (%s)\n",
                        s->as.order.specs->items[j].column,
                        s->as.order.specs->items[j].descending ? "DESC" : "ASC");
                }
                break;
            case STMT_SHOW_TABLE:
                ast_indent(2);
                fprintf(stdout, "- kind: SHOW_TABLE\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.show_table.table);
                break;
            case STMT_SHOW_FIRST:
                ast_indent(2);
                fprintf(stdout, "- kind: SHOW_FIRST\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.show_n.table);
                ast_indent(2);
                fprintf(stdout, "- n: %d\n", s->as.show_n.n);
                break;
            case STMT_SHOW_LAST:
                ast_indent(2);
                fprintf(stdout, "- kind: SHOW_LAST\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.show_n.table);
                ast_indent(2);
                fprintf(stdout, "- n: %d\n", s->as.show_n.n);
                break;
            case STMT_SUMMARIZE:
                ast_indent(2);
                fprintf(stdout, "- kind: SUMMARIZE\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.summarize.table);
                break;
            case STMT_RENAME:
                ast_indent(2);
                fprintf(stdout, "- kind: RENAME\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.rename.table);
                ast_indent(2);
                fprintf(stdout, "- old_name: %s\n", s->as.rename.old_name);
                ast_indent(2);
                fprintf(stdout, "- new_name: %s\n", s->as.rename.new_name);
                break;
            case STMT_REMOVE:
                ast_indent(2);
                fprintf(stdout, "- kind: REMOVE\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.remove.table);
                ast_indent(2);
                fprintf(stdout, "- column: %s\n", s->as.remove.column);
                break;
            case STMT_SAVE:
                ast_indent(2);
                fprintf(stdout, "- kind: SAVE\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.save.table);
                ast_indent(2);
                fprintf(stdout, "- file: %s\n", s->as.save.file);
                break;
            case STMT_JOIN:
                ast_indent(2);
                fprintf(stdout, "- kind: JOIN\n");
                ast_indent(2);
                fprintf(stdout, "- left_table: %s\n", s->as.join.left_table);
                ast_indent(2);
                fprintf(stdout, "- right_table: %s\n", s->as.join.right_table);
                ast_indent(2);
                fprintf(stdout, "- left_on: %s.%s\n", s->as.join.left_on_table, s->as.join.left_on_col);
                ast_indent(2);
                fprintf(stdout, "- right_on: %s.%s\n", s->as.join.right_on_table, s->as.join.right_on_col);
                ast_indent(2);
                fprintf(stdout, "- out_table: %s\n", s->as.join.out_table);
                break;
            case STMT_LIMIT:
                ast_indent(2);
                fprintf(stdout, "- kind: LIMIT\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.limit_or_offset.table);
                ast_indent(2);
                fprintf(stdout, "- n: %d\n", s->as.limit_or_offset.n);
                break;
            case STMT_OFFSET:
                ast_indent(2);
                fprintf(stdout, "- kind: OFFSET\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.limit_or_offset.table);
                ast_indent(2);
                fprintf(stdout, "- n: %d\n", s->as.limit_or_offset.n);
                break;
            case STMT_COMPUTE:
                ast_indent(2);
                fprintf(stdout, "- kind: COMPUTE\n");
                ast_indent(2);
                fprintf(stdout, "- table: %s\n", s->as.compute.table);
                ast_indent(2);
                fprintf(stdout, "- new_col: %s\n", s->as.compute.new_col);
                ast_indent(2);
                fprintf(stdout, "- src: %s.%s\n", s->as.compute.src_table, s->as.compute.src_col);
                ast_indent(2);
                fprintf(stdout, "- op: %s\n", s->as.compute.op);
                ast_indent(2);
                fprintf(stdout, "- number: %s\n", s->as.compute.number);
                break;
            default:
                ast_indent(2);
                fprintf(stdout, "- kind: <unknown statement>\n");
                break;
        }
    }
}

static void emit_ir(void)
{
    int i;
    fprintf(stdout, "IR:\n");
    for (i = 0; i < stmt_count; i++) {
        Stmt* s = stmts[i];
        switch (s->kind) {
            case STMT_LOAD:
                fprintf(stdout, "  SCAN table=%s source=%s\n", s->as.load.table, s->as.load.file);
                break;
            case STMT_SHOW_FILTER:
                fprintf(stdout, "  FILTER table=%s\n", expr_base_table(s->as.show_filter.where));
                break;
            case STMT_CHOOSE:
                fprintf(stdout, "  PROJECT table=%s cols=%d\n", s->as.choose.table, s->as.choose.cols->count);
                break;
            case STMT_GROUP:
                fprintf(stdout, "  GROUP_AGG table=%s keys=%d agg=%s col=%s\n", s->as.group.table, s->as.group.keys->count, s->as.group.agg, s->as.group.value_col);
                break;
            case STMT_ORDER:
                fprintf(stdout, "  SORT table=%s keys=%d\n", s->as.order.table, s->as.order.specs->count);
                break;
            case STMT_SHOW_TABLE:
            case STMT_SHOW_FIRST:
            case STMT_SHOW_LAST:
                fprintf(stdout, "  PRINT table=%s\n", s->kind == STMT_SHOW_TABLE ? s->as.show_table.table : s->as.show_n.table);
                break;
            case STMT_SUMMARIZE:
                fprintf(stdout, "  DESCRIBE table=%s\n", s->as.summarize.table);
                break;
            case STMT_RENAME:
                fprintf(stdout, "  RENAME table=%s old=%s new=%s\n", s->as.rename.table, s->as.rename.old_name, s->as.rename.new_name);
                break;
            case STMT_REMOVE:
                fprintf(stdout, "  DROP_COLUMN table=%s col=%s\n", s->as.remove.table, s->as.remove.column);
                break;
            case STMT_SAVE:
                fprintf(stdout, "  WRITE_CSV table=%s file=%s\n", s->as.save.table, s->as.save.file);
                break;
            case STMT_JOIN:
                fprintf(stdout, "  JOIN out=%s left=%s right=%s\n", s->as.join.out_table, s->as.join.left_table, s->as.join.right_table);
                break;
            case STMT_LIMIT:
                fprintf(stdout, "  LIMIT table=%s n=%d\n", s->as.limit_or_offset.table, s->as.limit_or_offset.n);
                break;
            case STMT_OFFSET:
                fprintf(stdout, "  OFFSET table=%s n=%d\n", s->as.limit_or_offset.table, s->as.limit_or_offset.n);
                break;
            case STMT_COMPUTE:
                fprintf(stdout, "  COMPUTE table=%s new_col=%s\n", s->as.compute.table, s->as.compute.new_col);
                break;
            default:
                fprintf(stdout, "  <unknown IR>\n");
                break;
        }
    }
}

static void optimize_program(void)
{
    if (opt_level <= 0) {
        return;
    }
    /* Placeholder for future optimizations: predicate pushdown/projection pruning. */
}

static const char* agg_to_pandas(const char* agg)
{
    if (strcmp(agg, "sum") == 0) return "sum";
    if (strcmp(agg, "count") == 0) return "count";
    if (strcmp(agg, "avg") == 0) return "mean";
    if (strcmp(agg, "min") == 0) return "min";
    if (strcmp(agg, "max") == 0) return "max";
    return agg;
}

static void emit_python_program(void)
{
    int i;
    int j;
    char* expr_py;

    emit_header();

    for (i = 0; i < stmt_count; i++) {
        Stmt* s = stmts[i];
        switch (s->kind) {
            case STMT_LOAD:
                fprintf(pyout, "%s = pd.read_csv('%s')\n", s->as.load.table, s->as.load.file);
                break;
            case STMT_SHOW_FILTER:
                expr_py = expr_to_python(s->as.show_filter.where);
                fprintf(pyout, "print(%s[%s])\n", expr_base_table(s->as.show_filter.where), expr_py);
                free(expr_py);
                break;
            case STMT_CHOOSE:
                fprintf(pyout, "print(%s[[", s->as.choose.table);
                for (j = 0; j < s->as.choose.cols->count; j++) {
                    fprintf(pyout, "'%s'%s", s->as.choose.cols->items[j], (j + 1 == s->as.choose.cols->count) ? "" : ", ");
                }
                fprintf(pyout, "]])\n");
                break;
            case STMT_GROUP:
                fprintf(pyout, "print(%s.groupby([", s->as.group.table);
                for (j = 0; j < s->as.group.keys->count; j++) {
                    fprintf(pyout, "'%s'%s", s->as.group.keys->items[j], (j + 1 == s->as.group.keys->count) ? "" : ", ");
                }
                fprintf(pyout, "], as_index=False)['%s'].%s())\n", s->as.group.value_col, agg_to_pandas(s->as.group.agg));
                break;
            case STMT_ORDER:
                fprintf(pyout, "%s = %s.sort_values(by=[", s->as.order.table, s->as.order.table);
                for (j = 0; j < s->as.order.specs->count; j++) {
                    fprintf(pyout, "'%s'%s", s->as.order.specs->items[j].column, (j + 1 == s->as.order.specs->count) ? "" : ", ");
                }
                fprintf(pyout, "], ascending=[");
                for (j = 0; j < s->as.order.specs->count; j++) {
                    fprintf(pyout, "%s%s", s->as.order.specs->items[j].descending ? "False" : "True", (j + 1 == s->as.order.specs->count) ? "" : ", ");
                }
                fprintf(pyout, "])\n");
                break;
            case STMT_SHOW_TABLE:
                fprintf(pyout, "print(%s)\n", s->as.show_table.table);
                break;
            case STMT_SHOW_FIRST:
                fprintf(pyout, "print(%s.head(%d))\n", s->as.show_n.table, s->as.show_n.n);
                break;
            case STMT_SHOW_LAST:
                fprintf(pyout, "print(%s.tail(%d))\n", s->as.show_n.table, s->as.show_n.n);
                break;
            case STMT_SUMMARIZE:
                fprintf(pyout, "print(%s.describe(include='all'))\n", s->as.summarize.table);
                break;
            case STMT_RENAME:
                fprintf(pyout, "%s = %s.rename(columns={'%s': '%s'})\n", s->as.rename.table, s->as.rename.table, s->as.rename.old_name, s->as.rename.new_name);
                break;
            case STMT_REMOVE:
                fprintf(pyout, "%s = %s.drop(columns=['%s'])\n", s->as.remove.table, s->as.remove.table, s->as.remove.column);
                break;
            case STMT_SAVE:
                fprintf(pyout, "%s.to_csv('%s', index=False)\n", s->as.save.table, s->as.save.file);
                break;
            case STMT_JOIN:
                fprintf(pyout,
                    "%s = %s.merge(%s, left_on='%s', right_on='%s', how='inner')\n",
                    s->as.join.out_table,
                    s->as.join.left_table,
                    s->as.join.right_table,
                    s->as.join.left_on_col,
                    s->as.join.right_on_col);
                break;
            case STMT_LIMIT:
                fprintf(pyout, "print(%s.head(%d))\n", s->as.limit_or_offset.table, s->as.limit_or_offset.n);
                break;
            case STMT_OFFSET:
                fprintf(pyout, "print(%s.iloc[%d:])\n", s->as.limit_or_offset.table, s->as.limit_or_offset.n);
                break;
            case STMT_COMPUTE:
                fprintf(pyout,
                    "%s['%s'] = %s['%s'] %s %s\n",
                    s->as.compute.table,
                    s->as.compute.new_col,
                    s->as.compute.src_table,
                    s->as.compute.src_col,
                    s->as.compute.op,
                    s->as.compute.number);
                break;
            default:
                break;
        }
    }
}

static void cleanup_program(void)
{
    int i;
    for (i = 0; i < stmt_count; i++) {
        free_stmt(stmts[i]);
    }
    stmt_count = 0;
}


/* Line 189 of yacc.c  */
#line 1429 "datascript.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 1
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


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

/* Line 214 of yacc.c  */
#line 1358 "datascript.y"

    char* str;
    StrList* slist;
    OrderSpecList* olist;
    Expr* expr;
    Stmt* stmt;



/* Line 214 of yacc.c  */
#line 1532 "datascript.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 1544 "datascript.tab.c"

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
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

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

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  2
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   125

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  11
/* YYNRULES -- Number of rules.  */
#define YYNRULES  49
/* YYNRULES -- Number of states.  */
#define YYNSTATES  125

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   312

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
      55,    56,    57
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint8 yyprhs[] =
{
       0,     0,     3,     4,     7,     9,    12,    18,    23,    28,
      36,    42,    46,    51,    56,    59,    66,    71,    77,    92,
      96,   100,   110,   112,   116,   118,   121,   125,   130,   132,
     136,   140,   144,   147,   153,   159,   161,   163,   165,   167,
     169,   171,   173,   175,   177,   179,   181,   183,   185,   187
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      59,     0,    -1,    -1,    59,    60,    -1,    53,    -1,    61,
      53,    -1,     3,     4,    56,     5,    55,    -1,     6,     7,
       8,    64,    -1,    10,    11,    55,    62,    -1,    12,    13,
      55,    13,    62,    67,    55,    -1,    19,    13,    55,    13,
      63,    -1,     6,     9,    55,    -1,     6,    21,    55,    57,
      -1,     6,    22,    55,    57,    -1,    23,    55,    -1,    24,
      25,    55,    55,    44,    55,    -1,    26,    25,    55,    55,
      -1,    27,    28,     4,    55,    56,    -1,    29,    55,    30,
      55,    31,    55,    46,    55,    44,    55,    46,    55,     5,
      55,    -1,    32,    55,    57,    -1,    33,    55,    57,    -1,
      34,    55,    55,    44,    55,    46,    55,    68,    57,    -1,
      55,    -1,    62,    45,    55,    -1,    55,    -1,    55,    20,
      -1,    63,    45,    55,    -1,    63,    45,    55,    20,    -1,
      65,    -1,    47,    64,    48,    -1,    64,    35,    64,    -1,
      64,    36,    64,    -1,    37,    64,    -1,    55,    46,    55,
      66,    57,    -1,    55,    46,    55,    66,    56,    -1,    42,
      -1,    43,    -1,    38,    -1,    39,    -1,    40,    -1,    41,
      -1,    14,    -1,    15,    -1,    16,    -1,    17,    -1,    18,
      -1,    49,    -1,    50,    -1,    51,    -1,    52,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,  1394,  1394,  1396,  1400,  1401,  1405,  1410,  1414,  1419,
    1424,  1429,  1434,  1439,  1444,  1449,  1454,  1459,  1464,  1469,
    1474,  1479,  1487,  1492,  1500,  1505,  1510,  1515,  1523,  1527,
    1531,  1535,  1539,  1546,  1551,  1559,  1560,  1561,  1562,  1563,
    1564,  1568,  1569,  1570,  1571,  1572,  1576,  1577,  1578,  1579
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "LOAD", "FILE_KW", "AS", "SHOW", "ROWS",
  "WHERE", "TABLE_KW", "CHOOSE", "COLUMNS", "GROUP", "BY", "SUM", "COUNT",
  "AVG", "MIN_KW", "MAX_KW", "ORDER", "DESC", "FIRST", "LAST", "SUMMARIZE",
  "RENAME", "COLUMN", "REMOVE", "SAVE", "TO", "JOIN", "WITH", "ON",
  "LIMIT", "OFFSET", "COMPUTE", "AND", "OR", "NOT", "GE", "LE", "NE",
  "EQEQ", "GT", "LT", "ASSIGN", "COMMA", "DOT", "LPAREN", "RPAREN", "PLUS",
  "MINUS", "STAR", "SLASH", "NEWLINE", "INVALID", "IDENTIFIER", "STRING",
  "NUMBER", "$accept", "program", "line", "statement", "column_list",
  "order_spec_list", "where_expr", "predicate", "relop", "agg_func",
  "arithop", 0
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
     305,   306,   307,   308,   309,   310,   311,   312
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    58,    59,    59,    60,    60,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    62,    62,    63,    63,    63,    63,    64,    64,
      64,    64,    64,    65,    65,    66,    66,    66,    66,    66,
      66,    67,    67,    67,    67,    67,    68,    68,    68,    68
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     2,     1,     2,     5,     4,     4,     7,
       5,     3,     4,     4,     2,     6,     4,     5,    14,     3,
       3,     9,     1,     3,     1,     2,     3,     4,     1,     3,
       3,     3,     2,     5,     5,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       2,     0,     1,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     4,     3,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    14,     0,     0,
       0,     0,     0,     0,     0,     5,     0,     0,    11,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    19,    20,
       0,     0,     0,     0,     0,     7,    28,    12,    13,    22,
       8,     0,     0,     0,    16,     0,     0,     0,     6,    32,
       0,     0,     0,     0,     0,     0,    24,    10,     0,    17,
       0,     0,    29,     0,    30,    31,    23,    41,    42,    43,
      44,    45,     0,    25,     0,    15,     0,     0,    37,    38,
      39,    40,    35,    36,     0,     9,    26,     0,     0,    34,
      33,    27,     0,    46,    47,    48,    49,     0,     0,    21,
       0,     0,     0,     0,    18
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
      -1,     1,    17,    18,    60,    77,    55,    56,   104,    92,
     117
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -52
static const yytype_int8 yypact[] =
{
     -52,     0,   -52,     5,    28,    14,    -2,    29,   -12,    20,
      21,    19,    -7,    -4,    -3,     6,   -52,   -52,     7,     8,
      54,    10,    11,    12,    13,    15,    17,   -52,    18,    22,
      59,    39,    23,    24,    27,   -52,    66,   -19,   -52,    26,
      30,    31,    61,    62,    33,    34,    35,    36,   -52,   -52,
      32,    37,   -19,   -19,    38,   -31,   -52,   -52,   -52,   -52,
      40,    31,    41,    49,   -52,    42,    47,    44,   -52,   -52,
     -28,    45,   -19,   -19,    46,    -1,    74,    50,    48,   -52,
      51,    56,   -52,    16,   -52,    69,   -52,   -52,   -52,   -52,
     -52,   -52,    52,   -52,    53,   -52,    63,    55,   -52,   -52,
     -52,   -52,   -52,   -52,   -26,   -52,    77,    57,   -11,   -52,
     -52,   -52,    67,   -52,   -52,   -52,   -52,    58,    64,   -52,
      68,    65,   100,    70,   -52
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -52,   -52,   -52,   -52,    60,   -52,   -51,   -52,   -52,   -52,
     -52
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
       2,    69,    70,     3,    72,    73,     4,    72,    73,    19,
       5,    25,     6,    87,    88,    89,    90,    91,    52,     7,
      82,    84,    85,     8,     9,    24,    10,    11,    53,    12,
     109,   110,    13,    14,    15,    20,    54,    21,   113,   114,
     115,   116,    26,    27,    74,    28,    29,    30,    31,    22,
      23,    32,    33,    16,    98,    99,   100,   101,   102,   103,
      35,    34,    37,    46,    36,    38,    39,    40,    41,    47,
      42,    51,    43,    44,    61,    62,    67,    45,    80,     0,
      48,    49,    50,    57,    71,    74,    59,    58,    63,    64,
      65,    66,    68,    78,    93,    94,    76,   111,    79,    81,
      83,    86,    97,    95,    72,   123,    96,   105,   106,   107,
     108,   118,   112,     0,   121,   119,     0,     0,     0,   120,
     122,    75,     0,     0,     0,   124
};

static const yytype_int8 yycheck[] =
{
       0,    52,    53,     3,    35,    36,     6,    35,    36,     4,
      10,    13,    12,    14,    15,    16,    17,    18,    37,    19,
      48,    72,    73,    23,    24,    11,    26,    27,    47,    29,
      56,    57,    32,    33,    34,     7,    55,     9,    49,    50,
      51,    52,    13,    55,    45,    25,    25,    28,    55,    21,
      22,    55,    55,    53,    38,    39,    40,    41,    42,    43,
      53,    55,     8,     4,    56,    55,    55,    55,    55,    30,
      55,     5,    55,    55,    13,    13,    44,    55,    31,    -1,
      57,    57,    55,    57,    46,    45,    55,    57,    55,    55,
      55,    55,    55,    44,    20,    45,    55,    20,    56,    55,
      55,    55,    46,    55,    35,     5,    55,    55,    55,    46,
      55,    44,    55,    -1,    46,    57,    -1,    -1,    -1,    55,
      55,    61,    -1,    -1,    -1,    55
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    59,     0,     3,     6,    10,    12,    19,    23,    24,
      26,    27,    29,    32,    33,    34,    53,    60,    61,     4,
       7,     9,    21,    22,    11,    13,    13,    55,    25,    25,
      28,    55,    55,    55,    55,    53,    56,     8,    55,    55,
      55,    55,    55,    55,    55,    55,     4,    30,    57,    57,
      55,     5,    37,    47,    55,    64,    65,    57,    57,    55,
      62,    13,    13,    55,    55,    55,    55,    44,    55,    64,
      64,    46,    35,    36,    45,    62,    55,    63,    44,    56,
      31,    55,    48,    55,    64,    64,    55,    14,    15,    16,
      17,    18,    67,    20,    45,    55,    55,    46,    38,    39,
      40,    41,    42,    43,    66,    55,    55,    46,    55,    56,
      57,    20,    55,    49,    50,    51,    52,    68,    44,    57,
      55,    46,    55,     5,    55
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
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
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
		  Type, Value); \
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
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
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
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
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
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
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
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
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

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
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


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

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

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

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

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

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
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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
  if (yyn == YYPACT_NINF)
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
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
  *++yyvsp = yylval;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 5:

/* Line 1455 of yacc.c  */
#line 1401 "datascript.y"
    { append_stmt((yyvsp[(1) - (2)].stmt)); ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 1406 "datascript.y"
    {
          (yyval.stmt) = make_stmt_load((yyvsp[(5) - (5)].str), (yyvsp[(3) - (5)].str));
          free((yyvsp[(3) - (5)].str)); free((yyvsp[(5) - (5)].str));
      ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 1411 "datascript.y"
    {
          (yyval.stmt) = make_stmt_show_filter((yyvsp[(4) - (4)].expr));
      ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 1415 "datascript.y"
    {
          (yyval.stmt) = make_stmt_choose((yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].slist));
          free((yyvsp[(3) - (4)].str));
      ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 1420 "datascript.y"
    {
          (yyval.stmt) = make_stmt_group((yyvsp[(3) - (7)].str), (yyvsp[(5) - (7)].slist), (yyvsp[(6) - (7)].str), (yyvsp[(7) - (7)].str));
          free((yyvsp[(3) - (7)].str)); free((yyvsp[(6) - (7)].str)); free((yyvsp[(7) - (7)].str));
      ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 1425 "datascript.y"
    {
          (yyval.stmt) = make_stmt_order((yyvsp[(3) - (5)].str), (yyvsp[(5) - (5)].olist));
          free((yyvsp[(3) - (5)].str));
      ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 1430 "datascript.y"
    {
          (yyval.stmt) = make_stmt_show_table((yyvsp[(3) - (3)].str));
          free((yyvsp[(3) - (3)].str));
      ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 1435 "datascript.y"
    {
          (yyval.stmt) = make_stmt_show_first((yyvsp[(3) - (4)].str), atoi((yyvsp[(4) - (4)].str)));
          free((yyvsp[(3) - (4)].str)); free((yyvsp[(4) - (4)].str));
      ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 1440 "datascript.y"
    {
          (yyval.stmt) = make_stmt_show_last((yyvsp[(3) - (4)].str), atoi((yyvsp[(4) - (4)].str)));
          free((yyvsp[(3) - (4)].str)); free((yyvsp[(4) - (4)].str));
      ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 1445 "datascript.y"
    {
          (yyval.stmt) = make_stmt_summarize((yyvsp[(2) - (2)].str));
          free((yyvsp[(2) - (2)].str));
      ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 1450 "datascript.y"
    {
          (yyval.stmt) = make_stmt_rename((yyvsp[(3) - (6)].str), (yyvsp[(4) - (6)].str), (yyvsp[(6) - (6)].str));
          free((yyvsp[(3) - (6)].str)); free((yyvsp[(4) - (6)].str)); free((yyvsp[(6) - (6)].str));
      ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 1455 "datascript.y"
    {
          (yyval.stmt) = make_stmt_remove((yyvsp[(3) - (4)].str), (yyvsp[(4) - (4)].str));
          free((yyvsp[(3) - (4)].str)); free((yyvsp[(4) - (4)].str));
      ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 1460 "datascript.y"
    {
          (yyval.stmt) = make_stmt_save((yyvsp[(4) - (5)].str), (yyvsp[(5) - (5)].str));
          free((yyvsp[(4) - (5)].str)); free((yyvsp[(5) - (5)].str));
      ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 1465 "datascript.y"
    {
          (yyval.stmt) = make_stmt_join((yyvsp[(2) - (14)].str), (yyvsp[(4) - (14)].str), (yyvsp[(6) - (14)].str), (yyvsp[(8) - (14)].str), (yyvsp[(10) - (14)].str), (yyvsp[(12) - (14)].str), (yyvsp[(14) - (14)].str));
          free((yyvsp[(2) - (14)].str)); free((yyvsp[(4) - (14)].str)); free((yyvsp[(6) - (14)].str)); free((yyvsp[(8) - (14)].str)); free((yyvsp[(10) - (14)].str)); free((yyvsp[(12) - (14)].str)); free((yyvsp[(14) - (14)].str));
      ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 1470 "datascript.y"
    {
          (yyval.stmt) = make_stmt_limit((yyvsp[(2) - (3)].str), atoi((yyvsp[(3) - (3)].str)));
          free((yyvsp[(2) - (3)].str)); free((yyvsp[(3) - (3)].str));
      ;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 1475 "datascript.y"
    {
          (yyval.stmt) = make_stmt_offset((yyvsp[(2) - (3)].str), atoi((yyvsp[(3) - (3)].str)));
          free((yyvsp[(2) - (3)].str)); free((yyvsp[(3) - (3)].str));
      ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 1480 "datascript.y"
    {
          (yyval.stmt) = make_stmt_compute((yyvsp[(2) - (9)].str), (yyvsp[(3) - (9)].str), (yyvsp[(5) - (9)].str), (yyvsp[(7) - (9)].str), (yyvsp[(8) - (9)].str), (yyvsp[(9) - (9)].str));
          free((yyvsp[(2) - (9)].str)); free((yyvsp[(3) - (9)].str)); free((yyvsp[(5) - (9)].str)); free((yyvsp[(7) - (9)].str)); free((yyvsp[(8) - (9)].str)); free((yyvsp[(9) - (9)].str));
      ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 1488 "datascript.y"
    {
          (yyval.slist) = make_str_list((yyvsp[(1) - (1)].str));
          free((yyvsp[(1) - (1)].str));
      ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 1493 "datascript.y"
    {
          (yyval.slist) = append_str_list((yyvsp[(1) - (3)].slist), (yyvsp[(3) - (3)].str));
          free((yyvsp[(3) - (3)].str));
      ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 1501 "datascript.y"
    {
          (yyval.olist) = make_order_spec_list((yyvsp[(1) - (1)].str), 0);
          free((yyvsp[(1) - (1)].str));
      ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 1506 "datascript.y"
    {
          (yyval.olist) = make_order_spec_list((yyvsp[(1) - (2)].str), 1);
          free((yyvsp[(1) - (2)].str));
      ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 1511 "datascript.y"
    {
          (yyval.olist) = append_order_spec((yyvsp[(1) - (3)].olist), (yyvsp[(3) - (3)].str), 0);
          free((yyvsp[(3) - (3)].str));
      ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 1516 "datascript.y"
    {
          (yyval.olist) = append_order_spec((yyvsp[(1) - (4)].olist), (yyvsp[(3) - (4)].str), 1);
          free((yyvsp[(3) - (4)].str));
      ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 1524 "datascript.y"
    {
          (yyval.expr) = (yyvsp[(1) - (1)].expr);
      ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 1528 "datascript.y"
    {
          (yyval.expr) = (yyvsp[(2) - (3)].expr);
      ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 1532 "datascript.y"
    {
          (yyval.expr) = make_expr_bin(EXPR_AND, (yyvsp[(1) - (3)].expr), (yyvsp[(3) - (3)].expr));
      ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 1536 "datascript.y"
    {
          (yyval.expr) = make_expr_bin(EXPR_OR, (yyvsp[(1) - (3)].expr), (yyvsp[(3) - (3)].expr));
      ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 1540 "datascript.y"
    {
          (yyval.expr) = make_expr_not((yyvsp[(2) - (2)].expr));
      ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 1547 "datascript.y"
    {
          (yyval.expr) = make_expr_compare((yyvsp[(1) - (5)].str), (yyvsp[(3) - (5)].str), (yyvsp[(4) - (5)].str), (yyvsp[(5) - (5)].str), 0);
          free((yyvsp[(1) - (5)].str)); free((yyvsp[(3) - (5)].str)); free((yyvsp[(4) - (5)].str)); free((yyvsp[(5) - (5)].str));
      ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 1552 "datascript.y"
    {
          (yyval.expr) = make_expr_compare((yyvsp[(1) - (5)].str), (yyvsp[(3) - (5)].str), (yyvsp[(4) - (5)].str), (yyvsp[(5) - (5)].str), 1);
          free((yyvsp[(1) - (5)].str)); free((yyvsp[(3) - (5)].str)); free((yyvsp[(4) - (5)].str)); free((yyvsp[(5) - (5)].str));
      ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 1559 "datascript.y"
    { (yyval.str) = xstrdup(">"); ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 1560 "datascript.y"
    { (yyval.str) = xstrdup("<"); ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 1561 "datascript.y"
    { (yyval.str) = xstrdup(">="); ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 1562 "datascript.y"
    { (yyval.str) = xstrdup("<="); ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 1563 "datascript.y"
    { (yyval.str) = xstrdup("!="); ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 1564 "datascript.y"
    { (yyval.str) = xstrdup("=="); ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 1568 "datascript.y"
    { (yyval.str) = xstrdup("sum"); ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 1569 "datascript.y"
    { (yyval.str) = xstrdup("count"); ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 1570 "datascript.y"
    { (yyval.str) = xstrdup("avg"); ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 1571 "datascript.y"
    { (yyval.str) = xstrdup("min"); ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 1572 "datascript.y"
    { (yyval.str) = xstrdup("max"); ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 1576 "datascript.y"
    { (yyval.str) = xstrdup("+"); ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 1577 "datascript.y"
    { (yyval.str) = xstrdup("-"); ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 1578 "datascript.y"
    { (yyval.str) = xstrdup("*"); ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 1579 "datascript.y"
    { (yyval.str) = xstrdup("/"); ;}
    break;



/* Line 1455 of yacc.c  */
#line 3232 "datascript.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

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
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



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
		      yytoken, &yylval);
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
      if (yyn != YYPACT_NINF)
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


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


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

#if !defined(yyoverflow) || YYERROR_VERBOSE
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
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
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



/* Line 1675 of yacc.c  */
#line 1582 "datascript.y"


void yyerror(const char *s)
{
    fprintf(stderr, "Syntax Error (line %d, col %d): %s\n", yylineno, yycolumn, s);
}

static void print_usage(const char* prog)
{
    fprintf(stderr, "Usage: %s [--emit-ast] [--emit-ir] [--check-only] [--opt-level N] <input.ds> [output.py|-]\n", prog);
}

int main(int argc, char** argv)
{
    FILE* in = NULL;
    const char* input_path = NULL;
    const char* output_path = "-";
    int i;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--emit-ast") == 0) {
            flag_emit_ast = 1;
        } else if (strcmp(argv[i], "--emit-ir") == 0) {
            flag_emit_ir = 1;
        } else if (strcmp(argv[i], "--check-only") == 0) {
            flag_check_only = 1;
        } else if (strcmp(argv[i], "--opt-level") == 0) {
            if (i + 1 >= argc) {
                print_usage(argv[0]);
                return 1;
            }
            opt_level = atoi(argv[++i]);
            if (opt_level < 0) opt_level = 0;
        } else if (!input_path) {
            input_path = argv[i];
        } else if (strcmp(output_path, "-") == 0) {
            output_path = argv[i];
        } else {
            print_usage(argv[0]);
            return 1;
        }
    }

    if (!input_path) {
        print_usage(argv[0]);
        return 1;
    }

    in = fopen(input_path, "r");
    if (!in) {
        perror("Cannot open input script");
        return 1;
    }

    yyin = in;

    if (yyparse() != 0) {
        fclose(in);
        cleanup_program();
        fprintf(stderr, "Compilation failed.\n");
        return 1;
    }

    semantic_check_program();
    optimize_program();

    if (flag_emit_ast) {
        emit_ast();
    }
    if (flag_emit_ir) {
        emit_ir();
    }

    if (!flag_check_only) {
        if (strcmp(output_path, "-") != 0) {
            pyout = fopen(output_path, "w");
            if (!pyout) {
                perror("Cannot open output file");
                fclose(in);
                cleanup_program();
                return 1;
            }
        } else {
            pyout = stdout;
        }

        emit_python_program();

        if (pyout != stdout) {
            fclose(pyout);
            pyout = NULL;
            printf("Compilation successful. Python code written to %s\n", output_path);
        }
    } else {
        printf("Check successful. No code emitted.\n");
    }

    fclose(in);
    cleanup_program();
    return 0;
}

