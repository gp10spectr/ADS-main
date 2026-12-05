// Copyright 2026 Khaferl Pavel

#include <gtest/gtest.h>
#include "lib_list_stack/list_stack.h"

TEST(StackListTest, Initialization) {
  TStackList<int> stack(5);
  EXPECT_TRUE(stack.is_empty());
  EXPECT_FALSE(stack.is_full());
  EXPECT_EQ(stack.get_size(), 0);
  EXPECT_EQ(stack.get_count(), 5);
}

TEST(StackListTest, PushAndPop) {
  TStackList<int> stack(3);
  stack.push(10);
  EXPECT_FALSE(stack.is_empty());
  EXPECT_EQ(stack.get_size(), 1);
  EXPECT_EQ(stack.top(), 10);

  stack.push(20);
  EXPECT_EQ(stack.get_size(), 2);
  EXPECT_EQ(stack.top(), 20);

  int popped = stack.pop();
  EXPECT_EQ(popped, 20);
  EXPECT_EQ(stack.get_size(), 1);

  popped = stack.pop();
  EXPECT_EQ(popped, 10);
  EXPECT_TRUE(stack.is_empty());
}

TEST(StackListTest, StackOverflow) {
  TStackList<int> stack(2);
  stack.push(1);
  stack.push(2);
  EXPECT_TRUE(stack.is_full());
  EXPECT_EQ(stack.get_size(), 2);
  EXPECT_THROW(stack.push(3), std::logic_error);
}

TEST(StackListTest, StackUnderflow) {
  TStackList<int> stack(2);
  EXPECT_THROW(stack.pop(), std::logic_error);
  EXPECT_THROW(stack.top(), std::logic_error);
}

TEST(StackListTest, CopyConstructor) {
  TStackList<int> original(5);
  original.push(1);
  original.push(2);

  TStackList<int> copy(original);
  EXPECT_EQ(copy.get_size(), 2);
  EXPECT_EQ(copy.top(), 2);

  original.push(3);
  EXPECT_EQ(original.get_size(), 3);
  EXPECT_EQ(copy.get_size(), 2);

  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(original.top(), 3);
  EXPECT_EQ(copy.get_count(), original.get_count());
}

TEST(StackListTest, UnlimitedStack) {
  TStackList<int> stack;
  for (int i = 0; i < 1000; ++i) {
    ASSERT_NO_THROW(stack.push(i));
    ASSERT_FALSE(stack.is_full());
  }
  EXPECT_EQ(stack.get_size(), 1000);
  for (int i = 999; i >= 0; --i) {
    EXPECT_EQ(stack.pop(), i);
  }
  EXPECT_TRUE(stack.is_empty());
}

TEST(StackListTest, LIFOOrder) {
  TStackList<int> stack;
  stack.push(1);
  stack.push(2);
  stack.push(3);
  EXPECT_EQ(stack.pop(), 3);
  stack.push(4);
  EXPECT_EQ(stack.pop(), 4);
  EXPECT_EQ(stack.pop(), 2);
  EXPECT_EQ(stack.pop(), 1);
}

TEST(StackListTest, ConstTop) {
  TStackList<int> stack(3);
  stack.push(42);
  const TStackList<int>& cstack = stack;
  EXPECT_EQ(cstack.top(), 42);
}
