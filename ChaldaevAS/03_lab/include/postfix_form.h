
#include <vector>
#include <iostream>
#include "stack.h"

using namespace std;

class TPostfixExpression {
private:
    string infixExpr;
    string postfixExpr;

    int getPriority(char op) const {
        switch (op)
        {
        case '(':
            return 0;
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            throw invalid_argument("Unknown operator");
        }
    }

    double readValue(char name) const {
        double value;
        cout << "Enter " << name << ": ";

        if (!(cin >> value))
            throw invalid_argument("Invalid operand value");

        return value;
    }

public:
    TPostfixExpression(const string& expr) {
        infixExpr = expr;

        TStack<char> operators(expr.size() + 1);

        for (char c : expr) {
            if (c == ' ') continue;
            else if ((c >= 'A' && c <= 'Z') ||
                (c >= 'a' && c <= 'z')) {
                postfixExpr += c;
            }

            else if (c == '(') {
                operators.push(c);
            }

            else if (c == ')') {
                while (!operators.isEmpty() && operators.top() != '(') {
                    postfixExpr += operators.top();
                    operators.pop();
                }

                if (operators.isEmpty())
                    throw invalid_argument("Invalid brackets");

                operators.pop();
            }

            else if (c == '+' || c == '-' || c == '*' || c == '/') {
                while (!operators.isEmpty() &&
                    getPriority(operators.top()) >= getPriority(c)) {
                    postfixExpr += operators.top();
                    operators.pop();
                }

                operators.push(c);
            }

            else {
                throw invalid_argument("Invalid symbol");
            }
        }

        while (!operators.isEmpty()) {
            if (operators.top() == '(')
                throw invalid_argument("Invalid brackets");

            postfixExpr += operators.top();
            operators.pop();
        }
    }

    string getPostfix() const {
        return postfixExpr;
    }

    void setOperandValue(vector<pair<char, double>>& operands) const {
        for (char c : postfixExpr) {
            if (c >= 'A' && c <= 'z') {

                bool is_found = false;

                for (const pair<char, double>& operand : operands) {
                    if (operand.first == c) {
                        is_found = true;
                        break;
                    }
                }

                if (!is_found) {
                    operands.push_back({ c, readValue(c) });
                }
            }
        }
    }

    double Calculate(const vector<pair<char, double>>& operands) const {
        if (postfixExpr.empty())
            throw invalid_argument("Empty expression");

        TStack<double> values(postfixExpr.size());

        for (char c : postfixExpr) {
            if (c >= 'A' && c <= 'z') {

                bool is_found = false;

                for (const pair<char, double>& operand : operands) {
                    if (operand.first == c) {
                        values.push(operand.second);
                        is_found = true;
                        break;
                    }
                }

                if (!is_found)
                    throw invalid_argument("Operand not found");
            }

            else {
                if (values.size() < 2)
                    throw invalid_argument("Invalid expression");

                double b = values.top();
                values.pop();

                double a = values.top();
                values.pop();

                switch (c)
                {
                case '+':
                    values.push(a + b);
                    break;
                case '-':
                    values.push(a - b);
                    break;
                case '*':
                    values.push(a * b);
                    break;
                case '/':
                    if (b == 0)
                        throw invalid_argument("Division by zero");

                    values.push(a / b);
                    break;
                default:
                    throw invalid_argument("Unknown operator");
                }
            }
        }

        if (values.size() != 1)
            throw invalid_argument("Invalid expression");

        return values.top();
    }
};