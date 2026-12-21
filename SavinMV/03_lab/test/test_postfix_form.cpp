#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>
#include <utility>

TEST(TPostfixExpression, can_create_expression_with_valid_string) {
    std::string s = "A+B-C";
    ASSERT_NO_THROW(TPostfixExpression pe(s));
}

TEST(TPostfixExpression, throws_when_create_expression_with_negative_front_or_back) {
    std::string s = "+A+";
    ASSERT_ANY_THROW(TPostfixExpression pe(s));
}

TEST(TPostfixExpression, throws_when_create_expression_with_extra_closing_bracket) {
    std::string s = "(A+B))";
    ASSERT_ANY_THROW(TPostfixExpression pe(s));
}

TEST(TPostfixExpression, throws_when_create_expression_with_unclosed_bracket) {
    std::string s = "(A+(B)";
    ASSERT_ANY_THROW(TPostfixExpression pe(s));
}

TEST(TPostfixExpression, throws_when_create_expression_with_unknown_characters) {
    std::string s = "A~B";
    ASSERT_ANY_THROW(TPostfixExpression pe(s));
}

TEST(TPostfixExpression, can_get_postfix_form) {
    std::string s = "A+B-C";
    TPostfixExpression pe(s);
    ASSERT_NO_THROW(pe.GetPostfix());
}

TEST(TPostfixExpression, postfix_form1_is_correct) {
    TPostfixExpression pe("A+B-C");
    ASSERT_EQ(pe.GetPostfix(), "AB+C-");
}

TEST(TPostfixExpression, postfix_form2_is_correct) {
    TPostfixExpression pe("(A+B)*C/A");
    ASSERT_EQ(pe.GetPostfix(), "AB+C*A/");
}

TEST(TPostfixExpression, postfix_form3_is_correct) {
    TPostfixExpression pe("A-B*(A-C)/(F-K)*S");
    ASSERT_EQ(pe.GetPostfix(), "ABAC-*FK-/S*-");
}

TEST(TPostfixExpression, postfix_form4_is_correct) {
    TPostfixExpression pe("(A*B+C)-(A/(F-G))-((A+B)*C)");
    ASSERT_EQ(pe.GetPostfix(), "AB*C+AFG-/-AB+C*-");
}

TEST(TPostfixExpression, can_calculate_valid_expression) {
    TPostfixExpression pe("(A+B)*C-D/E");
    std::vector<std::pair<char, double>> ops = {
        {'A', 1.0}, {'B', 2.0}, {'C', 3.0}, {'D', 4.0}, {'E', 5.0}
    };
    EXPECT_DOUBLE_EQ(pe.Calculate(ops), 8.2);
}

TEST(TPostfixExpression, throws_on_division_by_zero) {
    TPostfixExpression pe("A/B");
    std::vector<std::pair<char, double>> ops = { {'A', 10.0}, {'B', 0.0} };
    ASSERT_ANY_THROW(pe.Calculate(ops));
}

TEST(TPostfixExpression, throws_on_missing_operand_value) {
    TPostfixExpression pe("A+B");
    std::vector<std::pair<char, double>> ops = { {'A', 1.0} };
    ASSERT_ANY_THROW(pe.Calculate(ops));
}

TEST(TPostfixExpression, throws_on_empty_expression) {
    std::vector<std::pair<char, double>> ops;
    EXPECT_THROW(TPostfixExpression pe(""), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_trailing_operator) {
    EXPECT_THROW(TPostfixExpression pe("A+"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_two_operators_in_a_row) {
    EXPECT_THROW(TPostfixExpression pe("A++B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_operator_before_closing_bracket) {
    EXPECT_THROW(TPostfixExpression pe("(A+)"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_two_operands_in_a_row) {

    EXPECT_THROW(TPostfixExpression pe("AB"), std::runtime_error);
}