#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

echo "[1/4] Building compiler"
bison -d datascript.y
flex datascript.l
cc lex.yy.c datascript.tab.c -o datascript

echo "[2/4] Valid program check"
./datascript --check-only tests/smoke_valid.ds >/tmp/ds_valid.out

grep -q "Check successful" /tmp/ds_valid.out

echo "[3/4] Valid program codegen"
./datascript tests/smoke_valid.ds /tmp/ds_generated.py

grep -q "pd.read_csv" /tmp/ds_generated.py
grep -q "merge(" /tmp/ds_generated.py
grep -q "sort_values" /tmp/ds_generated.py

echo "[4/4] Invalid program should fail"
if ./datascript --check-only tests/smoke_invalid.ds >/tmp/ds_invalid.out 2>/tmp/ds_invalid.err; then
  echo "Expected failure but got success"
  exit 1
fi

grep -q "dataframe 'missing_df' not found" /tmp/ds_invalid.err

echo "All tests passed"
