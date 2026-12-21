// Copyright 2026 Ivan Trushkov
#include <gtest/gtest.h>

#include <stdexcept>

#include "../lib_stack_on_list/lstack.h"

TEST(StackOnListTest, init_constructor) {
  TStackOnList<int> s;

  EXPECT_TRUE(s.is_empty());
  EXPECT_EQ(s.size(), 0u);
}

TEST(StackOnListTest, push_and_top) {
  TStackOnList<int> s;
  s.push(10);
  EXPECT_FALSE(s.is_empty());
  EXPECT_EQ(s.size(), 1u);
  EXPECT_EQ(s.top(), 10);

  s.push(20);
  EXPECT_EQ(s.size(), 2u);
  EXPECT_EQ(s.top(), 20);
}

TEST(StackOnListTest, top_does_not_remove) {
  TStackOnList<int> s;
  s.push(1);

  EXPECT_EQ(s.top(), 1);
  EXPECT_EQ(s.top(), 1);
  EXPECT_EQ(s.size(), 1u);
}

TEST(StackOnListTest, top_modify) {
  TStackOnList<int> s;
  s.push(1);
  s.push(2);
  s.top() = 99;

  EXPECT_EQ(s.top(), 99);
  EXPECT_EQ(s.pop(), 99);
  EXPECT_EQ(s.top(), 1);
}

TEST(StackOnListTest, pop_returns_value_lifo) {
  TStackOnList<int> s;
  s.push(1);
  s.push(2);
  s.push(3);

  EXPECT_EQ(s.pop(), 3);
  EXPECT_EQ(s.size(), 2u);
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.pop(), 1);
  EXPECT_TRUE(s.is_empty());
}

TEST(StackOnListTest, pop_empty_throws) {
  TStackOnList<int> s;

  EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(StackOnListTest, top_empty_throws) {
  TStackOnList<int> s;

  EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(StackOnListTest, pop_after_emptied_throws) {
  TStackOnList<int> s;
  s.push(1);
  s.pop();

  EXPECT_THROW(s.pop(), std::out_of_range);
  EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(StackOnListTest, no_capacity_limit) {
  TStackOnList<int> s;
  for (int i = 0; i < 10000; ++i) s.push(i);

  EXPECT_EQ(s.size(), 10000u);
  EXPECT_EQ(s.top(), 9999);
}

TEST(StackOnListTest, reuse_after_empty) {
  TStackOnList<int> s;
  s.push(1);
  s.pop();
  s.push(2);

  EXPECT_EQ(s.size(), 1u);
  EXPECT_EQ(s.top(), 2);
}

TEST(StackOnListTest, clear) {
  TStackOnList<int> s;
  s.push(1);
  s.push(2);
  s.clear();

  EXPECT_TRUE(s.is_empty());
  EXPECT_EQ(s.size(), 0u);
  EXPECT_NO_THROW(s.clear());
  s.push(5);
  EXPECT_EQ(s.top(), 5);
}

TEST(StackOnListTest, copy_constructor) {
  TStackOnList<int> a;
  a.push(1);
  a.push(2);

  TStackOnList<int> b(a);
  EXPECT_EQ(b.size(), 2u);
  EXPECT_EQ(b.top(), 2);

  b.pop();
  b.push(50);
  EXPECT_EQ(a.top(), 2);
  EXPECT_EQ(a.size(), 2u);
}

TEST(StackOnListTest, assignment_operator) {
  TStackOnList<int> a;
  a.push(1);
  a.push(2);
  TStackOnList<int> b;
  b.push(7);
  b.push(8);
  b.push(9);

  b = a;
  EXPECT_EQ(b.size(), 2u);
  EXPECT_EQ(b.pop(), 2);
  EXPECT_EQ(b.pop(), 1);
  EXPECT_EQ(a.size(), 2u);
}

TEST(StackOnListTest, self_assignment) {
  TStackOnList<int> a;
  a.push(1);
  a.push(2);

  TStackOnList<int>& ref = a;
  a = ref;

  EXPECT_EQ(a.size(), 2u);
  EXPECT_EQ(a.top(), 2);
}

TEST(StackOnListTest, double_type) {
  TStackOnList<double> s;
  s.push(1.5);
  s.push(2.5);

  EXPECT_DOUBLE_EQ(s.top(), 2.5);
  EXPECT_DOUBLE_EQ(s.pop(), 2.5);
  EXPECT_DOUBLE_EQ(s.pop(), 1.5);
  EXPECT_TRUE(s.is_empty());
}
