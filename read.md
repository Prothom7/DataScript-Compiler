# DataScript Compiler: Run Guide, Rubric Check, and Demos

This guide explains how to build and run the compiler, how to execute demo scripts, and how the current project maps to the provided rubric.

## 1. Project at a glance

DataScript is a DSL compiler built with Flex + Bison. It parses `.ds` scripts, performs semantic checks, and emits Python pandas code.

Main source files:
- `datascript.l` (Flex lexer)
- `datascript.y` (Bison parser + semantic checks + code generation)

## 2. Build instructions

### Windows (PowerShell)

```powershell
bison -d datascript.y
flex datascript.l
g++ lex.yy.c datascript.tab.c -o datascript.exe
```

### macOS/Linux

```bash
bison -d datascript.y
flex datascript.l
cc lex.yy.c datascript.tab.c -o datascript
```

## 3. Run instructions

### Check only (parse + semantic analysis, no Python output)

Windows:

```powershell
.\datascript.exe --check-only examples/demo_capabilities.ds
```

macOS/Linux:

```bash
./datascript --check-only examples/demo_capabilities.ds
```

### Compile to Python file

Windows:

```powershell
.\datascript.exe examples/demo_capabilities.ds generated_demo.py
```

macOS/Linux:

```bash
./datascript examples/demo_capabilities.ds generated_demo.py
```

### Print generated Python to terminal

Windows:

```powershell
.\datascript.exe examples/demo_capabilities.ds -
```

macOS/Linux:

```bash
./datascript examples/demo_capabilities.ds -
```

### Optional debug outputs

```powershell
.\datascript.exe --emit-ast --emit-ir examples/demo_capabilities.ds generated_demo.py
```

## 4. Demo scripts

### A. Full capability demo
- File: `examples/demo_capabilities.ds`
- Covers: load, filtering (`AND`/`OR`/`NOT`), projection, group-by aggregation, sort, join, derived column (`COMPUTE`), limit/offset, show table/head/tail, summarize, rename/remove column, save.

Run:

```powershell
.\datascript.exe --emit-ast --emit-ir examples/demo_capabilities.ds out_capabilities.py
```

### B. Type-checking semantic error demo
- File: `examples/demo_type_error.ds`
- Purpose: demonstrates type consistency check for a column used once as number and later as string.

Run:

```powershell
.\datascript.exe --check-only examples/demo_type_error.ds
```

Expected: semantic/type error.

### C. Missing dataframe semantic error demo
- File: `examples/demo_missing_df_error.ds`
- Purpose: references an undeclared dataframe.

Run:

```powershell
.\datascript.exe --check-only examples/demo_missing_df_error.ds
```

Expected: semantic error for missing dataframe.

### D. Invalid token lexical/syntax error demo
- File: `examples/demo_invalid_token_error.ds`
- Purpose: contains an illegal token (`@`) to trigger lexer invalid token handling.

Run:

```powershell
.\datascript.exe --check-only examples/demo_invalid_token_error.ds
```

Expected: syntax error mentioning unexpected `INVALID`.

## 5. Rubric coverage assessment

Based on the rubric PDF and source behavior, coverage is:

### Lexical Analysis using Flex
- Token Definitions: Met
  - `datascript.l` defines keyword/operator/identifier/string/number tokens.
- Handling Invalid Tokens: Met
  - Catch-all rule `.` returns `INVALID` token.
- Integration with Bison: Met
  - Lexer includes `datascript.tab.h` and returns parser tokens.

### Syntax Analysis using Bison
- Well-defined grammar rules (aligned with proposal): Met
  - Structured rules for statements, expressions, operators, and precedence.
- Syntax Error Handling: Met
  - `yyerror` reports line/column syntax errors.
- Organized parsing logic: Met
  - Grammar and helper constructors are structured and separated.

### Correctness of Execution Behavior
- Variable Declaration & Assignment: Partially Met (DSL interpretation)
  - Dataframe declaration is supported via `LOAD ... AS name`.
  - Derived-column assignment is supported via `COMPUTE`.
  - Traditional scalar variable assignment is not part of this DSL.
- Expression Evaluation: Met
  - Relational comparisons and boolean logic in `WHERE` are supported.
- Conditional Statements (`if/else`): Not Implemented
  - No `if`/`else` construct in current DSL grammar.
- Loops, Functions: Not Implemented
  - No loop/function constructs in current DSL grammar.

### Unique / Advanced Features
- Extra feature: Met
  - Includes intermediate representation output (`--emit-ir`).
  - Includes optimization hook (`--opt-level`, placeholder structure).
  - Includes advanced DSL operations (`JOIN`, `GROUP BY`, multi-column `ORDER BY`, `LIMIT/OFFSET`, `COMPUTE`).

## 6. Quick demonstration flow for evaluation

Run these in order:

```powershell
bison -d datascript.y
flex datascript.l
g++ lex.yy.c datascript.tab.c -o datascript.exe

.\datascript.exe --check-only examples/demo_capabilities.ds
.\datascript.exe --emit-ast --emit-ir examples/demo_capabilities.ds out_capabilities.py

.\datascript.exe --check-only examples/demo_type_error.ds
.\datascript.exe --check-only examples/demo_missing_df_error.ds
.\datascript.exe --check-only examples/demo_invalid_token_error.ds
```

For the first two commands, expect success. For the last three, expect controlled failures that demonstrate diagnostics.

## 7. If you need full rubric compliance for generic language features

To fully satisfy rubric items like `if/else`, loops, and functions, the DSL grammar must be extended in both:
- Lexer (`datascript.l`) for new keywords/tokens
- Parser/semantic/codegen (`datascript.y`) for grammar rules and behavior
