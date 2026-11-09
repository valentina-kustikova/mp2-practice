#include "tmatrix.h"
#include <gtest/gtest.h>

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
    ASSERT_NO_THROW(TDynamicVector<int> vec_test(5));
}

TEST(TDynamicVector, cant_create_too_large_vector)
{
    ASSERT_ANY_THROW(TDynamicVector<int> vec_test(MAX_VECTOR_SIZE + 1));
}

TEST(TDynamicVector, throws_when_create_vector_with_negative_length)
{
    ASSERT_ANY_THROW(TDynamicVector<int> vec_test(-5));
}

TEST(TDynamicVector, can_create_copied_vector)
{
    TDynamicVector<int> vec_test(10);
    ASSERT_NO_THROW(TDynamicVector<int> vec_copy(vec_test));
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
    TDynamicVector<int> vec_test(3);
    vec_test[0] = 0; vec_test[1] = 1; vec_test[2] = 2;
    TDynamicVector<int> vec_copy(vec_test);
    EXPECT_TRUE(vec_copy == vec_test);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
    TDynamicVector<int> vec_test(3);
    vec_test[0] = 0; vec_test[1] = 1; vec_test[2] = 2;
    TDynamicVector<int> vec_copy(vec_test);
    vec_copy[0] = 1;
    EXPECT_FALSE(vec_copy[0] == vec_test[0]);
}

TEST(TDynamicVector, can_get_size)
{
    TDynamicVector<int> vec_test(4);
    EXPECT_EQ(4, vec_test.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
    TDynamicVector<int> vec_test(4);
    vec_test[0] = 4;
    EXPECT_EQ(4, vec_test[0]);
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
    TDynamicVector<int> vec_test(10);
    EXPECT_ANY_THROW(vec_test.at(-1));
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
    TDynamicVector<int> vec_test(10);
    ASSERT_ANY_THROW(vec_test.at(11));
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
    TDynamicVector<int> vec_test(3);
    vec_test[0] = 1; vec_test[1] = 2; vec_test[2] = 3;
    ASSERT_NO_THROW(vec_test = vec_test);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(3);
    vec_test1[0] = 1; vec_test1[1] = 2; vec_test1[2] = 3;
    vec_test2[0] = 4; vec_test2[1] = 5; vec_test2[2] = 6;
    ASSERT_NO_THROW(vec_test1 = vec_test2);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(5);
    vec_test1 = vec_test2;
    EXPECT_EQ(5, vec_test1.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
    TDynamicVector<int> vec_test1(4), vec_test2(3);
    vec_test1[0] = 1; vec_test1[1] = 2; vec_test1[2] = 3; vec_test1[3] = 0;
    vec_test2[0] = 4; vec_test2[1] = 5; vec_test2[2] = 6;
    ASSERT_NO_THROW(vec_test1 = vec_test2);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
    TDynamicVector<int> vec_test1(3), vec_test2(3);
    vec_test1[0] = 1; vec_test1[1] = 2; vec_test1[2] = 3;
    vec_test2[0] = 1; vec_test2[1] = 2; vec_test2[2] = 3;
    EXPECT_TRUE(vec_test2 == vec_test1);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
    TDynamicVector<int> vec_test(3);
    vec_test[0] = 1; vec_test[1] = 2; vec_test[2] = 3;
    EXPECT_TRUE(vec_test == vec_test);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
    TDynamicVector<int> vec_test1(3), vec_test2(4);
    EXPECT_FALSE(vec_test2 == vec_test1);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
    TDynamicVector<int> vec_test(3), vec_expected(3);
    vec_test[0] = 2; vec_test[1] = 2; vec_test[2] = 2;
    int val_scalar = 5;
    vec_expected[0] = 7; vec_expected[1] = 7; vec_expected[2] = 7;
    EXPECT_EQ(vec_expected, vec_test + val_scalar);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
    TDynamicVector<int> vec_test(3), vec_expected(3);
    vec_test[0] = 3; vec_test[1] = 4; vec_test[2] = 5;
    int val_scalar = 1;
    vec_expected[0] = 2; vec_expected[1] = 3; vec_expected[2] = 4;
    EXPECT_EQ(vec_expected, vec_test - val_scalar);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
    TDynamicVector<int> vec_test(3), vec_expected(3);
    vec_test[0] = 1; vec_test[1] = 2; vec_test[2] = 3;
    int val_scalar = 2;
    vec_expected[0] = 2; vec_expected[1] = 4; vec_expected[2] = 6;
    EXPECT_EQ(vec_expected, vec_test * val_scalar);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(3), vec_expected(3);
    vec_test1[0] = 1; vec_test1[1] = 2; vec_test1[2] = 3;
    vec_test2[0] = 1; vec_test2[1] = 2; vec_test2[2] = 3;
    vec_expected[0] = 2; vec_expected[1] = 4; vec_expected[2] = 6;
    EXPECT_EQ(vec_expected, vec_test1 + vec_test2);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(4);
    ASSERT_ANY_THROW(vec_test2 + vec_test1);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(3), vec_expected(3);
    vec_test1[0] = 1; vec_test1[1] = 2; vec_test1[2] = 3;
    vec_test2[0] = 2; vec_test2[1] = 3; vec_test2[2] = 4;
    vec_expected[0] = -1; vec_expected[1] = -1; vec_expected[2] = -1;
    EXPECT_EQ(vec_expected, vec_test1 - vec_test2);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(4);
    ASSERT_ANY_THROW(vec_test2 - vec_test1);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(3);
    vec_test1[0] = 1; vec_test1[1] = 2; vec_test1[2] = 3;
    vec_test2[0] = 2; vec_test2[1] = 3; vec_test2[2] = 4;
    int res_expected = 20;
    EXPECT_EQ(res_expected, vec_test1 * vec_test2);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
    TDynamicVector<int> vec_test1(3), vec_test2(4);
    ASSERT_ANY_THROW(vec_test2 * vec_test1);
}