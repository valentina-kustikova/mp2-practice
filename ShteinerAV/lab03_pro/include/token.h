#pragma once
#include <string>
#include <stdexcept>


enum TypeToken {
    CONST,
    OPERATION,
    VARIABLE,
    OPENBR,
    CLOSEBR,
};

struct Token {
    TypeToken type;
    std::string token;

    Token() {}
    Token(TypeToken _type, std::string _token) : type(_type), token(_token) {}

    virtual double GetValue() const = 0;
    virtual ~Token() = default;
};

struct OperationToken : Token {
    OperationToken(TypeToken _type, char _token) : Token(_type, std::string(1, _token)) {}
    OperationToken(TypeToken _type, std::string _token) : Token(_type, _token) {}

    double GetValue() const override {
        throw std::logic_error("OperationToken does not have a numeric value");
    }
};

struct VariableToken : Token {
    double value;

    VariableToken(TypeToken _type, std::string _token) : Token(_type, _token) {}
    VariableToken(TypeToken _type, std::string _token, double _val) : Token(_type, _token), value(_val) {}

    double GetValue() const override {
        return value;
    }
};

struct ConstToken : Token {
    double value;
    ConstToken(TypeToken _type, std::string _token, double _val) : Token(_type, _token), value(_val) {}

    double GetValue() const override {
        return value;
    }
};

struct BRToken : Token {
    BRToken(TypeToken _type, char _token) : Token(_type, std::string(1, _token)) {}

    double GetValue() const override {
        throw std::logic_error("BRToken does not have a numeric value");
    }
};