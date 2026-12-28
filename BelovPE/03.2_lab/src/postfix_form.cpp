#include "postfix_form.h"
#include <iostream>

ArithmeticExpression::ArithmeticExpression(const std::string& exp) {
    try {
        buildTokens(exp);
        verify();
        buildRPN();
    }
    catch (...) {
        for (Token* tkn : expr_tokens) delete tkn;
        expr_tokens.clear();
        throw;
    }
}

ArithmeticExpression::ArithmeticExpression(const ArithmeticExpression& other) {
    try {
        for (Token* tkn : other.expr_tokens) {
            expr_tokens.push_back(tkn->clone());
        }
        buildRPN();
    }
    catch (...) {
        for (Token* tkn : expr_tokens) delete tkn;
        expr_tokens.clear();
        throw;
    }
}

const ArithmeticExpression& ArithmeticExpression::operator=(const ArithmeticExpression& other) {
    if (this != &other) {
        ArithmeticExpression tmp(other);
        expr_tokens.swap(tmp.expr_tokens);
        rpn.swap(tmp.rpn);
    }
    return *this;
}

ArithmeticExpression::~ArithmeticExpression() {
    for (Token* tkn : expr_tokens) delete tkn;
}

bool ArithmeticExpression::isAlpha(char c) const {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_';
}

bool ArithmeticExpression::isNumeric(char c) const {
    return (c >= '0' && c <= '9');
}

bool ArithmeticExpression::waitingForOperand() const {
    if (expr_tokens.empty()) return true;
    Token* last = expr_tokens.back();
    if (last->type() == Token_type::Operation) return true;
    return last->str() == "(";
}

void ArithmeticExpression::scanIdentifier(const std::string& exp, size_t& pos) {
    size_t start = pos;
    while (pos < exp.length() && (isAlpha(exp[pos]) || isNumeric(exp[pos]))) {
        pos++;
    }
    std::string name = exp.substr(start, pos - start);
    expr_tokens.push_back(new Operand(name));
}

void ArithmeticExpression::scanNumber(const std::string& exp, size_t& pos) {
    size_t start = pos;
    bool hasDot = false;
    while (pos < exp.length() && (isNumeric(exp[pos]) || (exp[pos] == '.' && !hasDot))) {
        if (exp[pos] == '.') hasDot = true;
        pos++;
    }
    std::string numStr = exp.substr(start, pos - start);
    if (numStr.back() == '.') {
        throw std::string("Number cannot end with '.'");
    }
    expr_tokens.push_back(new Number(numStr));
}

void ArithmeticExpression::buildTokens(const std::string& exp) {
    size_t i = 0;
    while (i < exp.length()) {
        char c = exp[i];
        if (isAlpha(c)) {
            scanIdentifier(exp, i);
            continue;
        }
        if (isNumeric(c)) {
            scanNumber(exp, i);
            continue;
        }
        switch (c) {
        case '+':
            if (waitingForOperand())
                expr_tokens.push_back(new Unary_Plus());
            else
                expr_tokens.push_back(new Plus());
            break;
        case '-':
            if (waitingForOperand())
                expr_tokens.push_back(new Unary_Minus());
            else
                expr_tokens.push_back(new Minus());
            break;
        case '*':
            expr_tokens.push_back(new Mult());
            break;
        case '/':
            expr_tokens.push_back(new Div());
            break;
        case '(':
            expr_tokens.push_back(new L_Bracket());
            break;
        case ')':
            expr_tokens.push_back(new R_Bracket());
            break;
        case ' ':
            break;
        default:
            throw std::string("Unexpected symbol: ") + c;
        }
        i++;
    }
}

void ArithmeticExpression::verifyOperand(bool& state, Token* tkn) const {
    if (tkn->type() == Token_type::Operand || tkn->type() == Token_type::Num) {
        state = false;
        return;
    }
    if (tkn->str() == ")") {
        throw std::string("Operation or ')' when operand expected");
    }
    if (tkn->type() == Token_type::Operation && !static_cast<Operation*>(tkn)->is_unary()) {
        throw std::string("Binary operation when operand expected");
    }
}

void ArithmeticExpression::verifyOperator(bool& state, Token* tkn) const {
    if (tkn->type() == Token_type::Operation) {
        state = true;
        return;
    }
    if (tkn->str() != ")") {
        throw std::string("Operand or '(' when operation expected");
    }
}

void ArithmeticExpression::verify() const {
    if (expr_tokens.empty()) {
        throw std::string("Expression is empty");
    }

    int balance = 0;
    bool expectOperand = true;

    for (Token* tkn : expr_tokens) {
        if (tkn->str() == "(") balance++;
        else if (tkn->str() == ")") balance--;

        if (balance < 0) {
            throw std::string("Wrong bracket order");
        }

        if (expectOperand) {
            verifyOperand(expectOperand, tkn);
        }
        else {
            verifyOperator(expectOperand, tkn);
        }
    }

    if (balance != 0) {
        throw std::string("Wrong bracket order");
    }
    if (expectOperand) {
        throw std::string("Expression ends with operation");
    }
}

void ArithmeticExpression::processBinaryOp(Stack<Token*>& ops, Stack<Token*>& out, Token* tkn) const {
    Operation* current = static_cast<Operation*>(tkn);
    while (!ops.is_empty() && ops.top()->str() != "(") {
        Operation* topOp = static_cast<Operation*>(ops.top());
        if (topOp->priority() >= current->priority()) {
            out.push(ops.top());
            ops.pop();
        }
        else {
            break;
        }
    }
    ops.push(tkn);
}

void ArithmeticExpression::processCloseBracket(Stack<Token*>& ops, Stack<Token*>& out) const {
    while (ops.top()->str() != "(") {
        out.push(ops.top());
        ops.pop();
    }
    ops.pop();
}

void ArithmeticExpression::buildRPN() {
    rpn.clear();
    int sz = static_cast<int>(expr_tokens.size());
    Stack<Token*> out(sz);
    Stack<Token*> ops(sz);

    for (Token* tkn : expr_tokens) {
        if (tkn->type() == Token_type::Operand || tkn->type() == Token_type::Num) {
            out.push(tkn);
        }
        else if (tkn->str() == "(") {
            ops.push(tkn);
        }
        else if (tkn->str() == ")") {
            processCloseBracket(ops, out);
        }
        else if (static_cast<Operation*>(tkn)->is_unary()) {
            ops.push(tkn);
        }
        else {
            processBinaryOp(ops, out, tkn);
        }
    }

    while (!ops.is_empty()) {
        out.push(ops.top());
        ops.pop();
    }

    while (!out.is_empty()) {
        rpn.insert(rpn.begin(), out.top());
        out.pop();
    }
}

double ArithmeticExpression::lookupVariable(
    const std::vector<std::pair<std::string, double>>& vars, Token* tkn) const {
    std::string name = tkn->str();
    for (const auto& p : vars) {
        if (p.first == name) {
            return p.second;
        }
    }
    throw std::string("No value for variable: ") + name;
}

double ArithmeticExpression::applyUnary(Stack<double>& vals, Operation* op) const {
    double a = vals.top();
    vals.pop();
    return op->calc(a, 0.0);
}

double ArithmeticExpression::applyBinary(Stack<double>& vals, Operation* op) const {
    double b = vals.top();
    vals.pop();
    double a = vals.top();
    vals.pop();
    return op->calc(a, b);
}

double ArithmeticExpression::evaluate(
    const std::vector<std::pair<std::string, double>>& vars) const {
    int sz = static_cast<int>(rpn.size());
    Stack<double> vals(sz);

    for (Token* tkn : rpn) {
        switch (tkn->type()) {
        case Token_type::Operand:
            vals.push(lookupVariable(vars, tkn));
            break;
        case Token_type::Num:
            vals.push(static_cast<Number*>(tkn)->value());
            break;
        default: {
            Operation* op = static_cast<Operation*>(tkn);
            if (op->is_unary()) {
                vals.push(applyUnary(vals, op));
            }
            else {
                vals.push(applyBinary(vals, op));
            }
            break;
        }
        }
    }
    return vals.top();
}

std::vector<std::string> ArithmeticExpression::collectVariables() const {
    std::vector<std::string> unique;
    for (Token* tkn : expr_tokens) {
        if (tkn->type() == Token_type::Operand) {
            bool found = false;
            for (const std::string& name : unique) {
                if (tkn->str() == name) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                unique.push_back(tkn->str());
            }
        }
    }
    return unique;
}

std::string ArithmeticExpression::toPostfixString() const {
    std::string result;
    for (Token* tkn : rpn) {
        if (!result.empty()) result += ' ';
        result += tkn->str();
    }
    return result;
}

std::vector<std::pair<std::string, double>> ArithmeticExpression::promptForValues() const {
    std::vector<std::string> names = collectVariables();
    std::vector<std::pair<std::string, double>> vars;

    if (!names.empty()) {
        std::cout << "Enter variable values:" << std::endl;
        for (const std::string& name : names) {
            double val;
            std::cout << name << " = ";
            if (!(std::cin >> val)) {
                throw std::string("Invalid value");
            }
            vars.push_back(std::make_pair(name, val));
        }
    }
    return vars;
}