#include "token.h"
#include <gtest/gtest.h>

TEST(TokenClasses, operand_reports_correct_type) {
    Operand t("var");
    EXPECT_EQ(Token_type::Operand, t.type());
}

TEST(TokenClasses, number_reports_correct_type) {
    Number t("42");
    EXPECT_EQ(Token_type::Num, t.type());
}

TEST(TokenClasses, plus_reports_correct_type) {
    Plus t;
    EXPECT_EQ(Token_type::Operation, t.type());
}

TEST(TokenClasses, unary_minus_reports_correct_type) {
    Unary_Minus t;
    EXPECT_EQ(Token_type::Operation, t.type());
}

TEST(TokenClasses, left_bracket_reports_correct_type) {
    L_Bracket t;
    EXPECT_EQ(Token_type::Bracket, t.type());
}

TEST(TokenClasses, right_bracket_reports_correct_type) {
    R_Bracket t;
    EXPECT_EQ(Token_type::Bracket, t.type());
}

TEST(TokenClasses, operand_str_returns_identifier) {
    Operand t("my_var");
    EXPECT_EQ("my_var", t.str());
}

TEST(TokenClasses, number_str_returns_original_string) {
    Number t("3.14");
    EXPECT_EQ("3.14", t.str());
}

TEST(TokenClasses, plus_str_returns_symbol) {
    Plus t;
    EXPECT_EQ("+", t.str());
}

TEST(TokenClasses, minus_str_returns_symbol) {
    Minus t;
    EXPECT_EQ("-", t.str());
}

TEST(TokenClasses, mult_str_returns_asterisk) {
    Mult t;
    EXPECT_EQ("*", t.str());
}

TEST(TokenClasses, div_str_returns_slash) {
    Div t;
    EXPECT_EQ("/", t.str());
}

TEST(TokenClasses, unary_plus_str_returns_u_plus) {
    Unary_Plus t;
    EXPECT_EQ("u+", t.str());
}

TEST(TokenClasses, unary_minus_str_returns_u_minus) {
    Unary_Minus t;
    EXPECT_EQ("u-", t.str());
}

TEST(TokenClasses, left_bracket_str_returns_symbol) {
    L_Bracket t;
    EXPECT_EQ("(", t.str());
}

TEST(TokenClasses, right_bracket_str_returns_symbol) {
    R_Bracket t;
    EXPECT_EQ(")", t.str());
}

TEST(TokenClasses, number_value_parses_integer) {
    Number t("100");
    EXPECT_DOUBLE_EQ(100.0, t.value());
}

TEST(TokenClasses, number_value_parses_fraction) {
    Number t("0.75");
    EXPECT_DOUBLE_EQ(0.75, t.value());
}

TEST(TokenClasses, number_throws_on_invalid_text) {
    ASSERT_ANY_THROW(Number t("not_a_number"));
}

TEST(TokenClasses, binary_plus_has_priority_two) {
    Plus t;
    EXPECT_EQ(2, t.priority());
}

TEST(TokenClasses, binary_minus_has_priority_two) {
    Minus t;
    EXPECT_EQ(2, t.priority());
}

TEST(TokenClasses, multiplication_has_priority_three) {
    Mult t;
    EXPECT_EQ(3, t.priority());
}

TEST(TokenClasses, division_has_priority_three) {
    Div t;
    EXPECT_EQ(3, t.priority());
}

TEST(TokenClasses, unary_plus_has_priority_four) {
    Unary_Plus t;
    EXPECT_EQ(4, t.priority());
}

TEST(TokenClasses, unary_minus_has_priority_four) {
    Unary_Minus t;
    EXPECT_EQ(4, t.priority());
}

TEST(TokenClasses, binary_plus_is_not_unary) {
    Plus t;
    EXPECT_FALSE(t.is_unary());
}

TEST(TokenClasses, binary_minus_is_not_unary) {
    Minus t;
    EXPECT_FALSE(t.is_unary());
}

TEST(TokenClasses, multiplication_is_not_unary) {
    Mult t;
    EXPECT_FALSE(t.is_unary());
}

TEST(TokenClasses, division_is_not_unary) {
    Div t;
    EXPECT_FALSE(t.is_unary());
}

TEST(TokenClasses, unary_plus_is_unary) {
    Unary_Plus t;
    EXPECT_TRUE(t.is_unary());
}

TEST(TokenClasses, unary_minus_is_unary) {
    Unary_Minus t;
    EXPECT_TRUE(t.is_unary());
}

TEST(TokenClasses, plus_calc_adds_values) {
    Plus t;
    EXPECT_DOUBLE_EQ(10.0, t.calc(4.0, 6.0));
}

TEST(TokenClasses, minus_calc_subtracts_values) {
    Minus t;
    EXPECT_DOUBLE_EQ(2.0, t.calc(5.0, 3.0));
}

TEST(TokenClasses, mult_calc_multiplies_values) {
    Mult t;
    EXPECT_DOUBLE_EQ(12.0, t.calc(3.0, 4.0));
}

TEST(TokenClasses, div_calc_divides_values) {
    Div t;
    EXPECT_DOUBLE_EQ(2.5, t.calc(10.0, 4.0));
}

TEST(TokenClasses, div_calc_throws_on_zero) {
    Div t;
    ASSERT_ANY_THROW(t.calc(5.0, 0.0));
}

TEST(TokenClasses, unary_plus_calc_returns_same_value) {
    Unary_Plus t;
    EXPECT_DOUBLE_EQ(7.5, t.calc(7.5));
}

TEST(TokenClasses, unary_minus_calc_negates_value) {
    Unary_Minus t;
    EXPECT_DOUBLE_EQ(-3.0, t.calc(3.0));
}

TEST(TokenClasses, clone_creates_independent_copy) {
    Operand original("x");
    Token* copy = original.clone();
    EXPECT_EQ(original.str(), copy->str());
    EXPECT_EQ(original.type(), copy->type());
    delete copy;
}