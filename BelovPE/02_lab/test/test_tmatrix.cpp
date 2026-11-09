#include "tmatrix.h"
#include <gtest/gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
    ASSERT_NO_THROW(TDynamicMatrix<int> mat_test(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
    ASSERT_ANY_THROW(TDynamicMatrix<int> mat_test(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
    ASSERT_ANY_THROW(TDynamicMatrix<int> mat_test(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
    TDynamicMatrix<int> mat_test(5);
    ASSERT_NO_THROW(TDynamicMatrix<int> mat_copy(mat_test));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
    TDynamicMatrix<int> mat_test(3);
    for (size_t i_row = 0; i_row < 3; i_row++) {
        for (size_t j_col = i_row; j_col < 3; j_col++) {
            mat_test[i_row][j_col - i_row] = i_row * 10 + j_col + 1;
        }
    }
    TDynamicMatrix<int> mat_copy(mat_test);
    EXPECT_TRUE(mat_copy == mat_test);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
    TDynamicMatrix<int> mat_test(3);
    mat_test[0][0] = 3;
    TDynamicMatrix<int> mat_copy(mat_test);
    mat_test[0][0] = 1;
    EXPECT_NE(mat_copy[0][0], mat_test[0][0]);
}

TEST(TDynamicMatrix, can_get_size)
{
    TDynamicMatrix<int> mat_test(3);
    EXPECT_EQ(3, mat_test.size());
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
    TDynamicMatrix<int> mat_test(4);
    mat_test[0][0] = 4;
    EXPECT_EQ(4, mat_test[0][0]);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
    TDynamicMatrix<int> mat_test(10);
    EXPECT_ANY_THROW(mat_test[0].at(-1));
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
    TDynamicMatrix<int> mat_test(10);
    EXPECT_ANY_THROW(mat_test[0].at(50));
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
    TDynamicMatrix<int> mat_test(2);
    mat_test[0][0] = 1; mat_test[1][0] = 3; mat_test[0][1] = 2;
    ASSERT_NO_THROW(mat_test = mat_test);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
    TDynamicMatrix<int> mat_test1(2), mat_test2(2);
    ASSERT_NO_THROW(mat_test1 = mat_test2);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
    TDynamicMatrix<int> mat_test1(3), mat_test2(5);
    mat_test1 = mat_test2;
    EXPECT_EQ(5, mat_test1.size());
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
    TDynamicMatrix<int> mat_test1(4), mat_test2(3);
    ASSERT_NO_THROW(mat_test1 = mat_test2);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
    TDynamicMatrix<int> mat_test1(3), mat_test2(3);
    mat_test1[0][0] = 1; mat_test1[1][0] = 3; mat_test1[0][1] = 2;
    mat_test2[0][0] = 1; mat_test2[1][0] = 3; mat_test2[0][1] = 2;
    EXPECT_TRUE(mat_test2 == mat_test1);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
    TDynamicMatrix<int> mat_test(3);
    mat_test[0][0] = 1; mat_test[1][0] = 3; mat_test[0][1] = 2;
    EXPECT_TRUE(mat_test == mat_test);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
    TDynamicMatrix<int> mat_test1(5), mat_test2(3);
    EXPECT_FALSE(mat_test1 == mat_test2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
    TDynamicMatrix<int> mat_test1(2), mat_test2(2), mat_expected(2);
    mat_test1[0][0] = 2; mat_test1[1][0] = 4; mat_test1[0][1] = 3;
    mat_test2[0][0] = 3; mat_test2[1][0] = 5; mat_test2[0][1] = 4;
    mat_expected[0][0] = 5; mat_expected[1][0] = 9; mat_expected[0][1] = 7;
    EXPECT_EQ(mat_expected, mat_test1 + mat_test2);
}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> mat_test1(3), mat_test2(5);
    EXPECT_ANY_THROW(mat_test1 + mat_test2);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
    TDynamicMatrix<int> mat_test1(2), mat_test2(2), mat_expected(2);
    mat_test1[0][0] = 1; mat_test1[1][0] = 3; mat_test1[0][1] = 2;
    mat_test2[0][0] = 2; mat_test2[1][0] = 4; mat_test2[0][1] = 3;
    mat_expected[0][0] = 1; mat_expected[1][0] = 1; mat_expected[0][1] = 1;
    EXPECT_EQ(mat_expected, mat_test2 - mat_test1);
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
    TDynamicMatrix<int> mat_test1(3), mat_test2(5);
    EXPECT_ANY_THROW(mat_test1 - mat_test2);
}

TEST(TDynamicMatrix, can_multiply_matrix_on_vector_with_equal_size)
{
    TDynamicMatrix<int> mat_test(3);
    TDynamicVector<int> vec_test(3), vec_expected(3);
    for (size_t i_row = 0; i_row < 3; i_row++) {
        vec_test[i_row] = i_row + 2;
        for (size_t j_col = i_row; j_col < 3; j_col++) {
            mat_test[i_row][j_col - i_row] = (i_row + 1) * 3 + j_col;
        }
    }
    vec_expected[0] = 38; vec_expected[1] = 53; vec_expected[2] = 44;
    EXPECT_EQ(vec_expected, mat_test * vec_test);
}

TEST(TDynamicMatrix, cant_multiply_matrix_on_vector_with_not_equal_size)
{
    TDynamicMatrix<int> mat_test(3);
    TDynamicVector<int> vec_test(5);
    EXPECT_ANY_THROW(mat_test * vec_test);
}

TEST(TDynamicMatrix, can_multiply_matrices_with_equal_size)
{
    TDynamicMatrix<int> mat_test1(2), mat_test2(2), mat_expected(2);
    mat_test1[0][0] = 1; mat_test1[0][1] = 2; mat_test1[1][0] = 3;
    mat_test2[0][0] = 4; mat_test2[0][1] = 5; mat_test2[1][0] = 6;
    mat_expected[0][0] = 4; mat_expected[0][1] = 17; mat_expected[1][0] = 18;
    EXPECT_EQ(mat_expected, mat_test1 * mat_test2);
}

TEST(TDynamicMatrix, cant_multiply_matrices_with_not_equal_size)
{
    TDynamicMatrix<int> mat_test1(2), mat_test2(3);
    EXPECT_ANY_THROW(mat_test1 * mat_test2);
}