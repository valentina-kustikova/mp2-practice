#include "stack.h"

#include <gtest\gtest.h>
#include <utility>

TEST(TStack, can_create_stack_with_positive_size)
{
	ASSERT_NO_THROW(TStack<int> s(5));
}

TEST(TStack, can_create_stack_with_default_size)
{
	ASSERT_NO_THROW(TStack<int> s);
}

TEST(TStack, cant_create_too_large_stack)
{
	ASSERT_ANY_THROW(TStack<int> s(MAX_STACK_SIZE + 1));
}

TEST(TStack, throws_when_create_stack_with_zero_size)
{
	ASSERT_ANY_THROW(TStack<int> s(0));
}

TEST(TStack, can_create_copied_stack)
{
	TStack<int> s(10);
	ASSERT_NO_THROW(TStack<int> s1(s));
}

TEST(TStack, copied_stack_is_equal_to_source_one)
{
	TStack<int> s(5);
	s.push(1);
	s.push(2);
	TStack<int> copy(s);
	EXPECT_EQ(s, copy);
}

TEST(TStack, copied_stack_has_its_own_memory)
{
	TStack<int> s(2);
	s.push(1); s.push(2);
	TStack<int> copy(s);
	copy.pop(); copy.push(3);
	EXPECT_NE(s, copy);
}

TEST(TStack, new_stack_is_empty)
{
	TStack<int> s(5);
	EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, new_stack_is_not_full)
{
	TStack<int> s(5);
	EXPECT_FALSE(s.IsFull());
}

TEST(TStack, can_push_and_get_top)
{
	TStack<int> s(5);
	s.push(7);
	EXPECT_EQ(s.top(), 7);
}

TEST(TStack, can_pop_element)
{
	TStack<int> s(5);
	s.push(1);
	s.push(2);
	s.pop();
	EXPECT_EQ(s.top(), 1);
}

TEST(TStack, throws_when_push_to_full_stack)
{
	TStack<int> s(2);
	s.push(1);
	s.push(2);
	ASSERT_ANY_THROW(s.push(3));
}

TEST(TStack, throws_when_pop_from_empty_stack)
{
	TStack<int> s(5);
	ASSERT_ANY_THROW(s.pop());
}

TEST(TStack, throws_when_get_top_from_empty_stack)
{
	TStack<int> s(5);
	ASSERT_ANY_THROW(s.top());
}

TEST(TStack, can_assign_stack_to_itself)
{
	TStack<int> s(5);
	ASSERT_NO_THROW(s = s);
}

TEST(TStack, can_assign_stacks_of_equal_size)
{
	TStack<int> s1(5), s2(5);
	ASSERT_NO_THROW(s1 = s2);
}

TEST(TStack, can_assign_stacks_of_different_size)
{
	TStack<int> s1(10), s2(5);
	ASSERT_NO_THROW(s1 = s2);
}

TEST(TStack, compare_equal_stacks_return_true)
{
	TStack<int> s1(5), s2(5);
	s1.push(1); s1.push(2);
	s2.push(1); s2.push(2);
	EXPECT_TRUE(s1 == s2);
}

TEST(TStack, compare_empty_stacks_return_true)
{
	TStack<int> s1(5), s2(5);
	EXPECT_TRUE(s1 == s2);
}

TEST(TStack, compare_stack_with_itself_return_true)
{
	TStack<int> s(2);
	s.push(1); s.push(2);
	EXPECT_TRUE(s == s);
}

TEST(TStack, stacks_with_different_size_are_not_equal)
{
	TStack<int> s1(5), s2(5);
	s1.push(1); s1.push(2);
	s2.push(1);
	EXPECT_FALSE(s1 == s2);
}

TEST(TStack, stacks_with_same_size_but_different_elements_are_not_equal)
{
	TStack<int> s1(5), s2(5);
	s1.push(1);
	s2.push(2);
	EXPECT_FALSE(s1 == s2);
}

TEST(TStack, not_equal_operator_returns_true_for_different_stacks)
{
	TStack<int> s1(5), s2(5);
	s1.push(1);
	s2.push(2);
	EXPECT_TRUE(s1 != s2);
}

TEST(TStack, not_equal_operator_returns_false_for_equal_stacks)
{
	TStack<int> s1(5), s2(5);
	s1.push(1);
	s2.push(1);
	EXPECT_FALSE(s1 != s2);
}