#include "postfix_form.h"
#include <gtest\gtest.h>


TEST(ArithmeticExpression, can_create_expression)
{
	ASSERT_NO_THROW(ArithmeticExpression e("A+B"));
}

TEST(ArithmeticExpression, get_infix_returns_source_string)
{
	ArithmeticExpression e("A+B*C");
	EXPECT_EQ(e.getInfix(), "A+B*C");
}

TEST(ArithmeticExpression, builds_postfix_for_simple_expression)
{
	ArithmeticExpression e("A+B");
	EXPECT_EQ(e.getPostfix(), "AB+");
}

TEST(ArithmeticExpression, postfix_respects_operator_priority)
{
	ArithmeticExpression e("A+B*C");
	EXPECT_EQ(e.getPostfix(), "ABC*+");
}

TEST(ArithmeticExpression, postfix_with_parentheses)
{
	ArithmeticExpression e("(A+B)*C");
	EXPECT_EQ(e.getPostfix(), "AB+C*");
}

TEST(ArithmeticExpression, postfix_for_left_associative_chain)
{
	ArithmeticExpression e("A-B-C");
	EXPECT_EQ(e.getPostfix(), "AB-C-");
}

TEST(ArithmeticExpression, postfix_for_nested_parentheses)
{
	ArithmeticExpression e("(A+B)*(C-D)");
	EXPECT_EQ(e.getPostfix(), "AB+CD-*");
}

TEST(ArithmeticExpression, postfix_with_mixed_priorities)
{
	ArithmeticExpression e("A*B+C/D");
	EXPECT_EQ(e.getPostfix(), "AB*CD/+");
}

TEST(ArithmeticExpression, throws_on_invalid_character)
{
	ASSERT_ANY_THROW(ArithmeticExpression e("A$B"));
}

TEST(ArithmeticExpression, throws_on_unmatched_closing_parenthesis)
{
	ASSERT_ANY_THROW(ArithmeticExpression e("A+B)"));
}

TEST(ArithmeticExpression, throws_on_empty_expression)
{
	ASSERT_ANY_THROW(ArithmeticExpression e(""));
}

TEST(ArithmeticExpression, get_operands_in_order_of_first_appearance)
{
	ArithmeticExpression e("B+A*B");
	std::vector<char> expected = { 'B', 'A' };
	EXPECT_EQ(e.getOperands(), expected);
}

TEST(ArithmeticExpression, get_operands_has_no_duplicates)
{
	ArithmeticExpression e("A+A+B");
	std::vector<char> expected = { 'A', 'B' };
	EXPECT_EQ(e.getOperands(), expected);
}

TEST(ArithmeticExpression, get_operands_does_not_return_operators)
{
	ArithmeticExpression e("A+B*C");
	std::vector<char> ops = e.getOperands();
	for (char c : ops) {
		EXPECT_NE(c, '+');
		EXPECT_NE(c, '-');
		EXPECT_NE(c, '*');
		EXPECT_NE(c, '/');
	}
}

TEST(ArithmeticExpression, can_calculate_simple_expression)
{
	ArithmeticExpression e("A+B");
	std::vector<std::pair<char, double>> values = { {'A', 2}, {'B', 3} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 5.0);
}

TEST(ArithmeticExpression, calculate_respects_operator_priority)
{
	ArithmeticExpression e("A+B*C");
	std::vector<std::pair<char, double>> values = { {'A', 1}, {'B', 2}, {'C', 3} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 7.0);
}

TEST(ArithmeticExpression, calculate_with_parentheses)
{
	ArithmeticExpression e("(A+B)*C");
	std::vector<std::pair<char, double>> values = { {'A', 1}, {'B', 2}, {'C', 3} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 9.0);
}

TEST(ArithmeticExpression, calculate_subtraction_is_left_associative)
{
	ArithmeticExpression e("A-B-C");
	std::vector<std::pair<char, double>> values = { {'A', 10}, {'B', 3}, {'C', 2} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 5.0);
}

TEST(ArithmeticExpression, calculate_division)
{
	ArithmeticExpression e("A/B");
	std::vector<std::pair<char, double>> values = { {'A', 10}, {'B', 4} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 2.5);
}

TEST(ArithmeticExpression, calculate_with_repeating_variable)
{
	ArithmeticExpression e("A*A+A");
	std::vector<std::pair<char, double>> values = { {'A', 3} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 12.0);
}

TEST(ArithmeticExpression, calculate_complex_expression)
{
	ArithmeticExpression e("(A+B)*(C-D)/E");
	std::vector<std::pair<char, double>> values = { {'A', 1}, {'B', 2}, {'C', 10}, {'D', 6}, {'E', 3} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 4.0);
}

TEST(ArithmeticExpression, calculate_with_single_variable)
{
	ArithmeticExpression e("A");
	std::vector<std::pair<char, double>> values = { {'A', 42} };
	EXPECT_DOUBLE_EQ(e.Calculate(values), 42.0);
}

TEST(ArithmeticExpression, calculate_throws_when_variable_missing)
{
	ArithmeticExpression e("A+B");
	std::vector<std::pair<char, double>> values = { {'A', 2} };
	ASSERT_ANY_THROW(e.Calculate(values));
}

TEST(ArithmeticExpression, calculate_throws_on_division_by_zero)
{
	ArithmeticExpression e("A/B");
	std::vector<std::pair<char, double>> values = { {'A', 5}, {'B', 0} };
	ASSERT_ANY_THROW(e.Calculate(values));
}

TEST(ArithmeticExpression, calculate_throws_when_operands_vector_is_empty)
{
	ArithmeticExpression e("A+B");
	std::vector<std::pair<char, double>> values;
	ASSERT_ANY_THROW(e.Calculate(values));
}

TEST(ArithmeticExpression, calculate_throws_when_postfix_is_empty)
{
	ArithmeticExpression e("()");
	std::vector<std::pair<char, double>> values;
	ASSERT_ANY_THROW(e.Calculate(values));
}