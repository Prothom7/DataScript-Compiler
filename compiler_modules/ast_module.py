import argparse
from dataclasses import dataclass


@dataclass
class ASTNode:
    kind: str
    value: str = ""
    left: "ASTNode | None" = None
    right: "ASTNode | None" = None


def tokenize_expr(expr: str):
    tokens = []
    current = []
    for ch in expr:
        if ch.isalnum() or ch == "_":
            current.append(ch)
            continue
        if current:
            tokens.append("".join(current))
            current = []
        if ch in "+-*/()":
            tokens.append(ch)
        elif ch.isspace():
            continue
        else:
            raise ValueError(f"Unsupported character in expression: '{ch}'")
    if current:
        tokens.append("".join(current))
    return tokens


class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.i = 0

    def peek(self):
        return self.tokens[self.i] if self.i < len(self.tokens) else None

    def eat(self, expected=None):
        tok = self.peek()
        if tok is None:
            raise ValueError("Unexpected end of expression")
        if expected is not None and tok != expected:
            raise ValueError(f"Expected '{expected}', got '{tok}'")
        self.i += 1
        return tok

    def parse_factor(self):
        tok = self.peek()
        if tok == "(":
            self.eat("(")
            node = self.parse_expr()
            self.eat(")")
            return node
        self.eat()
        return ASTNode("id", tok)

    def parse_term(self):
        node = self.parse_factor()
        while self.peek() in ("*", "/"):
            op = self.eat()
            node = ASTNode("binop", op, node, self.parse_factor())
        return node

    def parse_expr(self):
        node = self.parse_term()
        while self.peek() in ("+", "-"):
            op = self.eat()
            node = ASTNode("binop", op, node, self.parse_term())
        return node


def parse_assignment(stmt: str):
    if "=" not in stmt:
        raise ValueError("Assignment required. Example: x = a + b * 2")
    lhs, rhs = stmt.split("=", 1)
    lhs = lhs.strip()
    rhs = rhs.strip()
    if not lhs.isidentifier():
        raise ValueError(f"Invalid identifier: {lhs}")

    tokens = tokenize_expr(rhs)
    parser = Parser(tokens)
    expr_tree = parser.parse_expr()
    if parser.peek() is not None:
        raise ValueError(f"Unexpected token: {parser.peek()}")

    return ASTNode("assign", "=", ASTNode("id", lhs), expr_tree)


def print_ast(node: ASTNode, indent: int = 0):
    pad = "  " * indent
    label = f"{node.kind}:{node.value}" if node.value else node.kind
    print(f"{pad}{label}")
    if node.left:
        print_ast(node.left, indent + 1)
    if node.right:
        print_ast(node.right, indent + 1)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Build and print AST for a simple assignment expression.")
    parser.add_argument("--statement", required=True, help='Example: "x = a + b * 2"')
    args = parser.parse_args()

    ast = parse_assignment(args.statement)
    print_ast(ast)
