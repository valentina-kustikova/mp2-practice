#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__

#include <string>
#include <vector>
#include <utility>
#include "stack.h"
#include "token.h"

class ArithmeticExpression {
private:
    std::vector<Token*> expr_tokens;
    std::vector<Token*> rpn;

    void buildTokens(const std::string& exp);
    void scanIdentifier(const std::string& exp, size_t& pos);
    void scanNumber(const std::string& exp, size_t& pos);
    bool isAlpha(char c) const;
    bool isNumeric(char c) const;
    bool waitingForOperand() const;

    void verify() const;
    void verifyOperand(bool& state, Token* tkn) const;
    void verifyOperator(bool& state, Token* tkn) const;

    void buildRPN();
    void processBinaryOp(Stack<Token*>& ops, Stack<Token*>& out, Token* tkn) const;
    void processCloseBracket(Stack<Token*>& ops, Stack<Token*>& out) const;

    double lookupVariable(const std::vector<std::pair<std::string, double>>& vars, Token* tkn) const;
    double applyUnary(Stack<double>& vals, Operation* op) const;
    double applyBinary(Stack<double>& vals, Operation* op) const;

    std::vector<std::string> collectVariables() const;

public:
    ArithmeticExpression(const std::string& exp);
    ArithmeticExpression(const ArithmeticExpression& other);
    const ArithmeticExpression& operator=(const ArithmeticExpression& other);
    ~ArithmeticExpression();

    std::string toPostfixString() const;
    double evaluate(const std::vector<std::pair<std::string, double>>& vars) const;
    std::vector<std::pair<std::string, double>> promptForValues() const;
};

#endif