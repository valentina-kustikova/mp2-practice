#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>
#include <utility>
#include <sstream>

using namespace std;


TEST(TPostfixExpression, can_create_expression)
{
    ASSERT_NO_THROW(TPostfixExpression exp("A+B"));
}

TEST(TPostfixExpression, can_convert_single_operand)
{
    TPostfixExpression exp("A");

    EXPECT_EQ(exp.getPostfix(), "A");
}

TEST(TPostfixExpression, can_convert_simple_expression)
{
    TPostfixExpression exp("A+B");

    EXPECT_EQ(exp.getPostfix(), "AB+");
}

TEST(TPostfixExpression, conversion_respects_operator_priority)
{
    TPostfixExpression exp("A+B*C");

    EXPECT_EQ(exp.getPostfix(), "ABC*+");
}

TEST(TPostfixExpression, conversion_respects_equal_priority)
{
    TPostfixExpression exp("A-B-C");

    EXPECT_EQ(exp.getPostfix(), "AB-C-");
}

TEST(TPostfixExpression, can_convert_expression_with_brackets)
{
    TPostfixExpression exp("(A+B)*C");

    EXPECT_EQ(exp.getPostfix(), "AB+C*");
}

TEST(TPostfixExpression, can_convert_expression_with_nested_brackets)
{
    TPostfixExpression exp("A*(B+(C-D))");

    EXPECT_EQ(exp.getPostfix(), "ABCD-+*");
}

TEST(TPostfixExpression, can_convert_expression_with_spaces)
{
    TPostfixExpression exp(" A + B ");

    EXPECT_EQ(exp.getPostfix(), "AB+");
}



TEST(TPostfixExpression, throws_when_extra_closing_bracket)
{
    ASSERT_ANY_THROW(TPostfixExpression exp("A+B)"));
}

TEST(TPostfixExpression, throws_when_missing_closing_bracket)
{
    ASSERT_ANY_THROW(TPostfixExpression exp("(A+B"));
}

TEST(TPostfixExpression, throws_when_expression_contains_digit)
{
    ASSERT_ANY_THROW(TPostfixExpression exp("A+1"));
}

TEST(TPostfixExpression, throws_when_expression_contains_invalid_symbol)
{
    ASSERT_ANY_THROW(TPostfixExpression exp("A$B"));
}



TEST(TPostfixExpression, can_calculate_addition)
{
    TPostfixExpression exp("A+B");

    vector<pair<char, double>> operands = {
        {'A', 2.0},
        {'B', 3.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), 5.0);
}

TEST(TPostfixExpression, can_calculate_subtraction)
{
    TPostfixExpression exp("A-B");

    vector<pair<char, double>> operands = {
        {'A', 3.0},
        {'B', 5.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), -2.0);
}

TEST(TPostfixExpression, can_calculate_multiplication)
{
    TPostfixExpression exp("A*B");

    vector<pair<char, double>> operands = {
        {'A', 2.0},
        {'B', 3.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), 6.0);
}

TEST(TPostfixExpression, can_calculate_division)
{
    TPostfixExpression exp("A/B");

    vector<pair<char, double>> operands = {
        {'A', 5.0},
        {'B', 2.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), 2.5);
}

TEST(TPostfixExpression, can_calculate_complex_expression)
{
    TPostfixExpression exp("(A+B)*C-D/E");

    vector<pair<char, double>> operands = {
        {'A', 2.0},
        {'B', 3.0},
        {'C', 4.0},
        {'D', 6.0},
        {'E', 2.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), 17.0);
}

TEST(TPostfixExpression, can_calculate_expression_with_repeated_operand)
{
    TPostfixExpression exp("a+a");

    vector<pair<char, double>> operands = {
        {'a', 5.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), 10.0);
}

TEST(TPostfixExpression, can_calculate_single_operand)
{
    TPostfixExpression exp("A");

    vector<pair<char, double>> operands = {
        {'A', 10.0}
    };

    EXPECT_DOUBLE_EQ(exp.Calculate(operands), 10.0);
}



TEST(TPostfixExpression, throws_when_division_by_zero)
{
    TPostfixExpression exp("A/B");

    vector<pair<char, double>> operands = {
        {'A', 10.0},
        {'B', 0.0}
    };

    ASSERT_ANY_THROW(exp.Calculate(operands));
}

TEST(TPostfixExpression, throws_when_operand_value_is_missing)
{
    TPostfixExpression exp("A+B");

    vector<pair<char, double>> operands = {
        {'A', 10.0}
    };

    ASSERT_ANY_THROW(exp.Calculate(operands));
}

TEST(TPostfixExpression, throws_when_calculate_empty_expression)
{
    TPostfixExpression exp("");

    vector<pair<char, double>> operands;

    ASSERT_ANY_THROW(exp.Calculate(operands));
}

TEST(TPostfixExpression, throws_when_not_enough_operands)
{
    TPostfixExpression exp("A+");

    vector<pair<char, double>> operands = {
        {'A', 10.0}
    };

    ASSERT_ANY_THROW(exp.Calculate(operands));
}

TEST(TPostfixExpression, throws_when_too_many_operands)
{
    TPostfixExpression exp("AB");

    vector<pair<char, double>> operands = {
        {'A', 10.0},
        {'B', 20.0}
    };

    ASSERT_ANY_THROW(exp.Calculate(operands));
}