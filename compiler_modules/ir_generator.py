import argparse
from pathlib import Path
import sys

if __package__ is None or __package__ == "":
    sys.path.append(str(Path(__file__).resolve().parents[1]))

from compiler_modules.ast_module import ASTNode, parse_assignment


class IRGenerator:
    def __init__(self):
        self.temp_count = 0
        self.code = []

    def new_temp(self):
        self.temp_count += 1
        return f"t{self.temp_count}"

    def emit_expr(self, node: ASTNode):
        if node.kind == "id":
            return node.value

        left = self.emit_expr(node.left)
        right = self.emit_expr(node.right)
        temp = self.new_temp()
        self.code.append((node.value, left, right, temp))
        return temp

    def emit_assignment(self, root: ASTNode):
        if root.kind != "assign":
            raise ValueError("Root AST node must be an assignment")

        dest = root.left.value
        src = self.emit_expr(root.right)
        self.code.append(("assign", src, "", dest))

    def print_code(self):
        print("Three-Address Code (IR):")
        for idx, (op, a1, a2, out) in enumerate(self.code, start=1):
            print(f"{idx:02d}: ({op}, {a1}, {a2}, {out})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generate three-address IR from a simple assignment statement.")
    parser.add_argument("--statement", required=True, help='Example: "x = a + b * 2"')
    args = parser.parse_args()

    ast = parse_assignment(args.statement)
    ir = IRGenerator()
    ir.emit_assignment(ast)
    ir.print_code()
