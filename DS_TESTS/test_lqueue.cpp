// Copyright 2026 Ivan Trushkov
#include <gtest/gtest.h>

#include <stdexcept>

#include "../lib_queue_on_list/lqueue.h"

TEST(QueueOnListTest, init_constructor) {
  TQueueOnList<int> q;

  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueOnListTest, push_front_back) {
  TQueueOnList<int> q;
  q.push(10);
  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.size(), 1u);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 10);

  q.push(20);
  q.push(30);
  EXPECT_EQ(q.size(), 3u);
  EXPECT_EQ(q.front(), 10);
  EXPECT_EQ(q.back(), 30);
}

TEST(QueueOnListTest, pop_returns_value_fifo) {
  TQueueOnList<int> q;
  q.push(1);
  q.push(2);
  q.push(3);

  EXPECT_EQ(q.pop(), 1);
  EXPECT_EQ(q.front(), 2);
  EXPECT_EQ(q.back(), 3);
  EXPECT_EQ(q.pop(), 2);
  EXPECT_EQ(q.pop(), 3);
  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(QueueOnListTest, front_back_modify) {
  TQueueOnList<int> q;
  q.push(1);
  q.push(2);
  q.front() = 10;
  q.back() = 20;

  EXPECT_EQ(q.pop(), 10);
  EXPECT_EQ(q.pop(), 20);
}

TEST(QueueOnListTest, pop_empty_throws) {
  TQueueOnList<int> q;

  EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(QueueOnListTest, front_back_empty_throw) {
  TQueueOnList<int> q;

  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(QueueOnListTest, throws_after_emptied) {
  TQueueOnList<int> q;
  q.push(1);
  q.pop();

  EXPECT_THROW(q.pop(), std::out_of_range);
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(QueueOnListTest, push_after_emptied_updates_back) {
  TQueueOnList<int> q;
  q.push(1);
  q.pop();
  q.push(2);

  EXPECT_EQ(q.size(), 1u);
  EXPECT_EQ(q.front(), 2);
  EXPECT_EQ(q.back(), 2);
}

TEST(QueueOnListTest, no_capacity_limit) {
  TQueueOnList<int> q;
  for (int i = 0; i < 10000; ++i) q.push(i);

  EXPECT_EQ(q.size(), 10000u);
  EXPECT_EQ(q.front(), 0);
  EXPECT_EQ(q.back(), 9999);
}

TEST(QueueOnListTest, interleaved_push_pop) {
  TQueueOnList<int> q;
  q.push(1);
  q.push(2);
  EXPECT_EQ(q.pop(), 1);
  q.push(3);
  EXPECT_EQ(q.pop(), 2);
  q.push(4);
  EXPECT_EQ(q.pop(), 3);
  EXPECT_EQ(q.pop(), 4);
  EXPECT_TRUE(q.is_empty());
}

TEST(QueueOnListTest, clear) {
  TQueueOnList<int> q;
  q.push(1);
  q.push(2);
  q.clear();

  EXPECT_TRUE(q.is_empty());
  EXPECT_EQ(q.size(), 0u);
  EXPECT_THROW(q.back(), std::out_of_range);
  EXPECT_NO_THROW(q.clear());
  q.push(5);
  EXPECT_EQ(q.front(), 5);
  EXPECT_EQ(q.back(), 5);
}

TEST(QueueOnListTest, copy_constructor) {
  TQueueOnList<int> a;
  a.push(1);
  a.push(2);

  TQueueOnList<int> b(a);
  EXPECT_EQ(b.size(), 2u);
  EXPECT_EQ(b.front(), 1);
  EXPECT_EQ(b.back(), 2);

  b.pop();
  b.push(3);
  EXPECT_EQ(a.front(), 1);
  EXPECT_EQ(a.back(), 2);
  EXPECT_EQ(a.size(), 2u);
}

TEST(QueueOnListTest, assignment_operator) {
  TQueueOnList<int> a;
  a.push(1);
  a.push(2);
  TQueueOnList<int> b;
  b.push(7);
  b.push(8);
  b.push(9);

  b = a;
  EXPECT_EQ(b.size(), 2u);
  EXPECT_EQ(b.pop(), 1);
  EXPECT_EQ(b.pop(), 2);
  EXPECT_EQ(a.size(), 2u);
}

TEST(QueueOnListTest, self_assignment) {
  TQueueOnList<int> a;
  a.push(1);
  a.push(2);

  TQueueOnList<int>& ref = a;
  a = ref;

  EXPECT_EQ(a.size(), 2u);
  EXPECT_EQ(a.front(), 1);
  EXPECT_EQ(a.back(), 2);
}

TEST(QueueOnListTest, double_type) {
  TQueueOnList<double> q;
  q.push(1.5);
  q.push(2.5);

  EXPECT_DOUBLE_EQ(q.front(), 1.5);
  EXPECT_DOUBLE_EQ(q.back(), 2.5);
  EXPECT_DOUBLE_EQ(q.pop(), 1.5);
  EXPECT_DOUBLE_EQ(q.pop(), 2.5);
  EXPECT_TRUE(q.is_empty());
}
