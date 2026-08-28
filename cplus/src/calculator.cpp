#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

class Calculator {
public:
	explicit Calculator(const string& expression) : expression(expression), position(0) {}

	double calculate() {
		double result = parseExpression();
		skipSpaces();
		if (position != expression.size()) {
			throw invalid_argument("只支援數字、+、-、*、/ 和括號");
		}
		return result;
	}

private:
	const string& expression;
	size_t position;

	void skipSpaces() {
		while (position < expression.size() && isspace(static_cast<unsigned char>(expression[position]))) {
			++position;
		}
	}

	double parseExpression() {
		double result = parseTerm();
		while (true) {
			skipSpaces();
			if (position >= expression.size() || (expression[position] != '+' && expression[position] != '-')) {
				return result;
			}

			char operation = expression[position++];
			double nextTerm = parseTerm();
			result = operation == '+' ? result + nextTerm : result - nextTerm;
		}
	}

	double parseTerm() {
		double result = parseFactor();
		while (true) {
			skipSpaces();
			if (position >= expression.size() || (expression[position] != '*' && expression[position] != '/')) {
				return result;
			}

			char operation = expression[position++];
			double nextFactor = parseFactor();
			if (operation == '/') {
				if (nextFactor == 0) {
					throw invalid_argument("不能除以零");
				}
				result /= nextFactor;
			} else {
				result *= nextFactor;
			}
		}
	}

	double parseFactor() {
		skipSpaces();
		if (position >= expression.size()) {
			throw invalid_argument("算式不完整");
		}

		if (expression[position] == '+' || expression[position] == '-') {
			char sign = expression[position++];
			double value = parseFactor();
			return sign == '-' ? -value : value;
		}

		if (expression[position] == '(') {
			++position;
			double result = parseExpression();
			skipSpaces();
			if (position >= expression.size() || expression[position] != ')') {
				throw invalid_argument("括號不完整");
			}
			++position;
			return result;
		}

		size_t numberStart = position;
		bool hasDecimalPoint = false;
		while (position < expression.size()) {
			char current = expression[position];
			if (isdigit(static_cast<unsigned char>(current))) {
				++position;
			} else if (current == '.' && !hasDecimalPoint) {
				hasDecimalPoint = true;
				++position;
			} else {
				break;
			}
		}

		if (numberStart == position) {
			throw invalid_argument("算式格式錯誤");
		}
		return stod(expression.substr(numberStart, position - numberStart));
	}
};

int main() {
	cout << "簡易計算機：輸入算式計算，輸入 quit 或 exit 結束。" << endl;

	string expression;
	while (true) {
		cout << "> ";
		if (!getline(cin, expression)) {
			break;
		}

		if (expression == "quit" || expression == "exit") {
			cout << "計算機已結束。" << endl;
			break;
		}
		if (expression.empty()) {
			continue;
		}

		try {
			cout << "= " << Calculator(expression).calculate() << endl;
		} catch (const exception& error) {
			cout << "錯誤：" << error.what() << endl;
		}
	}

	return 0;
}