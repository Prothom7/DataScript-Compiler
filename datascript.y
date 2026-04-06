%{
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
%}

%error-verbose

%union {
    char* str;
    StrList* slist;
    OrderSpecList* olist;
    Expr* expr;
    Stmt* stmt;
}

%token LOAD FILE_KW AS
%token SHOW ROWS WHERE TABLE_KW
%token CHOOSE COLUMNS
%token GROUP BY SUM COUNT AVG MIN_KW MAX_KW
%token ORDER DESC
%token FIRST LAST
%token SUMMARIZE
%token RENAME COLUMN REMOVE
%token SAVE TO
%token JOIN WITH ON
%token LIMIT OFFSET COMPUTE
%token AND OR NOT
%token GE LE NE EQEQ GT LT ASSIGN COMMA DOT LPAREN RPAREN PLUS MINUS STAR SLASH
%token NEWLINE INVALID
%token <str> IDENTIFIER STRING NUMBER

%type <str> relop agg_func arithop
%type <slist> column_list
%type <olist> order_spec_list
%type <expr> where_expr predicate
%type <stmt> statement

%left OR
%left AND
%right NOT

%%

program
    : /* empty */
    | program line
    ;

line
    : NEWLINE
    | statement NEWLINE   { append_stmt($1); }
    ;

statement
    : LOAD FILE_KW STRING AS IDENTIFIER
      {
          $$ = make_stmt_load($5, $3);
          free($3); free($5);
      }
    | SHOW ROWS WHERE where_expr
      {
          $$ = make_stmt_show_filter($4);
      }
    | CHOOSE COLUMNS IDENTIFIER column_list
      {
          $$ = make_stmt_choose($3, $4);
          free($3);
      }
    | GROUP BY IDENTIFIER BY column_list agg_func IDENTIFIER
      {
          $$ = make_stmt_group($3, $5, $6, $7);
          free($3); free($6); free($7);
      }
    | ORDER BY IDENTIFIER BY order_spec_list
      {
          $$ = make_stmt_order($3, $5);
          free($3);
      }
    | SHOW TABLE_KW IDENTIFIER
      {
          $$ = make_stmt_show_table($3);
          free($3);
      }
    | SHOW FIRST IDENTIFIER NUMBER
      {
          $$ = make_stmt_show_first($3, atoi($4));
          free($3); free($4);
      }
    | SHOW LAST IDENTIFIER NUMBER
      {
          $$ = make_stmt_show_last($3, atoi($4));
          free($3); free($4);
      }
    | SUMMARIZE IDENTIFIER
      {
          $$ = make_stmt_summarize($2);
          free($2);
      }
    | RENAME COLUMN IDENTIFIER IDENTIFIER ASSIGN IDENTIFIER
      {
          $$ = make_stmt_rename($3, $4, $6);
          free($3); free($4); free($6);
      }
    | REMOVE COLUMN IDENTIFIER IDENTIFIER
      {
          $$ = make_stmt_remove($3, $4);
          free($3); free($4);
      }
    | SAVE TO FILE_KW IDENTIFIER STRING
      {
          $$ = make_stmt_save($4, $5);
          free($4); free($5);
      }
    | JOIN IDENTIFIER WITH IDENTIFIER ON IDENTIFIER DOT IDENTIFIER ASSIGN IDENTIFIER DOT IDENTIFIER AS IDENTIFIER
      {
          $$ = make_stmt_join($2, $4, $6, $8, $10, $12, $14);
          free($2); free($4); free($6); free($8); free($10); free($12); free($14);
      }
    | LIMIT IDENTIFIER NUMBER
      {
          $$ = make_stmt_limit($2, atoi($3));
          free($2); free($3);
      }
    | OFFSET IDENTIFIER NUMBER
      {
          $$ = make_stmt_offset($2, atoi($3));
          free($2); free($3);
      }
    | COMPUTE IDENTIFIER IDENTIFIER ASSIGN IDENTIFIER DOT IDENTIFIER arithop NUMBER
      {
          $$ = make_stmt_compute($2, $3, $5, $7, $8, $9);
          free($2); free($3); free($5); free($7); free($8); free($9);
      }
    ;

column_list
    : IDENTIFIER
      {
          $$ = make_str_list($1);
          free($1);
      }
    | column_list COMMA IDENTIFIER
      {
          $$ = append_str_list($1, $3);
          free($3);
      }
    ;

order_spec_list
    : IDENTIFIER
      {
          $$ = make_order_spec_list($1, 0);
          free($1);
      }
    | IDENTIFIER DESC
      {
          $$ = make_order_spec_list($1, 1);
          free($1);
      }
    | order_spec_list COMMA IDENTIFIER
      {
          $$ = append_order_spec($1, $3, 0);
          free($3);
      }
    | order_spec_list COMMA IDENTIFIER DESC
      {
          $$ = append_order_spec($1, $3, 1);
          free($3);
      }
    ;

where_expr
    : predicate
      {
          $$ = $1;
      }
    | LPAREN where_expr RPAREN
      {
          $$ = $2;
      }
    | where_expr AND where_expr
      {
          $$ = make_expr_bin(EXPR_AND, $1, $3);
      }
    | where_expr OR where_expr
      {
          $$ = make_expr_bin(EXPR_OR, $1, $3);
      }
    | NOT where_expr
      {
          $$ = make_expr_not($2);
      }
    ;

predicate
    : IDENTIFIER DOT IDENTIFIER relop NUMBER
      {
          $$ = make_expr_compare($1, $3, $4, $5, 0);
          free($1); free($3); free($4); free($5);
      }
    | IDENTIFIER DOT IDENTIFIER relop STRING
      {
          $$ = make_expr_compare($1, $3, $4, $5, 1);
          free($1); free($3); free($4); free($5);
      }
    ;

relop
    : GT   { $$ = xstrdup(">"); }
    | LT   { $$ = xstrdup("<"); }
    | GE   { $$ = xstrdup(">="); }
    | LE   { $$ = xstrdup("<="); }
    | NE   { $$ = xstrdup("!="); }
    | EQEQ { $$ = xstrdup("=="); }
    ;

agg_func
    : SUM    { $$ = xstrdup("sum"); }
    | COUNT  { $$ = xstrdup("count"); }
    | AVG    { $$ = xstrdup("avg"); }
    | MIN_KW { $$ = xstrdup("min"); }
    | MAX_KW { $$ = xstrdup("max"); }
    ;

arithop
    : PLUS  { $$ = xstrdup("+"); }
    | MINUS { $$ = xstrdup("-"); }
    | STAR  { $$ = xstrdup("*"); }
    | SLASH { $$ = xstrdup("/"); }
    ;

%%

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
