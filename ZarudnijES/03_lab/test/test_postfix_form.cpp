#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>

namespace {
    void FreeTokens(std::vector<Token*>& ops) {
        for (Token* t : ops) {
            delete t;
        }
        ops.clear();
    }
}

// --- 1. Конструирование и валидация ---

TEST(TPostfixExpression, creates_from_uppercase_vars) {
    ASSERT_NO_THROW(TPostfixExpression e("A+B"));
}

TEST(TPostfixExpression, creates_from_lowercase_vars) {
    ASSERT_NO_THROW(TPostfixExpression e("a+b"));
}

TEST(TPostfixExpression, creates_from_digit_suffixed_vars) {
    ASSERT_NO_THROW(TPostfixExpression e("x1+x2"));
}

TEST(TPostfixExpression, creates_identifiers1) {
    ASSERT_NO_THROW(TPostfixExpression e("oPErand_1+OpeRAND_2"));
}

TEST(TPostfixExpression, creates_from_negative_decimal_and_int_constants) {
    ASSERT_NO_THROW(TPostfixExpression e("-1.2 + 5"));
}

TEST(TPostfixExpression, creates_from_parenthesized_negative_constant) {
    ASSERT_NO_THROW(TPostfixExpression e("1.02 + (-1.2)"));
}

TEST(TPostfixExpression, creates_from_negative_vars) {
    ASSERT_NO_THROW(TPostfixExpression e("-A + (-B)"));
}

TEST(TPostfixExpression, creates_from_complex_expression1) {
    ASSERT_NO_THROW(TPostfixExpression e("-A / (A + (-B)) * 0.5"));
}

TEST(TPostfixExpression, empty_expression_gives_empty_postfix) {
    TPostfixExpression e("");
    ASSERT_EQ("", e.GetPostfix());
}

TEST(TPostfixExpression, ignores_spaces_between_tokens) {
    TPostfixExpression e("  x1  +   x2 ");
    ASSERT_EQ("x1 x2 +", e.GetPostfix());
}

TEST(TPostfixExpression, throws_on_extra_closing_bracket) {
    ASSERT_THROW(TPostfixExpression e("A+B)"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_missing_closing_bracket) {
    ASSERT_THROW(TPostfixExpression e("A+(B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_only_opening_bracket) {
    ASSERT_THROW(TPostfixExpression e("("), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_only_closing_bracket) {
    ASSERT_THROW(TPostfixExpression e(")"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_invalid_constant_with_two_dots) {
    ASSERT_THROW(TPostfixExpression e("1.7.3"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_symbol1) {
    ASSERT_THROW(TPostfixExpression e("A!B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_symbol2) {
    ASSERT_THROW(TPostfixExpression e("A@B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_symbol3) {
    ASSERT_THROW(TPostfixExpression e("A#B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_symbol4) {
    ASSERT_THROW(TPostfixExpression e("A$B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_symbol5) {
    ASSERT_THROW(TPostfixExpression e("A^B"), std::runtime_error);
}

// --- 2. Перевод в постфиксную форму ---

TEST(TPostfixExpression, postfix_single_variable) {
    TPostfixExpression e("x1");
    ASSERT_EQ("x1", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_single_constant) {
    TPostfixExpression e("10");
    ASSERT_EQ("10", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_single_negative_constant) {
    TPostfixExpression e("-10");
    ASSERT_EQ("-10", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_unary_minus_on_variable) {
    TPostfixExpression e("-A");
    ASSERT_EQ("A u-", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_addition) {
    TPostfixExpression e("x1+x2");
    ASSERT_EQ("x1 x2 +", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_subtraction) {
    TPostfixExpression e("x1-x2");
    ASSERT_EQ("x1 x2 -", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_multiplication) {
    TPostfixExpression e("x1*x2");
    ASSERT_EQ("x1 x2 *", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_division) {
    TPostfixExpression e("x1/x2");
    ASSERT_EQ("x1 x2 /", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_multiplication_after_addition) {
    TPostfixExpression e("x1+x2*x3");
    ASSERT_EQ("x1 x2 x3 * +", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_multiplication_before_addition) {
    TPostfixExpression e("x1*x2+x3");
    ASSERT_EQ("x1 x2 * x3 +", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_parentheses) {
    TPostfixExpression e("(x1+x2)*x3");
    ASSERT_EQ("x1 x2 + x3 *", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_nested_parentheses) {
    TPostfixExpression e("((x1+x2))");
    ASSERT_EQ("x1 x2 +", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_unary_minus_on_variables) {
    TPostfixExpression e("-x1 + (-x2)");
    ASSERT_EQ("x1 u- x2 u- +", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_unary_minus_on_constant_in_sum) {
    TPostfixExpression e("-5 + A");
    ASSERT_EQ("-5 A +", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_parentheses_with_unary_minus) {
    TPostfixExpression e("(-A + B) * C");
    ASSERT_EQ("A u- B + C *", e.GetPostfix());
}

TEST(TPostfixExpression, postfix_expresion1) {
    TPostfixExpression e("-operand1_A / (operand1_A + (-OPERAND2_B)) * 0.5");
    ASSERT_EQ("operand1_A u- operand1_A OPERAND2_B u- + / 0.5 *", e.GetPostfix());
}
// --- 3. Вычисление: переменные ---

TEST(TPostfixExpression, calc_single_variable) {
    TPostfixExpression e("A");
    std::vector<Token*> ops{ new VariableToken(VARIABLE, "A", 10.0) };
    ASSERT_DOUBLE_EQ(10.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_addition) {
    TPostfixExpression e("A+B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 2.0),
    };
    ASSERT_DOUBLE_EQ(3.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_subtraction) {
    TPostfixExpression e("A-B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 2.0),
    };
    ASSERT_DOUBLE_EQ(-1.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_multiplication) {
    TPostfixExpression e("A*B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 2.0),
    };
    ASSERT_DOUBLE_EQ(2.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_division) {
    TPostfixExpression e("A/B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 2.0),
    };
    ASSERT_DOUBLE_EQ(0.5, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_respects_priority) {
    TPostfixExpression e("A+B*C");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 2.0),
        new VariableToken(VARIABLE, "C", 3.0),
    };
    ASSERT_DOUBLE_EQ(7.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_respects_parentheses) {
    TPostfixExpression e("(A+B)*C");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 2.0),
        new VariableToken(VARIABLE, "C", 3.0),
    };
    ASSERT_DOUBLE_EQ(9.0, e.Calculate(ops));
    FreeTokens(ops);
}

// --- 4. Вычисление: константы и унарный минус ---

TEST(TPostfixExpression, calc_only_constants) {
    TPostfixExpression e("5+3");
    std::vector<Token*> ops{
        new ConstToken(CONST, "5", 5.0),
        new ConstToken(CONST, "3", 3.0),
    };
    ASSERT_DOUBLE_EQ(8.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_negative_constants) {
    TPostfixExpression e("-5 + (-3)");
    std::vector<Token*> ops{
        new ConstToken(CONST, "-5", -5.0),
        new ConstToken(CONST, "-3", -3.0),
    };
    ASSERT_DOUBLE_EQ(-8.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_unary_minus_on_variable) {
    TPostfixExpression e("-A");
    std::vector<Token*> ops{ new VariableToken(VARIABLE, "A", 5.0) };
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    FreeTokens(ops);
}


TEST(TPostfixExpression, calc_unary_minus_on_parenthesized_sum) {
    TPostfixExpression e("-(A + B)");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 3.0),
        new VariableToken(VARIABLE, "B", 7.0),
    };
    ASSERT_DOUBLE_EQ(-10.0, e.Calculate(ops));
    FreeTokens(ops);
}


TEST(TPostfixExpression, calc_multiple_unary_minuses) {
    TPostfixExpression e("-A * (-B)");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 2.0),
        new VariableToken(VARIABLE, "B", 3.0),
    };
    ASSERT_DOUBLE_EQ(6.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_unary_minus_with_division) {
    TPostfixExpression e("-A / B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 10.0),
        new VariableToken(VARIABLE, "B", 2.0),
    };
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_parentheses_and_unary_minus) {
    TPostfixExpression e("(-A + B) * C");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 5.0),
        new VariableToken(VARIABLE, "B", 8.0),
        new VariableToken(VARIABLE, "C", 2.0),
    };
    ASSERT_DOUBLE_EQ(6.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_mixed_variables_and_constants) {
    TPostfixExpression e("A + 5 * B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 2.0),
        new ConstToken(CONST, "5", 5.0),
        new VariableToken(VARIABLE, "B", 3.0),
    };
    ASSERT_DOUBLE_EQ(17.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_negative_constant_times_variable) {
    TPostfixExpression e("-5 * A");
    std::vector<Token*> ops{
        new ConstToken(CONST, "-5", -5.0),
        new VariableToken(VARIABLE, "A", 3.0),
    };
    ASSERT_DOUBLE_EQ(-15.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_constant_divided_by_variable) {
    TPostfixExpression e("10 / A");
    std::vector<Token*> ops{
        new ConstToken(CONST, "10", 10.0),
        new VariableToken(VARIABLE, "A", 2.0),
    };
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_expression1) {
    TPostfixExpression e("-operand1_A / (operand1_A + (-OPERAND2_B)) * 0.5");
    std::vector<Token*> ops{
        new ConstToken(CONST, "0.5", 0.5),
        new VariableToken(VARIABLE, "operand1_A", 2.0),
        new VariableToken(VARIABLE, "OPERAND2_B", 3.0),
    };
    ASSERT_DOUBLE_EQ(1.0, e.Calculate(ops));
    FreeTokens(ops);
}

// --- 5. Ошибки при вычислении ---

TEST(TPostfixExpression, calc_throws_on_empty_expression) {
    TPostfixExpression e("");
    std::vector<Token*> ops;
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
}

TEST(TPostfixExpression, calc_throws_when_operand_missing) {
    TPostfixExpression e("A+B");
    std::vector<Token*> ops{ new VariableToken(VARIABLE, "A", 1.0) };
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_throws_when_no_operations) {
    TPostfixExpression e("AB");
    std::vector<Token*> ops{
       new VariableToken(VARIABLE, "A", 1.0),
       new VariableToken(VARIABLE, "B", 2.0),
    };
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_throws_on_division_by_zero_variable) {
    TPostfixExpression e("A/B");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new VariableToken(VARIABLE, "B", 0.0),
    };
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    FreeTokens(ops);
}

TEST(TPostfixExpression, calc_throws_on_division_by_zero_constant) {
    TPostfixExpression e("A/0");
    std::vector<Token*> ops{
        new VariableToken(VARIABLE, "A", 1.0),
        new ConstToken(CONST, "0", 0.0),
    };
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    FreeTokens(ops);
}