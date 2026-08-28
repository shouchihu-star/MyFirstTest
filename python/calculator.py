"""A small command-line calculator."""

import ast
import operator


OPERATORS = {
    ast.Add: operator.add,
    ast.Sub: operator.sub,
    ast.Mult: operator.mul,
    ast.Div: operator.truediv,
    ast.USub: operator.neg,
    ast.UAdd: operator.pos,
}


def evaluate(expression: str) -> int | float:
    """Evaluate an arithmetic expression using only supported operations."""
    tree = ast.parse(expression, mode="eval")
    return _evaluate_node(tree.body)


def _evaluate_node(node: ast.AST) -> int | float:
    if isinstance(node, ast.Constant) and isinstance(node.value, (int, float)):
        return node.value

    if isinstance(node, ast.UnaryOp) and type(node.op) in OPERATORS:
        return OPERATORS[type(node.op)](_evaluate_node(node.operand))

    if isinstance(node, ast.BinOp) and type(node.op) in OPERATORS:
        left = _evaluate_node(node.left)
        right = _evaluate_node(node.right)
        return OPERATORS[type(node.op)](left, right)

    raise ValueError("只支援數字、+、-、*、/ 和括號")


def main() -> None:
    print("簡易計算機：輸入算式計算，輸入 quit 或 exit 結束。")

    while True:
        expression = input("> ").strip()
        if expression.lower() in {"quit", "exit"}:
            print("計算機已結束。")
            break
        if not expression:
            continue

        try:
            print(f"= {evaluate(expression)}")
        except (SyntaxError, ValueError, TypeError, ZeroDivisionError) as error:
            print(f"錯誤：{error}")


if __name__ == "__main__":
    main()
