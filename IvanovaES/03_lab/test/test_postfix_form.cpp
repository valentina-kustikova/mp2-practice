#include "postfix_form.h"
#include <gtest/gtest.h>


namespace {
    using Operands = std::vector<std::pair<char, double>>;

    Operands MakeOperands(
        std::initializer_list<std::pair<char, double>> xs) {
        return std::vector<std::pair<char, double>>(xs);
    }
}

TEST(PostfixForm, can_create_postfix_form)
{
    ASSERT_NO_THROW(PostfixForm pf("A+B"));
}

TEST(PostfixForm, converts_single_operand)
{
    PostfixForm pf("A");
    EXPECT_EQ("A", pf.GetPostfix());
}

TEST(PostfixForm, can_return_postfix_form)
{
    PostfixForm pf("A+B");
    EXPECT_EQ("AB+", pf.GetPostfix());
}

TEST(PostfixForm, converts_multiplication_priority_over_addition)
{
    PostfixForm pf("A+B*C");
    EXPECT_EQ("ABC*+", pf.GetPostfix());
}

TEST(PostfixForm, can_calculate_addition)
{
    PostfixForm pf("A+B");
    auto ops = MakeOperands({ {'A', 2.0}, {'B', 3.0} });
    EXPECT_DOUBLE_EQ(5.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_subtraction)
{
    PostfixForm pf("A-B");
    auto ops = MakeOperands({ {'A', 8.0}, {'B', 3.0} });
    EXPECT_DOUBLE_EQ(5.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_multiplication)
{
    PostfixForm pf("A*B");
    auto ops = MakeOperands({ {'A', 4.0}, {'B', 3.0} });
    EXPECT_DOUBLE_EQ(12.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_division)
{
    PostfixForm pf("A/B");
    auto ops = MakeOperands({ {'A', 10.0}, {'B', 2.0} });
    EXPECT_DOUBLE_EQ(5.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_operator_priority)
{
    PostfixForm pf("A+B*C");
    auto ops = MakeOperands({ {'A', 2.0}, {'B', 3.0}, {'C', 4.0}});
    EXPECT_DOUBLE_EQ(14.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_parentheses)
{
    PostfixForm pf("(A+B)*C");
    auto ops = MakeOperands({{'A', 2.0}, {'B', 3.0}, {'C', 4.0}});
    EXPECT_DOUBLE_EQ(20.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_nested_parentheses)
{
    PostfixForm pf("(A+(B*C))");
    auto ops = MakeOperands({{'A', 2.0}, {'B', 3.0}, {'C', 4.0}});
    EXPECT_DOUBLE_EQ(14.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_several_operations)
{
    PostfixForm pf("A+B/C-D");
    auto ops = MakeOperands({{'A', 10.0}, {'B', 6.0}, {'C', 2.0}, {'D', 3.0}});
    EXPECT_DOUBLE_EQ(10.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_repeated_operand)
{
    PostfixForm e("A+A");
    auto ops = MakeOperands({ {'A', 5.0} });
    EXPECT_DOUBLE_EQ(10.0, e.Calculate(ops));
}

TEST(PostfixForm, can_calculate_single_operand)
{
    PostfixForm pf("A");
    auto ops = MakeOperands({ {'A', 2.0} });
    EXPECT_DOUBLE_EQ(2.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_decimal_numbers)
{
    PostfixForm pf("A+B");
    auto ops = MakeOperands({ {'A', 2.5}, {'B', 1.5} });
    EXPECT_DOUBLE_EQ(4.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_division_with_decimal_result)
{
    PostfixForm pf("A/B");
    auto ops = MakeOperands({ {'A', 5.0}, {'B', 2.0} });
    EXPECT_DOUBLE_EQ(2.5, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_left_associativity)
{
    PostfixForm pf("A/B/C");
    auto ops = MakeOperands({
        {'A', 8.0}, {'B', 4.0}, {'C', 2.0}});
    EXPECT_DOUBLE_EQ(1.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_complex_expression) {

    PostfixForm pf("((A+B)*(C-D))/(E+F)");
    auto ops = MakeOperands({
        {'A', 5.0}, {'B', 3.0},
        {'C', 9.0}, {'D', 5.0},
        {'E', 2.0}, {'F', 2.0}
        });
    EXPECT_EQ("AB+CD-*EF+/", pf.GetPostfix());
    EXPECT_DOUBLE_EQ(8.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_complex_expression2)
{
    PostfixForm pf("A*B+A*(C-D)-B");
    auto ops = MakeOperands({
        {'A', 3.0}, {'B', 4.0},
        {'C', 8.0}, {'D', 2.0}
        });
    EXPECT_EQ("AB*ACD-*+B-", pf.GetPostfix());
    EXPECT_DOUBLE_EQ(26.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_complex_expression3)
{
    PostfixForm pf("((A+B)*C-D)/(E-F)+G*H");
    auto ops = MakeOperands({
        {'A', 2.0}, {'B', 3.0},
        {'C', 4.0}, {'D', 5.0},
        {'E', 7.0}, {'F', 2.0},
        {'G', 3.0}, {'H', 2.0}
        });
    EXPECT_EQ("AB+C*D-EF-/GH*+", pf.GetPostfix());
    EXPECT_DOUBLE_EQ(9.0, pf.Calculate(ops));
}

TEST(PostfixForm, throws_when_divide_by_zero)
{
    PostfixForm pf("A/B");
    auto ops = MakeOperands({ {'A', 5.0}, {'B', 0.0} });
    ASSERT_ANY_THROW(pf.Calculate(ops));
}

TEST(PostfixForm, throws_when_too_few_operands)
{
    PostfixForm pf("A+");
    auto ops = MakeOperands({ {'A', 1.0} });
    ASSERT_ANY_THROW(pf.Calculate(ops));
}

TEST(PostfixForm, throws_when_operand_is_missing)
{
    PostfixForm e("AB");
    auto ops = MakeOperands({ {'A', 5.0}, {'B', 3.0} });
    ASSERT_ANY_THROW(e.Calculate(ops));
}

TEST(PostfixForm, throws_when_operand_value_is_missing)
{
    PostfixForm e("A+B");
    auto ops = MakeOperands({ {'A', 2.0} });
    ASSERT_ANY_THROW(e.Calculate(ops));
}

TEST(PostfixForm, throws_when_expression_contains_invalid_character)
{
    ASSERT_ANY_THROW(PostfixForm("A+1"));
}

TEST(PostfixForm, throws_when_parentheses_are_mismatched)
{
    ASSERT_ANY_THROW(PostfixForm("(A+B"));
}





