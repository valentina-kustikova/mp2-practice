#pragma once
#include <stdexcept>
#include <string>

enum TypeToken {
    CONST,
    OPERATION,
    VARIABLE,
    OPENBR,
    CLOSEBR,
};

struct Token {
    TypeToken kind;
    std::string token;

    Token() : kind(VARIABLE) {}
    Token(TypeToken k, std::string s) : kind(k), token(std::move(s)) {}

    virtual ~Token() = default;
    virtual double GetValue() const = 0;
};

struct OperationToken : Token {
    OperationToken(TypeToken k, char ch) : Token(k, std::string(1, ch)) {}
    OperationToken(TypeToken k, std::string s) : Token(k, std::move(s)) {}

    double GetValue() const override {
        throw std::logic_error("OperationToken has no numeric value");
    }
};

struct VariableToken : Token {
    double val = 0.0;
    bool initialized = false;

    VariableToken(TypeToken k, std::string s) : Token(k, std::move(s)) {}
    VariableToken(TypeToken k, std::string s, double v)
        : Token(k, std::move(s)), val(v), initialized(true) {
    }

    double GetValue() const override {
        if (!initialized) throw std::logic_error("VariableToken is not initialized");
        return val;
    }
};

struct ConstToken : Token {
    double val;

    ConstToken(TypeToken k, std::string s, double v) : Token(k, std::move(s)), val(v) {}

    double GetValue() const override { return val; }
};

struct BRToken : Token {
    BRToken(TypeToken k, char ch) : Token(k, std::string(1, ch)) {}

    double GetValue() const override {
        throw std::logic_error("BRToken has no numeric value");
    }
};
