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
	TDynamicMatrix<int> m1(2);
	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	EXPECT_EQ(m1[0][0], 1);
	EXPECT_EQ(m1[0][1], 2);
	EXPECT_EQ(m1[1][0], 3);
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

	m1 = m1;

	EXPECT_EQ(m1[0][0], 1);
	EXPECT_EQ(m1[0][1], 2);
	EXPECT_EQ(m1[1][0], 3);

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
	EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
	TDynamicMatrix<int> m1(2);
	TDynamicMatrix<int> m2(3);

	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[1][0] = 3;

	m2 = m1;

	EXPECT_EQ(m1.size(), 2);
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

	TDynamicMatrix<int> result = m1 + m2;


	EXPECT_EQ(result[0][0], 3);
	EXPECT_EQ(result[0][1], 5);
	EXPECT_EQ(result[1][0], 7);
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

	TDynamicMatrix<int> result = m1 - m2;

	EXPECT_EQ(result[0][0], -1);
	EXPECT_EQ(result[0][1], -1);
	EXPECT_EQ(result[1][0], -1);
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

TEST(TDynamicMatrix, constructor_creates_triangular_matrix)
{
	TDynamicMatrix<int> m(4);

	EXPECT_EQ(m[0].size(), 4);
	EXPECT_EQ(m[1].size(), 3);
	EXPECT_EQ(m[2].size(), 2);
	EXPECT_EQ(m[3].size(), 1);
}


TEST(TDynamicMatrix, constructor_initializes_elements_with_zero)
{
	TDynamicMatrix<int> m(3);

	for (size_t i = 0; i < m.size(); i++) {
		for (size_t j = 0; j < m.size() - i; j++) {
			EXPECT_EQ(m[i][j], 0);
		}
	}
}
