#ifndef __TOKEN_H__
#define __TOKEN_H__

#include <string>
#include <iostream>
#include <ostream>

enum class Token_type {
    Operand,
    Operation,
    Bracket,
    Num
};

struct Token {
    const Token_type kind;

    Token_type type() const {
        return kind;
    }

    virtual std::string str() const = 0;
    virtual Token* clone() const = 0;
    virtual ~Token() = default;

    friend std::ostream& operator<<(std::ostream& os, const Token& tkn) {
        os << tkn.str();
        return os;
    }

protected:
    Token(Token_type t) : kind(t) {}
};

struct Number : Token {
    const double val;
    const std::string repr;

    Number(const std::string& n)
        : Token(Token_type::Num),
        val(stod(n)),
        repr(n) {
    }

    double value() const {
        return val;
    }

    std::string str() const override {
        return repr;
    }

    Token* clone() const override {
        return new Number(*this);
    }
};

struct Operand : Token {
    const std::string ident;

    Operand(const std::string& n)
        : Token(Token_type::Operand), ident(n) {
    }

    std::string str() const override {
        return ident;
    }

    Token* clone() const override {
        return new Operand(*this);
    }
};

struct Operation : Token {
    const int prio;
    const char symbol;

    int priority() const {
        return prio;
    }

    std::string str() const override {
        return std::string(1, symbol);
    }

    virtual bool is_unary() const {
        return false;
    }

    virtual double calc(double a, double b) const = 0;

protected:
    Operation(char s, int p)
        : Token(Token_type::Operation),
        prio(p),
        symbol(s) {
    }
};

struct Unary_Minus : Operation {
    Unary_Minus() : Operation('-', 4) {}

    bool is_unary() const override {
        return true;
    }

    std::string str() const override {
        return "u-";
    }

    double calc(double a, double b = 0.0) const override {
        return -a;
    }

    Token* clone() const override {
        return new Unary_Minus(*this);
    }
};

struct Unary_Plus : Operation {
    Unary_Plus() : Operation('+', 4) {}

    bool is_unary() const override {
        return true;
    }

    std::string str() const override {
        return "u+";
    }

    double calc(double a, double b = 0.0) const override {
        return a;
    }

    Token* clone() const override {
        return new Unary_Plus(*this);
    }
};

struct Plus : Operation {
    Plus() : Operation('+', 2) {}

    double calc(double a, double b) const override {
        return a + b;
    }

    Token* clone() const override {
        return new Plus(*this);
    }
};

struct Minus : Operation {
    Minus() : Operation('-', 2) {}

    double calc(double a, double b) const override {
        return a - b;
    }

    Token* clone() const override {
        return new Minus(*this);
    }
};

struct Mult : Operation {
    Mult() : Operation('*', 3) {}

    double calc(double a, double b) const override {
        return a * b;
    }

    Token* clone() const override {
        return new Mult(*this);
    }
};

struct Div : Operation {
    Div() : Operation('/', 3) {}

    double calc(double a, double b) const override {
        if (b == 0) throw std::string("Division by zero");
        return a / b;
    }

    Token* clone() const override {
        return new Div(*this);
    }
};

struct L_Bracket : Token {
    L_Bracket() : Token(Token_type::Bracket) {}

    std::string str() const override {
        return "(";
    }

    Token* clone() const override {
        return new L_Bracket(*this);
    }
};

struct R_Bracket : Token {
    R_Bracket() : Token(Token_type::Bracket) {}

    std::string str() const override {
        return ")";
    }

    Token* clone() const override {
        return new R_Bracket(*this);
    }
};

#endif