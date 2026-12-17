#include "stack.h"
#include <gtest/gtest.h>
#include <utility>

TEST(TStack, can_create_stack_with_positive_size)
{
    ASSERT_NO_THROW(TStack<int> st(5));
}

TEST(TStack, cant_create_stack_with_zero_size)
{
    ASSERT_THROW(TStack<int> st(0), out_of_range);
}

TEST(TStack, cant_create_stack_with_negative_size)
{
    ASSERT_THROW(TStack<int> st(-5), out_of_range);
}

TEST(TStack, cant_create_too_large_stack)
{
    ASSERT_THROW(TStack<int> st(MAX_SIZE + 1), out_of_range);
}

TEST(TStack, can_create_default_stack)
{
    ASSERT_NO_THROW(TStack<int> st);
}



TEST(TStack, copied_stack_is_equal_to_source_one)
{
    TStack<int> st(5);
    st.push(10);
    st.push(20);

    TStack<int> copy(st);

    EXPECT_TRUE(st == copy);
}

TEST(TStack, copied_stack_has_its_own_memory)
{
    TStack<int> st1(3);
    st1.push(10);
    st1.push(20);

    TStack<int> st2(st1);
    st2.pop();
    st2.push(30);

    EXPECT_FALSE(st1 == st2);
}

TEST(TStack, can_create_moved_stack)
{
    TStack<int> st1(3);
    st1.push(10);

    TStack<int> st2(move(st1));

    EXPECT_EQ(st2.top(), 10);
}

TEST(TStack, source_stack_is_empty_after_move)
{
    TStack<int> st1(3);
    st1.push(10);

    TStack<int> st2(move(st1));

    EXPECT_TRUE(st1.isEmpty());
}



TEST(TStack, can_assign_stack_to_itself)
{
    TStack<int> st(3);
    st.push(10);
    st.push(20);

    ASSERT_NO_THROW(st = st);
}

TEST(TStack, can_assign_stacks_of_equal_size)
{
    TStack<int> st1(3);
    TStack<int> st2(3);

    st1.push(10);
    st2.push(20);

    st1 = st2;

    EXPECT_TRUE(st1 == st2);
}

TEST(TStack, can_assign_stacks_of_different_size)
{
    TStack<int> st1(3);
    TStack<int> st2(5);

    st1.push(10);
    st2.push(20);

    st1 = st2;

    EXPECT_TRUE(st1 == st2);
}

TEST(TStack, assigned_stack_has_its_own_memory)
{
    TStack<int> st1(3);
    TStack<int> st2(3);

    st1.push(10);

    st2 = st1;

    st2.pop();
    st2.push(20);

    EXPECT_FALSE(st1 == st2);
}



TEST(TStack, compare_equal_stacks_return_true)
{
    TStack<int> st1(3);
    TStack<int> st2(3);

    st1.push(10);
    st2.push(10);

    EXPECT_TRUE(st1 == st2);
}

TEST(TStack, stacks_with_different_capacity_are_not_equal)
{
    TStack<int> st1(3);
    TStack<int> st2(5);

    EXPECT_FALSE(st1 == st2);
}

TEST(TStack, stacks_with_different_size_are_not_equal)
{
    TStack<int> st1(3);
    TStack<int> st2(3);

    st1.push(10);

    EXPECT_FALSE(st1 == st2);
}

TEST(TStack, stacks_with_different_elements_are_not_equal)
{
    TStack<int> st1(3);
    TStack<int> st2(3);

    st1.push(10);
    st2.push(20);

    EXPECT_FALSE(st1 == st2);
}

TEST(TStack, compare_not_equal_stacks_return_true)
{
    TStack<int> st1(3);
    TStack<int> st2(3);

    st1.push(10);
    st2.push(20);

    EXPECT_TRUE(st1 != st2);
}



TEST(TStack, can_get_size_of_not_empty_stack)
{
    TStack<int> st(3);
    st.push(10);
    st.push(20);

    EXPECT_EQ(st.size(), 2);
}

TEST(TStack, empty_stack_returns_true)
{
    TStack<int> st(3);

    EXPECT_TRUE(st.isEmpty());
}

TEST(TStack, not_empty_stack_returns_false)
{
    TStack<int> st(3);
    st.push(10);

    EXPECT_FALSE(st.isEmpty());
}

TEST(TStack, full_stack_returns_true)
{
    TStack<int> st(2);
    st.push(10);
    st.push(20);

    EXPECT_TRUE(st.isFull());
}

TEST(TStack, not_full_stack_returns_false)
{
    TStack<int> st(2);
    st.push(10);

    EXPECT_FALSE(st.isFull());
}



TEST(TStack, can_get_top_element)
{
    TStack<int> st(3);
    st.push(10);
    st.push(20);

    EXPECT_EQ(st.top(), 20);
}

TEST(TStack, throws_when_get_top_from_empty_stack)
{
    TStack<int> st(3);

    ASSERT_ANY_THROW(st.top());
}

TEST(TStack, throws_when_push_to_full_stack)
{
    TStack<int> st(1);
    st.push(10);

    ASSERT_ANY_THROW(st.push(20));
}

TEST(TStack, throws_when_pop_from_empty_stack)
{
    TStack<int> st(3);

    ASSERT_ANY_THROW(st.pop());
}

TEST(TStack, pop_removes_top_element)
{
    TStack<int> st(3);
    st.push(10);
    st.push(20);

    st.pop();

    EXPECT_EQ(st.top(), 10);
}

TEST(TStack, stack_is_empty_after_removing_all_elements)
{
    TStack<int> st(3);
    st.push(10);
    st.push(20);

    st.pop();
    st.pop();

    EXPECT_TRUE(st.isEmpty());
}

TEST(TStack, can_push_after_pop)
{
    TStack<int> st(1);
    st.push(10);
    st.pop();
    st.push(20);

    EXPECT_EQ(st.top(), 20);
}