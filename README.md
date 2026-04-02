# DataScript Compiler

DataScript is a DSL compiler that transpiles table-oriented scripts into Python pandas code.

## Highlights

- Lexer + parser implemented with Flex and Bison
- AST-based pipeline (parse -> semantic analysis -> optional IR/AST emit -> codegen)
- Semantic checks:
  - dataframe declaration/usage
  - duplicate dataframe names
  - simple column tracking
  - basic type consistency for string/number comparisons
- Rich WHERE expressions:
  - `AND`, `OR`, `NOT`, parentheses
- Extended operations:
  - `JOIN ... WITH ... ON ... AS ...`
  - `GROUP BY` with `SUM|COUNT|AVG|MIN|MAX`
  - multi-column `ORDER BY` with per-column `DESC`
  - `LIMIT`, `OFFSET`
  - derived numeric columns via `COMPUTE`

## Build (macOS/Linux)

```bash
bison -d datascript.y
flex datascript.l
cc lex.yy.c datascript.tab.c -o datascript
```

Note: On macOS you typically do **not** link `-lfl`.

## Usage

```bash
./datascript [--emit-ast] [--emit-ir] [--check-only] [--opt-level N] <input.ds> [output.py|-]
```

- `--emit-ast`: print parsed AST summary
- `--emit-ir`: print lowered IR-like plan summary
- `--check-only`: run parse + semantic analysis without codegen
- `--opt-level N`: optimization level placeholder (`N>=0`)

## Example

Input (`examples/demo.ds`):

```text
LOAD FILE "sales.csv" AS s
SHOW ROWS WHERE s.region == "East" AND s.amount >= 100
CHOOSE COLUMNS s region,amount
GROUP BY s BY region SUM amount
ORDER BY s BY region DESC, amount
COMPUTE s discounted = s.amount * 0.9
LIMIT s 5
OFFSET s 2
SUMMARIZE s
SAVE TO FILE s "out.csv"
```

Compile:

```bash
./datascript --emit-ast --emit-ir examples/demo.ds generated.py
```

## DSL Snippets

- `LOAD FILE "f.csv" AS df`
- `SHOW ROWS WHERE df.col >= 10`
- `SHOW ROWS WHERE NOT (df.city == "LA" OR df.city == "NY")`
- `CHOOSE COLUMNS df c1,c2,c3`
- `GROUP BY df BY c1,c2 AVG c3`
- `ORDER BY df BY c1 DESC, c2`
- `JOIN left WITH right ON left.id = right.customer_id AS merged`
- `COMPUTE df revenue = df.price * 10`
- `LIMIT df 20`
- `OFFSET df 100`

## Project Structure

- `datascript.l`: lexer/tokenization rules
- `datascript.y`: grammar, AST types, semantic analysis, code generation
- `examples/`: sample DataScript programs
- `tests/`: smoke tests

## Future Roadmap

- Better optimization passes (`predicate pushdown`, `projection pruning`)
- Null predicates (`IS NULL`, `IS NOT NULL`)
- Source-map style DSL->Python line mapping
- SQL backend in addition to pandas
