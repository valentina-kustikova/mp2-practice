#include "tmatrix.h"

#include <gtest/gtest.h>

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
  TDynamicMatrix<int> m(3);
  for (size_t i = 0; i < 3; i++)
    for (size_t j = 0; j < 3; j++)
      m[i][j] = (int)(i * 3 + j);
  TDynamicMatrix<int> m1(m);

  EXPECT_EQ(m, m1);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
  TDynamicMatrix<int> m(3);
  m[1][1] = 5;
  TDynamicMatrix<int> m1(m);
  m1[1][1] = 7;

  EXPECT_EQ(5, m[1][1]);
  EXPECT_EQ(7, m1[1][1]);
}

TEST(TDynamicMatrix, can_get_size)
{
  TDynamicMatrix<int> m(4);

  EXPECT_EQ(4, m.size());
  EXPECT_EQ(4, m[0].size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
  TDynamicMatrix<int> m(4);
  m[2][3] = 6;

  EXPECT_EQ(6, m[2][3]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
  TDynamicMatrix<int> m(4);

  ASSERT_ANY_THROW(m.at(-1).at(0) = 1);
  ASSERT_ANY_THROW(m.at(0).at(-1) = 1);
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
  TDynamicMatrix<int> m(4);

  ASSERT_ANY_THROW(m.at(4).at(0) = 1);
  ASSERT_ANY_THROW(m.at(0).at(4) = 1);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
  TDynamicMatrix<int> m(3);
  m[0][2] = 4;
  TDynamicMatrix<int>& ref = m;

  ASSERT_NO_THROW(m = ref);
  EXPECT_EQ(4, m[0][2]);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(3);
  m1[2][1] = 8;
  m2 = m1;

  EXPECT_EQ(m1, m2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
  TDynamicMatrix<int> m1(5), m2(2);
  m2 = m1;

  EXPECT_EQ(5, m2.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
  TDynamicMatrix<int> m1(4), m2(2);
  m1[3][3] = 9;
  m2 = m1;

  EXPECT_EQ(m1, m2);
  m2[3][3] = 1;
  EXPECT_EQ(9, m1[3][3]);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
  TDynamicMatrix<int> m1(3), m2(3);
  m1[0][1] = 2; m2[0][1] = 2;

  EXPECT_TRUE(m1 == m2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
  TDynamicMatrix<int> m(3);
  m[1][2] = 3;

  EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
  TDynamicMatrix<int> m1(3), m2(4);

  EXPECT_TRUE(m1 != m2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
  TDynamicMatrix<int> m1(2), m2(2), expected(2);
  m1[0][0] = 1; m1[0][1] = 2; m1[1][0] = 3; m1[1][1] = 4;
  m2[0][0] = 10; m2[0][1] = 20; m2[1][0] = 30; m2[1][1] = 40;
  expected[0][0] = 11; expected[0][1] = 22; expected[1][0] = 33; expected[1][1] = 44;

  EXPECT_EQ(expected, m1 + m2);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(4);

  ASSERT_ANY_THROW(m1 + m2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
  TDynamicMatrix<int> m1(2), m2(2), expected(2);
  m1[0][0] = 10; m1[0][1] = 20; m1[1][0] = 30; m1[1][1] = 40;
  m2[0][0] = 1; m2[0][1] = 2; m2[1][0] = 3; m2[1][1] = 4;
  expected[0][0] = 9; expected[0][1] = 18; expected[1][0] = 27; expected[1][1] = 36;

  EXPECT_EQ(expected, m1 - m2);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(4);

  ASSERT_ANY_THROW(m1 - m2);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_scalar)
{
  TDynamicMatrix<int> m(2), expected(2);
  m[0][0] = 1; m[0][1] = 2; m[1][0] = 3; m[1][1] = 4;
  expected[0][0] = 3; expected[0][1] = 6; expected[1][0] = 9; expected[1][1] = 12;

  EXPECT_EQ(expected, m * 3);
}

TEST(TDynamicMatrix, can_multiply_matrix_by_vector)
{
  TDynamicMatrix<int> m(2);
  m[0][0] = 1; m[0][1] = 2; m[1][0] = 3; m[1][1] = 4;
  int a[] = { 5, 6 }, res[] = { 17, 39 };
  TDynamicVector<int> v(a, 2), expected(res, 2);

  EXPECT_EQ(expected, m * v);
}

TEST(TDynamicMatrix, cant_multiply_matrix_by_vector_with_not_equal_size)
{
  TDynamicMatrix<int> m(3);
  TDynamicVector<int> v(4);

  ASSERT_ANY_THROW(m * v);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
  TDynamicMatrix<int> m1(2), m2(2), expected(2);
  m1[0][0] = 1; m1[0][1] = 2; m1[1][0] = 3; m1[1][1] = 4;
  m2[0][0] = 5; m2[0][1] = 6; m2[1][0] = 7; m2[1][1] = 8;
  expected[0][0] = 19; expected[0][1] = 22; expected[1][0] = 43; expected[1][1] = 50;

  EXPECT_EQ(expected, m1 * m2);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> m1(3), m2(4);

  ASSERT_ANY_THROW(m1 * m2);
}
