# DataScript Run Guide (Windows Command Prompt)

This file contains only Windows Command Prompt (`cmd`) commands to start the compiler and run each scenario in `ds`.

## 1. Open project folder

From Command Prompt, go to project root:

```bat
cd /d "d:\Files\Academic\3-2\Compiler Project"
```

## 2. Build/start the compiler

Run these commands to create `datascript.exe`:

```bat
bison -d datascript.y
flex datascript.l
g++ lex.yy.c datascript.tab.c -o datascript.exe
```

## 3. Generate CSV data required by scenarios

```bat
python scripts/generate_compiler_csvs.py
```

## 4. Run each feature scenario (`ds`)

Filter:

```bat
datascript.exe ds\feature_filter.ds -
```

Choose columns:

```bat
datascript.exe ds\feature_choose_columns.ds -
```

Group by count:

```bat
datascript.exe ds\feature_groupby_count.ds -
```

Order by:

```bat
datascript.exe ds\feature_orderby.ds -
```

Compute:

```bat
datascript.exe ds\feature_compute.ds -
```

Limit:

```bat
datascript.exe ds\feature_limit.ds -
```

Offset:

```bat
datascript.exe ds\feature_offset.ds -
```

Summarize:

```bat
datascript.exe ds\feature_summarize.ds -
```

Save to CSV:

```bat
datascript.exe ds\feature_save.ds -
```

Combined full showcase:

```bat
datascript.exe ds\features_showcase.ds -
```

## 5. Run AST + IR scenario from `.ds`

```bat
datascript.exe --emit-ast --emit-ir ds\ast_ir_showcase.ds -
```

## 6. Run error scenarios from `.ds`

Lexical error:

```bat
datascript.exe --check-only ds\error_lexical.ds
```

Syntax error:

```bat
datascript.exe --check-only ds\error_syntax.ds
```

Semantic error:

```bat
datascript.exe --check-only ds\error_semantic.ds
```
