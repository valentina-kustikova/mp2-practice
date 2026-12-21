#include "postfix_form.h"
#include "stack.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

bool TPostfixExpression::valid_operand(char c, const string& buffer) const {
    unsigned char uc = static_cast<unsigned char>(c);
    if (buffer.empty()) {
        return isalpha(uc) != 0 || isdigit(uc) != 0;
    }
    if (isalpha(static_cast<unsigned char>(buffer[0]))) {
        return isalnum(uc) != 0 || c == '_';
    }
    if (isdigit(static_cast<unsigned char>(buffer[0]))) {
        return isdigit(uc) != 0 || (c == '.' && buffer.find('.') == string::npos);
    }
    return false;
}

int TPostfixExpression::GetPriority(const Token* op) const {
    if (op->token == "u-") return 4;
    switch (op->token[0]) {
    case '*':
    case '/': return 3;
    case '+':
    case '-': return 2;
    case ')': return 1;
    default: return 0;
    }
}

double TPostfixExpression::ReadValue(const string& name) const {
    while (true) {
        cout << "Enter value for " << name << endl;
        string line;
        if (!getline(cin, line))
            throw runtime_error("Error: cannot read input");

        istringstream iss(line);
        double v;
        char extra;
        if ((iss >> v) && !(iss >> extra))
            return v;

        cout << "Enter correct value\n";
    }
}

void TPostfixExpression::Tokenizer(const std::string& expr) {
    std::vector<Token*> res;

    std::string operand_buf = "";
    bool unar_minus = false;

    for (int i = 0; i < (int)expr.size(); i++) {
        char c = expr[i];

        if (operand_buf.empty() && c == '-') {
            int j = i - 1;
            while (j >= 0 && expr[j] == ' ') j--;

            if (j < 0 || expr[j] == '(') {
                unar_minus = true;
                continue;
            }
        }

        if (valid_operand(c, operand_buf)) {
            operand_buf += c;
        }
        else {
            if (!operand_buf.empty()) {
                if (isdigit(operand_buf[0])) {
                    if (unar_minus) operand_buf = "-" + operand_buf;
                    res.push_back(new ConstToken(CONST, operand_buf, std::stod(operand_buf)));
                }
                else {
                    if (unar_minus) res.push_back(new OperationToken(OPERATION, "u-"));
                    res.push_back(new VariableToken(VARIABLE, operand_buf));
                }
                operand_buf.clear();
                unar_minus = false;
            }

            if (c == ' ') continue;
            else if (c == '(') {
                if (unar_minus) {
                    res.push_back(new OperationToken(OPERATION, "u-"));
                    unar_minus = false;
                }
                res.push_back(new BRToken(OPENBR, c));
            }
            else if (c == ')') res.push_back(new BRToken(CLOSEBR, c));
            else if (c == '+' || c == '-' || c == '*' || c == '/') {
                res.push_back(new OperationToken(OPERATION, c));
            }
            else {
                throw std::runtime_error("Unknown symbol");
            }
        }
    }

    if (!operand_buf.empty()) {
        if (isdigit(operand_buf[0])) {
            if (unar_minus) operand_buf = "-" + operand_buf;
            res.push_back(new ConstToken(CONST, operand_buf, std::stod(operand_buf)));
        }
        else {
            if (unar_minus) res.push_back(new OperationToken(OPERATION, "u-"));
            res.push_back(new VariableToken(VARIABLE, operand_buf));
        }
    }

    this->tokens = res;
}

TPostfixExpression::TPostfixExpression(const string& expr) : infixExpr(expr) {
    Tokenizer(infixExpr);

    TStack<Token*> TStack1(static_cast<int>(tokens.size()) + 1);
    TStack<Token*> TStack2(static_cast<int>(tokens.size()) + 1);
    int balance = 0;

    for (Token* t : tokens) {
        if (t->kind == VARIABLE || t->kind == CONST) {
            TStack1.push(t);
        }
        else if (t->kind == OPENBR) {
            TStack2.push(t);
            balance++;
        }
        else if (t->kind == CLOSEBR) {
            if (--balance < 0) throw runtime_error("Error with ()");
            while (!TStack2.isEmpty() && TStack2.Top()->kind != OPENBR) {
                TStack1.push(TStack2.Top());
                TStack2.pop();
            }
            if (TStack2.isEmpty()) throw runtime_error("Error with ()");
            TStack2.pop();
        }
        else if (t->kind == OPERATION) {
            while (!TStack2.isEmpty() && TStack2.Top()->kind != OPENBR &&
                t->token != "u-" && GetPriority(TStack2.Top()) >= GetPriority(t)) {
                TStack1.push(TStack2.Top());
                TStack2.pop();
            }
            TStack2.push(t);
        }
    }

    if (balance != 0) throw runtime_error("Error with ()");

    while (!TStack2.isEmpty()) {
        TStack1.push(TStack2.Top());
        TStack2.pop();
    }

    postfixExpr.clear();
    vector<string> rev;
    rev.reserve(tokens.size());
    while (!TStack1.isEmpty()) {
        rev.push_back(TStack1.Top()->token);
        TStack1.pop();
    }
    for (size_t i = rev.size(); i > 0; --i) {
        if (!postfixExpr.empty()) postfixExpr += ' ';
        postfixExpr += rev[i - 1];
    }
}

TPostfixExpression::~TPostfixExpression() {
    for (Token* t : tokens) delete t;
    tokens.clear();
}

void TPostfixExpression::SetOperandValue(vector<Token*>& operands) const {
    operands.reserve(operands.size() + tokens.size());
    for (Token* t : tokens) {
        if (t->kind != VARIABLE && t->kind != CONST) continue;

        bool isDuplicate = false;
        for (Token* p : operands) {
            if (p && p->kind == t->kind && p->token == t->token) {
                isDuplicate = true;
                break;
            }
        }
        if (isDuplicate) continue;

        if (t->kind == VARIABLE) {
            double val = ReadValue(t->token);
            operands.push_back(new VariableToken(VARIABLE, t->token, val));
        }
        else {
            operands.push_back(new ConstToken(CONST, t->token, t->GetValue()));
        }
    }
}

double TPostfixExpression::Calculate(const vector<Token*>& operands) const {
    if (postfixExpr.empty()) throw runtime_error("Error: empty string");

    TStack<double> st(static_cast<int>(postfixExpr.size()) + 1);
    istringstream iss(postfixExpr);
    string tok;

    while (iss >> tok) {
        if (tok == "u-") {
            if (st.isEmpty()) throw runtime_error("Error: missing operand");
            double b = st.Top();
            st.pop();
            st.push(-b);
        }
        else if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
            if (st.isEmpty()) throw runtime_error("Error: missing operand");
            double b = st.Top();
            st.pop();
            if (st.isEmpty()) throw runtime_error("Error: missing operand");
            double a = st.Top();
            st.pop();

            switch (tok[0]) {
            case '+': st.push(a + b); break;
            case '-': st.push(a - b); break;
            case '*': st.push(a * b); break;
            case '/':
                if (b == 0.0) throw runtime_error("Error: cannot divide by zero");
                st.push(a / b);
                break;
            }
        }
        else {
            bool found = false;
            for (Token* p : operands) {
                if (p && (p->kind == VARIABLE || p->kind == CONST) && p->token == tok) {
                    st.push(p->GetValue());
                    found = true;
                    break;
                }
            }
            if (!found) {
                char* endPtr = nullptr;
                double num = strtod(tok.c_str(), &endPtr);
                if (endPtr != tok.c_str() && *endPtr == '\0') {
                    st.push(num);
                    found = true;
                }
            }
            if (!found)
                throw runtime_error("Error: operand " + tok + " has no value");
        }
    }

    if (st.isEmpty()) throw runtime_error("Error: empty result");
    double result = st.Top();
    st.pop();
    if (!st.isEmpty()) throw runtime_error("Error: extra operands");
    return result;
}