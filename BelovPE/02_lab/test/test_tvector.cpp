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

TEST(TDynamicVector, can_create_copied_vector)
{
	TDynamicVector<int> v(10);
	ASSERT_NO_THROW(TDynamicVector<int> v1(v));
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
	TDynamicVector<int> v(3);
	v[0] = 10; v[1] = 20; v[2] = 30;
	TDynamicVector<int> p(v);
	EXPECT_TRUE(p == v);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
	TDynamicVector<int> v(3);
	v[0] = 5; v[1] = 5; v[2] = 5;
	TDynamicVector<int> p(v);
	p[0] = 99;
	EXPECT_FALSE(p[0] == v[0]);
}

TEST(TDynamicVector, can_get_size)
{
	TDynamicVector<int> v(6);
	EXPECT_EQ(6, v.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
	TDynamicVector<int> v(4);
	v[0] = 42;
	EXPECT_EQ(42, v[0]);
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
	TDynamicVector<int> v(15);
	EXPECT_ANY_THROW(v.at(-1));
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
	TDynamicVector<int> v(15);
	ASSERT_ANY_THROW(v.at(20));
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
	TDynamicVector<int> v(3);
	v[0] = 7; v[1] = 8; v[2] = 9;
	ASSERT_NO_THROW(v = v);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
	TDynamicVector<int> v(3), p(3);
	v[0] = 11; v[1] = 12; v[2] = 13;
	p[0] = 21; p[1] = 22; p[2] = 23;
	ASSERT_NO_THROW(v = p);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
	TDynamicVector<int> v(2), p(9);
	v = p;
	EXPECT_EQ(9, v.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
	TDynamicVector<int> v(4), p(3);
	v[0] = 10; v[1] = 20; v[2] = 30; v[3] = 40;
	p[0] = 5; p[1] = 5; p[2] = 5;
	ASSERT_NO_THROW(v = p);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
	TDynamicVector<int> v(3), p(3);
	v[0] = 77; v[1] = 88; v[2] = 99;
	p[0] = 77; p[1] = 88; p[2] = 99;
	EXPECT_TRUE(p == v);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
	TDynamicVector<int> v(3);
	v[0] = 4; v[1] = 5; v[2] = 6;
	EXPECT_TRUE(v == v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
	TDynamicVector<int> v(2), p(5);
	EXPECT_FALSE(p == v);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
	TDynamicVector<int> v(3), p(3);
	v[0] = 3; v[1] = 3; v[2] = 3;
	int a = 10;
	p[0] = 13; p[1] = 13; p[2] = 13;
	EXPECT_EQ(p, v + a);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
	TDynamicVector<int> v(3), p(3);
	v[0] = 10; v[1] = 20; v[2] = 30;
	int a = 5;
	p[0] = 5; p[1] = 15; p[2] = 25;
	EXPECT_EQ(p, v - a);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
	TDynamicVector<int> v(3), p(3);
	v[0] = 2; v[1] = 4; v[2] = 6;
	int a = 3;
	p[0] = 6; p[1] = 12; p[2] = 18;
	EXPECT_EQ(p, v * a);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
	TDynamicVector<int> v(3), p(3), res(3);
	v[0] = 10; v[1] = 20; v[2] = 30;
	p[0] = 5; p[1] = 5; p[2] = 5;
	res[0] = 15; res[1] = 25; res[2] = 35;
	EXPECT_EQ(res, v + p);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
	TDynamicVector<int> v(2), p(7);
	ASSERT_ANY_THROW(p + v);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
	TDynamicVector<int> v(3), p(3), res(3);
	v[0] = 10; v[1] = 10; v[2] = 10;
	p[0] = 3; p[1] = 4; p[2] = 5;
	res[0] = 7; res[1] = 6; res[2] = 5;
	EXPECT_EQ(res, v - p);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
	TDynamicVector<int> v(5), p(2);
	ASSERT_ANY_THROW(p - v);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
	TDynamicVector<int> v(3), p(3);
	v[0] = 1; v[1] = 10; v[2] = 100;
	p[0] = 2; p[1] = 3; p[2] = 4;
	int res = 432;
	EXPECT_EQ(res, v * p);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
	TDynamicVector<int> v(1), p(8);
	ASSERT_ANY_THROW(p * v);
}