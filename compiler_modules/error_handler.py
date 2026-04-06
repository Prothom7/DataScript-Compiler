import argparse
from dataclasses import dataclass


@dataclass
class CompilerError:
    error_type: str
    line: int
    description: str


class ErrorHandler:
    def __init__(self):
        self.errors = []

    def report_lexical(self, line: int, description: str):
        self.errors.append(CompilerError("Lexical", line, description))

    def report_syntax(self, line: int, description: str):
        self.errors.append(CompilerError("Syntax", line, description))

    def report_semantic(self, line: int, description: str):
        self.errors.append(CompilerError("Semantic", line, description))

    def has_errors(self):
        return bool(self.errors)

    def print_report(self):
        if not self.errors:
            print("No compiler errors.")
            return
        print("Compiler Error Report:")
        for i, err in enumerate(self.errors, start=1):
            print(f"{i:02d}. [{err.error_type}] line {err.line}: {err.description}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Demo lexical/syntax/semantic error handling module.")
    parser.add_argument("--demo", action="store_true", help="Run a demo error sequence")
    args = parser.parse_args()

    handler = ErrorHandler()
    if args.demo:
        handler.report_lexical(2, "Unexpected character '@'")
        handler.report_syntax(7, "Missing closing parenthesis")
        handler.report_semantic(12, "Type mismatch assigning string to int")
    handler.print_report()
