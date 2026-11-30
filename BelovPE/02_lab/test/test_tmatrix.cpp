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
    for (size_t i = 0; i < 3; i++) {
        for (size_t j = i; j < 3; j++) {
            m[i][j - i] = i * 7 + j + 2;
        }
    }
    TDynamicMatrix<int> p(m);
    EXPECT_TRUE(p == m);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 42;
    TDynamicMatrix<int> p(m);
    m[0][0] = 100;
    EXPECT_NE(p, m);
}

TEST(TDynamicMatrix, can_get_size)
{
    TDynamicMatrix<int> m(7);
    EXPECT_EQ(7, m.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
    TDynamicMatrix<int> m(4);
    m[0][0] = 99;
    EXPECT_EQ(99, m[0][0]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
    TDynamicMatrix<int> m(5);
    EXPECT_ANY_THROW(m[0].at(-1));
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
    TDynamicMatrix<int> m(5);
    EXPECT_ANY_THROW(m[0].at(100));
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
    TDynamicMatrix<int> m(2);
    m[0][0] = 5; m[1][0] = 6; m[0][1] = 7;
    ASSERT_NO_THROW(m = m);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
    TDynamicMatrix<int> m(3), p(3);
    ASSERT_NO_THROW(m = p);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
    TDynamicMatrix<int> m(2), p(6);
    m = p;
    EXPECT_EQ(6, m.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
    TDynamicMatrix<int> m(5), p(2);
    ASSERT_NO_THROW(m = p);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
    TDynamicMatrix<int> m(3), p(3);
    m[0][0] = 8; m[1][0] = 9; m[0][1] = 10;
    p[0][0] = 8; p[1][0] = 9; p[0][1] = 10;
    EXPECT_TRUE(p == m);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
    TDynamicMatrix<int> m(3);
    m[0][0] = 4; m[1][0] = 5; m[0][1] = 6;
    EXPECT_TRUE(m == m);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
    TDynamicMatrix<int> m(4), p(2);
    EXPECT_FALSE(m == p);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
    TDynamicMatrix<int> m(2), p(2), c(2);
    m[0][0] = 10; m[1][0] = 20; m[0][1] = 30;
    p[0][0] = 1; p[1][0] = 2; p[0][1] = 3;
    c[0][0] = 11; c[1][0] = 22; c[0][1] = 33;
    EXPECT_EQ(c, m + p);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> m(4), p(6);
    EXPECT_ANY_THROW(m + p);
}

TEST(TDynamicMatrix, can_multiply_matrix_on_scalar)
{
    TDynamicMatrix<int> m(4), res(4);
    for (int i = 0; i < 4; i++) {
        for (int j = i; j < 4; j++) {
            m[i][j - i] = i + j;
            res[i][j - i] = (i + j) * 3;
        }
    }
    EXPECT_EQ(res, m * 3);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
    TDynamicMatrix<int> m(2), p(2), c(2);
    m[0][0] = 10; m[1][0] = 20; m[0][1] = 30;
    p[0][0] = 3; p[1][0] = 5; p[0][1] = 7;
    c[0][0] = 7; c[1][0] = 15; c[0][1] = 23;
    EXPECT_EQ(c, m - p);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
    TDynamicMatrix<int> m(2), p(8);
    EXPECT_ANY_THROW(m - p);
}

TEST(TDynamicMatrix, can_multiply_matrix_on_vector_with_equal_size)
{
    TDynamicMatrix<int> p(3);
    TDynamicVector<int> v(3), res(3);
    for (int i = 0; i < 3; i++) {
        v[i] = i + 1;
        for (int j = i; j < 3; j++) {
            p[i][j - i] = (i + 1) + j;
        }
    }
    res[0] = 14; res[1] = 18; res[2] = 15;
    EXPECT_EQ(res, p * v);
}

TEST(TDynamicMatrix, cant_multiply_matrix_on_vector_with_not_equal_size)
{
    TDynamicMatrix<int> m(4);
    TDynamicVector<int> v(2);
    EXPECT_ANY_THROW(m * v);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
    TDynamicMatrix<int> e1(2), e2(2), res(2);
    e1[0][0] = 2; e1[0][1] = 1; e1[1][0] = 3;
    e2[0][0] = 1; e2[0][1] = 2; e2[1][0] = 4;
    res[0][0] = 2; res[0][1] = 8; res[1][0] = 12;
    EXPECT_EQ(res, e1 * e2);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> e1(5), e2(4);
    EXPECT_ANY_THROW(e1 * e2);
}