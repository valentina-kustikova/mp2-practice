#ifndef POSTFIX_FORM_H
#define POSTFIX_FORM_H

#include <string>
#include <vector>


class ArithmeticExpression {
private:
	std::string infix;
	std::string postfix;
	int getPriority(char op) const;
	bool isVariable(char op) const;
	bool isOperator(char op) const;
	std::string buildPostfix();
public:
	ArithmeticExpression(const std::string& expr);
	std::string getInfix() const { return infix; }
	std::string getPostfix() const { return postfix; }
	std::vector<char> getOperands() const;
	double Calculate(const std::vector<std::pair<char, double>>& operands) const;
};
#endif