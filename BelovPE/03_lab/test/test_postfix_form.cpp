#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>
#include <map>


TEST(ArithmeticExpression, can_create_single_operand) {
    ASSERT_NO_THROW(ArithmeticExpression("x"));
}

TEST(ArithmeticExpression, cant_create_empty_expression) {
    ASSERT_ANY_THROW(ArithmeticExpression(""));
}



TEST(ArithmeticExpression, throws_on_open_bracket_without_close) {
    ASSERT_ANY_THROW(ArithmeticExpression("(x"));
}

TEST(ArithmeticExpression, throws_on_close_bracket_without_open) {
    ASSERT_ANY_THROW(ArithmeticExpression("x)"));
}

TEST(ArithmeticExpression, throws_on_unclosed_bracket_in_sum) {
    ASSERT_ANY_THROW(ArithmeticExpression("(x+y"));
}

TEST(ArithmeticExpression, throws_on_extra_close_bracket_in_sum) {
    ASSERT_ANY_THROW(ArithmeticExpression("x+y)"));
}

TEST(ArithmeticExpression, throws_on_reversed_brackets) {
    ASSERT_ANY_THROW(ArithmeticExpression(")x("));
}



TEST(ArithmeticExpression, throws_on_leading_plus) {
    ASSERT_ANY_THROW(ArithmeticExpression("+x"));
}

TEST(ArithmeticExpression, throws_on_trailing_plus) {
    ASSERT_ANY_THROW(ArithmeticExpression("x+"));
}

TEST(ArithmeticExpression, throws_on_double_plus) {
    ASSERT_ANY_THROW(ArithmeticExpression("x++y"));
}

TEST(ArithmeticExpression, throws_on_star_slash) {
    ASSERT_ANY_THROW(ArithmeticExpression("x*/y"));
}

TEST(ArithmeticExpression, throws_on_plus_in_brackets) {
    ASSERT_ANY_THROW(ArithmeticExpression("(+x)"));
}

TEST(ArithmeticExpression, throws_on_mixed_brackets_and_operations) {
    ASSERT_ANY_THROW(ArithmeticExpression("x+)y("));
}



TEST(ArithmeticExpression, throws_on_digit_in_expression) {
    ASSERT_ANY_THROW(ArithmeticExpression("1+x"));
}

TEST(ArithmeticExpression, throws_on_dollar_sign) {
    ASSERT_ANY_THROW(ArithmeticExpression("x$"));
}

TEST(ArithmeticExpression, throws_on_dot_in_expression) {
    ASSERT_ANY_THROW(ArithmeticExpression("x.y"));
}



TEST(ArithmeticExpression, postfix_of_single_operand) {
    EXPECT_EQ("x", ArithmeticExpression("x").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_simple_sum) {
    EXPECT_EQ("xy+", ArithmeticExpression("x+y").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_priority) {
    EXPECT_EQ("xyz*+", ArithmeticExpression("x+y*z").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_brackets) {
    EXPECT_EQ("xy+z*", ArithmeticExpression("(x+y)*z").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_mixed) {
    EXPECT_EQ("xyz+*w/", ArithmeticExpression("x*(y+z)/w").GetPostfix());
}



TEST(ArithmeticExpression, compute_single_operand) {
    EXPECT_DOUBLE_EQ(12.0, ArithmeticExpression("x").Compute({ {'x', 12.0} }));
}

TEST(ArithmeticExpression, compute_sum) {
    EXPECT_DOUBLE_EQ(15.0, ArithmeticExpression("x+y").Compute({ {'x', 7.0}, {'y', 8.0} }));
}

TEST(ArithmeticExpression, compute_subtraction) {
    EXPECT_DOUBLE_EQ(4.0, ArithmeticExpression("x-y").Compute({ {'x', 10.0}, {'y', 6.0} }));
}

TEST(ArithmeticExpression, compute_multiplication) {
    EXPECT_DOUBLE_EQ(42.0, ArithmeticExpression("x*y").Compute({ {'x', 6.0}, {'y', 7.0} }));
}

TEST(ArithmeticExpression, compute_division) {
    EXPECT_DOUBLE_EQ(3.0, ArithmeticExpression("x/y").Compute({ {'x', 15.0}, {'y', 5.0} }));
}

TEST(ArithmeticExpression, compute_priority) {
    EXPECT_DOUBLE_EQ(17.0, ArithmeticExpression("x+y*z").Compute({ {'x', 5.0}, {'y', 4.0}, {'z', 3.0} }));
}

TEST(ArithmeticExpression, compute_brackets) {
    EXPECT_DOUBLE_EQ(21.0, ArithmeticExpression("(x+y)*z").Compute({ {'x', 4.0}, {'y', 3.0}, {'z', 3.0} }));
}

TEST(ArithmeticExpression, compute_complex) {
    ArithmeticExpression exp("(x*y+z)-(x/(f-g))-((x+y)*z)");
    std::vector<std::pair<char, double>> vars = {
        {'x', 1.0}, {'y', 2.0}, {'z', 3.0}, {'g', 4.0}, {'f', 5.0}
    };
    EXPECT_DOUBLE_EQ(-5.0, exp.Compute(vars));
}

TEST(ArithmeticExpression, cant_divide_by_zero) {
    ASSERT_ANY_THROW(ArithmeticExpression("x/y").Compute({ {'x', 10.0}, {'y', 0.0} }));
}

TEST(ArithmeticExpression, cant_divide_by_zero_in_expression) {
    ASSERT_ANY_THROW(ArithmeticExpression("x/(y-y)").Compute({ {'x', 5.0}, {'y', 7.0} }));
}

TEST(ArithmeticExpression, negative_values) {
    EXPECT_DOUBLE_EQ(-4.0, ArithmeticExpression("x-y").Compute({ {'x', -7.0}, {'y', -3.0} }));
}