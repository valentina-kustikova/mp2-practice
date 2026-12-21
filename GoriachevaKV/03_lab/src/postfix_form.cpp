#include <vector>
#include <array>

#include "stack.h"
#include "postfix_form.h"


const int MAX_CHAR = 128;

ArithmeticExpression::ArithmeticExpression(const std::string& expr) : infix(expr) {
	postfix = buildPostfix();
}

int ArithmeticExpression::getPriority(char op) const {
	switch (op) {
	case '*': return 3;
	case '/': return 3;
	case '+': return 2;
	case '-': return 2;
	case '(': return 1;
	default: throw std::exception();
	}
}

bool ArithmeticExpression::isVariable(char op) const {
	return (op >= 'A' && op <= 'Z') || (op >= 'a' && op <= 'z');
}

bool ArithmeticExpression::isOperator(char op) const {
	return op == '+' || op == '-' || op == '*' || op == '/';
}

std::string ArithmeticExpression::buildPostfix() {
	TStack<char> stackOperators(infix.length());
	std::string result;

	for (char op : infix) {
		if (isVariable(op)) {
			result += op;
		}
		else if (op == '(') {
			stackOperators.push(op);
		}
		else if (op == ')') {
			while (stackOperators.top() != '(') {
				result += stackOperators.top();
				stackOperators.pop();
			}
			stackOperators.pop();
		}
		else if (op == '+' || op == '-' || op == '*' || op == '/') {
			while (!stackOperators.IsEmpty() && stackOperators.top() != '(' &&
				getPriority(stackOperators.top()) >= getPriority(op)) {
				result += stackOperators.top();
				stackOperators.pop();
			}
			stackOperators.push(op);
		}
		else throw std::exception();
	}
	while (!stackOperators.IsEmpty()) {
		result += stackOperators.top();
		stackOperators.pop();
	}
	return result;
}

std::vector<char> ArithmeticExpression::getOperands() const {
	std::vector<char> result;
	std::array<bool, MAX_CHAR> seen{};
	for (char op : infix) {
		if (isVariable(op) && !seen[op]) {
			seen[op] = true;
			result.push_back(op);
		}
	}
	return result;
}

double ArithmeticExpression::Calculate(const std::vector<std::pair<char, double>>& operands) const {
	if (postfix.empty()) throw std::exception();
	TStack<double> temp(postfix.length());

	for (char ch : postfix) {
		if (isVariable(ch)) {
			double value = 0.0;
			bool found = false;
			for (const std::pair<char, double>& op : operands) {
				if (op.first == ch) {
					value = op.second;
					found = true;
					break;
				}
			}
			if (!found) {
				throw std::exception();
			}
			temp.push(value);
		}
		else if (isOperator(ch)) {
			if (temp.IsEmpty()) {
				throw std::exception();
			}
			double right = temp.top();
			temp.pop();

			if (temp.IsEmpty()) {
				throw std::exception();
			}
			double left = temp.top();
			temp.pop();
			double result = 0.0;
			switch (ch) {
			case '+': result = left + right; break;
			case '-': result = left - right; break;
			case '*': result = left * right; break;
			case '/':
				if (right == 0.0) {
					throw std::exception();
				}
				result = left / right;
				break;
			default:
				throw std::exception();
			}
			temp.push(result);
		}
		else throw std::exception();
	}

	if (temp.IsEmpty()) {
		throw std::exception();
	}

	double result = temp.top();
	temp.pop();

	if (!temp.IsEmpty()) {
		throw std::exception();
	}

	return result;
}