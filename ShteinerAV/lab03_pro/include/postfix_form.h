#pragma once
#include "token.h"
#include <iostream>
#include <string>
#include <vector>
#include <utility>


class TPostfixExpression {
private:
    std::string infixExpr;
    std::string postfixExpr;
    std::vector<Token*> tokens;

    int GetPriority(const Token* token) const; 
    double ReadValue(const std::string&) const;
    void Tokenizer(const std::string & expr);
    bool valid_operand(char c, const std::string& buffer) const;

public:
    TPostfixExpression(const std::string&);
    ~TPostfixExpression();
    std::string GetPostfix() const { return postfixExpr; }
    const std::vector<Token*>& GetTokens() const { return tokens; }
    void SetOperandValue(std::vector<Token*>&) const;
    double Calculate(const std::vector<Token*>&) const;
};