#pragma once
#include "token.h"
#include <string>
#include <vector>

class TPostfixExpression {
private:
    std::string infixExpr;
    std::string postfixExpr;
    std::vector<Token*> tokens;

    int GetPriority(const Token* op) const;
    double ReadValue(const std::string& name) const;
    void Tokenizer(const std::string& expr);
    bool valid_operand(char c, const std::string& buffer) const;

public:
    explicit TPostfixExpression(const std::string& expr);
    ~TPostfixExpression();

    std::string GetPostfix() const { return postfixExpr; }
    const std::vector<Token*>& GetTokens() const { return tokens; }
    void SetOperandValue(std::vector<Token*>& operands) const;
    double Calculate(const std::vector<Token*>& operands) const;
};