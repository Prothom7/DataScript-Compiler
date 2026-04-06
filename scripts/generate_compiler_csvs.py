import csv
from pathlib import Path


def write_csv(path: Path, headers, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(headers)
        writer.writerows(rows)


def main():
    data_dir = Path(__file__).resolve().parents[1] / "data"

    write_csv(
        data_dir / "symbol_table.csv",
        ["variable", "type", "scope", "memory_address"],
        [
            ["x", "int", "global", "0x1000"],
            ["rate", "float", "global", "0x1004"],
            ["count", "int", "function_main", "0x2000"],
            ["msg", "string", "function_main", "0x2008"],
            ["i", "int", "for_loop", "0x2010"],
        ],
    )

    write_csv(
        data_dir / "token_table.csv",
        ["token_type", "lexeme", "line_number"],
        [
            ["KEYWORD", "int", 1],
            ["IDENTIFIER", "x", 1],
            ["ASSIGN", "=", 1],
            ["NUMBER", "42", 1],
            ["SEMICOLON", ";", 1],
            ["KEYWORD", "if", 3],
            ["LPAREN", "(", 3],
            ["IDENTIFIER", "x", 3],
            ["GT", ">", 3],
            ["NUMBER", "0", 3],
            ["RPAREN", ")", 3],
        ],
    )

    write_csv(
        data_dir / "parse_table.csv",
        ["non_terminal", "lookahead", "production_rule", "action"],
        [
            ["Stmt", "IDENTIFIER", "Stmt -> IDENTIFIER ASSIGN Expr", "shift"],
            ["Stmt", "IF", "Stmt -> IF LPAREN Expr RPAREN Block", "shift"],
            ["Expr", "IDENTIFIER", "Expr -> Term ExprPrime", "predict"],
            ["ExprPrime", "PLUS", "ExprPrime -> PLUS Term ExprPrime", "predict"],
            ["ExprPrime", "RPAREN", "ExprPrime -> epsilon", "reduce"],
            ["Term", "NUMBER", "Term -> Factor TermPrime", "predict"],
        ],
    )

    write_csv(
        data_dir / "ir_table.csv",
        ["instruction_no", "op", "arg1", "arg2", "result"],
        [
            [1, "assign", "10", "", "t1"],
            [2, "mul", "t1", "2", "t2"],
            [3, "add", "t2", "5", "t3"],
            [4, "cmp_gt", "t3", "20", "t4"],
            [5, "if_false_goto", "t4", "", "L1"],
            [6, "assign", "t3", "", "x"],
            [7, "label", "", "", "L1"],
        ],
    )

    write_csv(
        data_dir / "error_log.csv",
        ["error_type", "line_number", "description"],
        [
            ["Lexical", 2, "Unexpected character '@'"],
            ["Syntax", 7, "Missing closing parenthesis in if condition"],
            ["Semantic", 12, "Type mismatch: assigning string to int variable"],
            ["Semantic", 18, "Use of undeclared variable 'tempVal'"],
            ["Syntax", 21, "Unexpected token 'else' without matching if"],
        ],
    )

    print(f"Compiler CSV files generated at: {data_dir}")


if __name__ == "__main__":
    main()
