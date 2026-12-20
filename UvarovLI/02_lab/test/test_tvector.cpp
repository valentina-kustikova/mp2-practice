#include "tmatrix.h"

#include <gtest/gtest.h>

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicVector<int> v(5));
}

TEST(TDynamicVector, cant_create_too_large_vector)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(MAX_VECTOR_SIZE + 1));
}

TEST(TDynamicVector, throws_when_create_vector_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(-5));
}

TEST(TDynamicVector, throws_when_create_vector_with_zero_length)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(0));
}

TEST(TDynamicVector, can_create_vector_from_array)
{
  int arr[] = { 1, 2, 3 };
  TDynamicVector<int> v(arr, 3);

  TDynamicVector<int> expected(3);
  expected[0] = 1; expected[1] = 2; expected[2] = 3;
  EXPECT_EQ(expected, v);
}

TEST(TDynamicVector, can_create_copied_vector)
{
  TDynamicVector<int> v(10);

  ASSERT_NO_THROW(TDynamicVector<int> v1(v));
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
  TDynamicVector<int> v(4);
  for (size_t i = 0; i < v.size(); i++)
    v[i] = (int)i * 3;
  TDynamicVector<int> v1(v);

  EXPECT_EQ(v, v1);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
  TDynamicVector<int> v(4);
  v[0] = 1;
  TDynamicVector<int> v1(v);
  v1[0] = 2;

  EXPECT_NE(v, v1);
}

TEST(TDynamicVector, can_move_vector)
{
  TDynamicVector<int> v(3);
  v[1] = 7;
  TDynamicVector<int> v1(std::move(v));

  TDynamicVector<int> expected(3);
  expected[1] = 7;
  EXPECT_EQ(expected, v1);
}

TEST(TDynamicVector, can_get_size)
{
  TDynamicVector<int> v(4);

  EXPECT_EQ(4, v.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
  TDynamicVector<int> v(4);
  v[0] = 4;

  int arr[] = {4, 0, 0, 0};
  EXPECT_EQ(TDynamicVector<int>(arr, 4), v);
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
  TDynamicVector<int> v(4);

  ASSERT_ANY_THROW(v.at(-1) = 1);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
  TDynamicVector<int> v(4);

  ASSERT_ANY_THROW(v.at(4) = 1);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
  TDynamicVector<int> v(3);
  v[2] = 5;
  TDynamicVector<int>& ref = v;

  ASSERT_NO_THROW(v = ref);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
  TDynamicVector<int> v1(3), v2(3);
  v1[0] = 1; v1[1] = 2; v1[2] = 3;
  v2 = v1;

  EXPECT_EQ(v1, v2);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
  TDynamicVector<int> v1(5), v2(2);
  v2 = v1;

  EXPECT_EQ(5, v2.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
  TDynamicVector<int> v1(5), v2(2);
  v1[4] = 9;
  v2 = v1;

  EXPECT_EQ(v1, v2);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
  TDynamicVector<int> v1(3), v2(3);
  v1[1] = 4; v2[1] = 4;

  EXPECT_TRUE(v1 == v2);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
  TDynamicVector<int> v(3);
  v[0] = 8;

  EXPECT_TRUE(v == v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
  TDynamicVector<int> v1(3), v2(4);

  EXPECT_TRUE(v1 != v2);
}

TEST(TDynamicVector, vectors_with_different_elements_are_not_equal)
{
  TDynamicVector<int> v1(3), v2(3);
  v2[2] = 1;

  EXPECT_TRUE(v1 != v2);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
  int arr[] = { 1, 2, 3 }, res[] = { 6, 7, 8 };
  TDynamicVector<int> v(arr, 3), expected(res, 3);

  EXPECT_EQ(expected, v + 5);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
  int arr[] = { 1, 2, 3 }, res[] = { -1, 0, 1 };
  TDynamicVector<int> v(arr, 3), expected(res, 3);

  EXPECT_EQ(expected, v - 2);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
  int arr[] = { 1, 2, 3 }, res[] = { 3, 6, 9 };
  TDynamicVector<int> v(arr, 3), expected(res, 3);

  EXPECT_EQ(expected, v * 3);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
  int a[] = { 1, 2, 3 }, b[] = { 10, 20, 30 }, res[] = { 11, 22, 33 };
  TDynamicVector<int> v1(a, 3), v2(b, 3), expected(res, 3);

  EXPECT_EQ(expected, v1 + v2);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
  TDynamicVector<int> v1(3), v2(4);

  ASSERT_ANY_THROW(v1 + v2);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
  int a[] = { 10, 20, 30 }, b[] = { 1, 2, 3 }, res[] = { 9, 18, 27 };
  TDynamicVector<int> v1(a, 3), v2(b, 3), expected(res, 3);

  EXPECT_EQ(expected, v1 - v2);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
  TDynamicVector<int> v1(3), v2(4);

  ASSERT_ANY_THROW(v1 - v2);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
  int a[] = { 1, 2, 3 }, b[] = { 4, 5, 6 };
  TDynamicVector<int> v1(a, 3), v2(b, 3);

  EXPECT_EQ(32, v1 * v2); // 1*4 + 2*5 + 3*6
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
  TDynamicVector<int> v1(3), v2(4);

  ASSERT_ANY_THROW(v1 * v2);
}
