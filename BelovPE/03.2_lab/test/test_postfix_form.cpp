#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>
#include <string>

TEST(ExprProcessor, constructs_from_single_variable) {
    ASSERT_NO_THROW(ArithmeticExpression expr("x"));
}

TEST(ExprProcessor, constructs_from_single_number) {
    ASSERT_NO_THROW(ArithmeticExpression expr("42"));
}

TEST(ExprProcessor, rejects_empty_string) {
    ASSERT_ANY_THROW(ArithmeticExpression expr(""));
}

TEST(ExprProcessor, rejects_trailing_dot_in_number) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("2."));
}

TEST(ExprProcessor, rejects_unknown_symbol_dollar) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a$"));
}

TEST(ExprProcessor, rejects_unknown_symbol_hash) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a#"));
}

TEST(ExprProcessor, rejects_dot_between_variables) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a.b"));
}

TEST(ExprProcessor, rejects_unmatched_open_bracket) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("(a"));
}

TEST(ExprProcessor, rejects_unmatched_close_bracket) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a)"));
}

TEST(ExprProcessor, rejects_reversed_brackets) {
    ASSERT_ANY_THROW(ArithmeticExpression expr(")a("));
}

TEST(ExprProcessor, rejects_double_binary_operator) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a*/b"));
}

TEST(ExprProcessor, rejects_trailing_binary_operator) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a+"));
}

TEST(ExprProcessor, rejects_missing_operator_between_vars) {
    ASSERT_ANY_THROW(ArithmeticExpression expr("a b"));
}

TEST(ExprProcessor, rpn_single_variable) {
    ArithmeticExpression expr("x");
    EXPECT_EQ("x", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_single_number) {
    ArithmeticExpression expr("5");
    EXPECT_EQ("5", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_simple_addition) {
    ArithmeticExpression expr("a+b");
    EXPECT_EQ("a b +", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_multiplication_priority) {
    ArithmeticExpression expr("a+b*c");
    EXPECT_EQ("a b c * +", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_brackets_override_priority) {
    ArithmeticExpression expr("(a+b)*c");
    EXPECT_EQ("a b + c *", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_fractional_number) {
    ArithmeticExpression expr("2.5+1");
    EXPECT_EQ("2.5 1 +", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_multi_digit_numbers) {
    ArithmeticExpression expr("10+20");
    EXPECT_EQ("10 20 +", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_long_variable_names) {
    ArithmeticExpression expr("test_1*_test2");
    EXPECT_EQ("test_1 _test2 *", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_handles_unary_signs) {
    ArithmeticExpression expr("-x*(+y)");
    EXPECT_EQ("x u- y u+ *", expr.toPostfixString());
}

TEST(ExprProcessor, rpn_complex_mixed_expression) {
    ArithmeticExpression expr("a/b-(k-a)/(k+b)*s");
    EXPECT_EQ("a b / k a - k b + / s * -", expr.toPostfixString());
}

TEST(ExprProcessor, eval_single_number) {
    ArithmeticExpression expr("7");
    EXPECT_DOUBLE_EQ(7.0, expr.evaluate({}));
}

TEST(ExprProcessor, eval_single_variable) {
    ArithmeticExpression expr("x");
    EXPECT_DOUBLE_EQ(5.0, expr.evaluate({ {"x", 5.0} }));
}

TEST(ExprProcessor, eval_integer_expression) {
    ArithmeticExpression expr("2+3*4");
    EXPECT_DOUBLE_EQ(14.0, expr.evaluate({}));
}

TEST(ExprProcessor, eval_fractional_number) {
    ArithmeticExpression expr("2.5*2");
    EXPECT_DOUBLE_EQ(5.0, expr.evaluate({}));
}

TEST(ExprProcessor, eval_long_names_with_common_prefix) {
    ArithmeticExpression expr("ab+abc");
    EXPECT_DOUBLE_EQ(30.0, expr.evaluate({ {"ab", 10.0}, {"abc", 20.0} }));
}

TEST(ExprProcessor, eval_unary_minus_and_plus) {
    ArithmeticExpression expr("+a*-(b+c)");
    EXPECT_DOUBLE_EQ(-6.0, expr.evaluate({ {"a", 2.0}, {"b", 1.0}, {"c", 2.0} }));
}

TEST(ExprProcessor, eval_binary_minus_before_unary_minus) {
    ArithmeticExpression expr("a--b");
    EXPECT_DOUBLE_EQ(8.0, expr.evaluate({ {"a", 5.0}, {"b", 3.0} }));
}

TEST(ExprProcessor, eval_complex_expression_with_numbers) {
    ArithmeticExpression expr("speed*(time+2.5)-(dist-10)/(k+0.5)/2+base");
    EXPECT_DOUBLE_EQ(13.75, expr.evaluate({
        {"speed", 4.0}, {"time", 1.5}, {"dist", 30.0}, {"k", 3.5}, {"base", 0.25}
        }));
}

TEST(ExprProcessor, eval_throws_on_division_by_zero_literal) {
    ArithmeticExpression expr("5/0");
    ASSERT_ANY_THROW(expr.evaluate({}));
}

TEST(ExprProcessor, eval_throws_on_division_by_zero_expression) {
    ArithmeticExpression expr("a/(b-b)");
    ASSERT_ANY_THROW(expr.evaluate({ {"a", 5.0}, {"b", 7.0} }));
}

TEST(ExprProcessor, eval_throws_on_missing_variable_value) {
    ArithmeticExpression expr("x+y");
    ASSERT_ANY_THROW(expr.evaluate({ {"x", 1.0} }));
}

TEST(ExprProcessor, copy_constructor_deep_copies_tokens) {
    ArithmeticExpression original("a+b*c");
    ArithmeticExpression copy(original);
    EXPECT_EQ("a b c * +", copy.toPostfixString());
}

TEST(ExprProcessor, assignment_operator_deep_copies_tokens) {
    ArithmeticExpression a("a+b");
    ArithmeticExpression b("c*d");
    b = a;
    EXPECT_EQ("a b +", b.toPostfixString());
}