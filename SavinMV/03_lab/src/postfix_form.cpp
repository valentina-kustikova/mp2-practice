#include "postfix_form.h"

#pragma once
#include "stack.h"
#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <stdexcept>

using namespace std;


int TPostfixExpression::GetPriority(char op) const {
    switch (op) {
    case '*': return 3;
    case '/': return 3;
    case '+': return 2;
    case '-': return 2;
    case ')': return 1;
    default:  return 0;
    }
}

double TPostfixExpression::ReadValue(char name) const {
    while (true) {
        cout << "Enter value for operand " << name << ": ";
        std::string line;
        getline(std::cin, line);
        istringstream iss(line);
        double val;
        char extra;
        if ((iss >> val) && !(iss >> extra)) {
            return val;
        }
        cout << "\nERR.enter valid value\n";
    }
}

TPostfixExpression::TPostfixExpression(const string& expr) : infixExpr(expr) {
    TStack<char> TStack1(expr.size() + 1);
    TStack<char> TStack2(expr.size() + 1);
    int balance = 0;
    char prev = 0;
    for (char c : expr) {
        if (c == ' ') {
            continue;
        }

        if ((prev == '+' || prev == '-' || prev == '*' || prev == '/' || prev == '(') && c == ')') {
            throw std::runtime_error("ERR: invalid operator before ')'");
        }
        if ((prev == '+' || prev == '-' || prev == '*' || prev == '/') &&
            (c == '+' || c == '-' || c == '*' || c == '/')) {
            throw std::runtime_error("ERR: two operators in a row");
        }

        if (prev >= 'A' && prev <= 'Z' && c >= 'A' && c <= 'Z') {
            throw std::runtime_error("ERR: two operands in a row");
        }

        else if (c >= 'A' && c <= 'Z') {
            TStack1.push(c);
        }
        else if (c == '(') {
            TStack2.push(c);
            balance++;
        }
        else if (c == ')') {
            balance--;
            if (balance < 0) {
                throw std::runtime_error("ERR: extra ')'");
            }
            while (!TStack2.isEmpty() && TStack2.Top() != '(') {
                TStack1.push(TStack2.Top());
                TStack2.pop();
            }
            TStack2.pop();
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            while (!TStack2.isEmpty() && TStack2.Top() != '(' &&
                GetPriority(TStack2.Top()) >= GetPriority(c)) {
                TStack1.push(TStack2.Top());
                TStack2.pop();
            }
            TStack2.push(c);
        }
        else {
            throw std::runtime_error("ERR: invalid symbol");
        }
        prev = c;
    }

    if (balance != 0) {
        throw std::runtime_error("ERR: unequal number skobok ()");
    }

    while (!TStack2.isEmpty()) {
        TStack1.push(TStack2.Top());
        TStack2.pop();
    }

    while (!TStack1.isEmpty()) {
        postfixExpr = TStack1.Top() + postfixExpr;
        TStack1.pop();
    }
    //
    if (expr.empty()) {
        throw std::runtime_error("ERR: empty expression");
    }
    if (expr.front() == '+' || expr.front() == '-' || expr.front() == '*' || expr.front() == '/') {
        throw std::runtime_error("ERR: leading operator");
    }
    if (expr.back() == '+' || expr.back() == '-' || expr.back() == '*' || expr.back() == '/') {
        throw std::runtime_error("ERR: trailing operator");
    }
}

string TPostfixExpression::GetPostfix() const {
    return postfixExpr;
}

void TPostfixExpression::SetOperandValue(std::vector<std::pair<char, double>>& operands) const {
    for (char c : postfixExpr) {
        if (c >= 'A' && c <= 'Z') {
            bool flag_duplicate = false;
            for (const std::pair<char, double>& operand : operands) {
                if (operand.first == c) {
                    flag_duplicate = true;
                    break;
                }
            }
            if (flag_duplicate) {
                continue;
            }
            double val = ReadValue(c);
            operands.push_back({ c, val });
        }
    }
}

double TPostfixExpression::Calculate(const std::vector<std::pair<char, double>>& operands) const {
    if (postfixExpr.empty()) {
        throw std::runtime_error("ERR: expression empty");
    }

    TStack<double> st(postfixExpr.size() + 1);

    for (char c : postfixExpr) {
        if (c >= 'A' && c <= 'Z') {
            double val = 0.0;
            bool found = false;
            for (const std::pair<char, double>& p : operands) {
                if (p.first == c) {
                    val = p.second;
                    found = true;
                    break;
                }
            }
            if (!found) {
                throw std::runtime_error("ERR: operand no has value");
            }
            st.push(val);
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (st.isEmpty()) throw std::runtime_error("ERR: not enough operands");
            double b = st.Top(); st.pop();
            if (st.isEmpty()) throw std::runtime_error("ERR: not enough operands");
            double a = st.Top(); st.pop();

            double res = 0.0;
            switch (c) {
            case '+': res = a + b; break;
            case '-': res = a - b; break;
            case '*': res = a * b; break;
            case '/':
                if (b == 0.0) {
                    throw std::runtime_error("ERR: / 0");
                }
                res = a / b;
                break;
            }
            st.push(res);
        }
    }

    if (st.isEmpty()) {
        throw std::runtime_error("Calculation error");
    }

    double result = st.Top();
    st.pop();

    if (!st.isEmpty()) {
        throw std::runtime_error("ERR: extra numbers remain in stack");
    }

    return result;
}
