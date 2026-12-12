#include "tmatrix.h"

#include <gtest\gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
  TDynamicMatrix<int> m(5);

  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	TDynamicMatrix<int> m2(m1);
	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	TDynamicMatrix<int> m2(m1);
	m2[0][1] = 100;
	EXPECT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_get_size)
{
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	EXPECT_EQ(m1.size(), 2);
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
	TDynamicMatrix<int> m1(2); // todo 1 elem
	m1[0][1] = 2;

	EXPECT_EQ(m1[0][1], 2);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
	TDynamicMatrix<int> m1(2);
	
	EXPECT_ANY_THROW(m1[-1][0]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
	TDynamicMatrix<int> m1(2);

	EXPECT_ANY_THROW(m1[1][1]);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
	TDynamicMatrix<int> m1(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	ASSERT_NO_THROW(m1 = m1); // assert no throw

}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 4;
	m2[0][1] = 3;
	m2[1][0] = 10;
	m1 = m2;

	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
	TDynamicMatrix<int> m1(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	TDynamicMatrix<int> m2(3);

	m2 = m1;

	EXPECT_EQ(m2.size(), 2);
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2 = m1;

	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 1;
	m2[0][1] = 2;
	m2[1][0] = 3;

	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
	TDynamicMatrix<int> m1(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	EXPECT_TRUE(m1 == m1);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	EXPECT_FALSE(m1 == m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 2;
	m2[0][1] = 3;
	m2[1][0] = 4;

	TDynamicMatrix<int> exp(2);
	exp[0][0] = 3;
	exp[0][1] = 5;
	exp[1][0] = 7;

	TDynamicMatrix<int> result = m1 + m2; // ttodo exp, compare matrices
	EXPECT_EQ(result, exp);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(1);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 2;

	EXPECT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 2;
	m2[0][1] = 3;
	m2[1][0] = 4;

	TDynamicMatrix<int> exp(2);
	exp[0][0] = -1;
	exp[0][1] = -1;
	exp[1][0] = -1;

	TDynamicMatrix<int> result = m1 - m2; // todo
	EXPECT_EQ(result, exp);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(1);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 2;

	EXPECT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_matrix_multiplication_by_a_scalar) {
	TDynamicMatrix<int> m1(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	int s = 3;

	TDynamicMatrix<int> exp(2);
	exp[0][0] = 3;
	exp[0][1] = 6;
	exp[1][0] = 9;

	TDynamicMatrix<int> result = m1 * s; // todo
	EXPECT_EQ(result, exp);
}

TEST(TDynamicMatrix, can_matrix_multiplication_matrix) {
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(2);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2[0][0] = 2;
	m2[0][1] = 3;
	m2[1][0] = 4;

	TDynamicMatrix<int> exp(2);
	exp[0][0] = 2;
	exp[0][1] = 11;
	exp[1][0] = 12;

	TDynamicMatrix<int> result = m1 * m2; // todo
	EXPECT_EQ(result, exp);
}

TEST(TDynamicMatrix, can_vector_multiplication_a_matrix) {
	TDynamicMatrix<int> m(2);
	TDynamicVector<int> v(2);

	m[0][0] = 1;
	m[0][1] = 2;
	m[1][0] = 3;

	v[0] = 2;
	v[1] = 3;

	TDynamicVector<int> exp(2);
	exp[0] = 8;
	exp[1] = 9;

	TDynamicVector<int> result = m * v; // todo
	EXPECT_EQ(result, exp);
}