// Copyright 2026 Ivan Trushkov
#include <gtest/gtest.h>

#include <algorithm>

#include "../lib_double_linked_list/dllist.h"

TEST(DLinkedListTest, init_constructor) {
  DLinkedList<int> list;

  EXPECT_EQ(list.get_size(), 0u);
  EXPECT_EQ(list.get_head(), nullptr);
  EXPECT_EQ(list.get_tail(), nullptr);
}

TEST(DLinkedListTest, push_front) {
  DLinkedList<int> list;

  list.push_front(10);
  list.push_front(11);
  list.push_front(12);

  ASSERT_EQ(list.get_size(), 3u);
  ASSERT_NE(list.get_head(), nullptr);
  ASSERT_NE(list.get_tail(), nullptr);

  EXPECT_EQ(list.get_head()->_data, 12);
  EXPECT_EQ(list.get_head()->_prev, nullptr);

  EXPECT_EQ(list.get_head()->_next->_data, 11);
  EXPECT_EQ(list.get_head()->_next->_prev, list.get_head());

  EXPECT_EQ(list.get_tail()->_data, 10);
  EXPECT_EQ(list.get_tail()->_next, nullptr);
  EXPECT_EQ(list.get_tail()->_prev->_data, 11);
}

TEST(DLinkedListTest, push_back) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(11);
  list.push_back(12);

  EXPECT_EQ(list.get_size(), 3u);

  Node<int>* cur = list.get_tail();
  EXPECT_EQ(cur->_data, 12);
  EXPECT_EQ(cur->_next, nullptr);
  cur = cur->_prev;
  EXPECT_EQ(cur->_data, 11);
  EXPECT_EQ(cur->_next->_data, 12);
  cur = cur->_prev;
  EXPECT_EQ(cur->_data, 10);
  EXPECT_EQ(cur->_next->_data, 11);
  EXPECT_EQ(cur->_prev, nullptr);
  EXPECT_EQ(list.get_head(), cur);
}

TEST(DLinkedListTest, pop_front) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  list.pop_front();
  EXPECT_EQ(list.get_size(), 1u);
  EXPECT_EQ(list.get_head()->_data, 10);
  EXPECT_EQ(list.get_head()->_prev, nullptr);
  EXPECT_EQ(list.get_head()->_next, nullptr);
  EXPECT_EQ(list.get_head(), list.get_tail());

  list.pop_front();
  EXPECT_EQ(list.get_size(), 0u);
  EXPECT_EQ(list.get_head(), nullptr);
  EXPECT_EQ(list.get_tail(), nullptr);

  EXPECT_NO_THROW(list.pop_front());
  EXPECT_EQ(list.get_size(), 0u);
}

TEST(DLinkedListTest, pop_back) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);

  list.pop_back();
  EXPECT_EQ(list.get_size(), 1u);
  EXPECT_EQ(list.get_tail()->_data, 10);
  EXPECT_EQ(list.get_tail()->_next, nullptr);
  EXPECT_EQ(list.get_tail()->_prev, nullptr);
  EXPECT_EQ(list.get_head(), list.get_tail());

  list.pop_back();
  EXPECT_EQ(list.get_size(), 0u);
  EXPECT_EQ(list.get_head(), nullptr);
  EXPECT_EQ(list.get_tail(), nullptr);

  EXPECT_NO_THROW(list.pop_back());
  EXPECT_EQ(list.get_size(), 0u);
}

TEST(DLinkedListTest, clear) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);

  list.clear();
  EXPECT_EQ(list.get_size(), 0u);
  EXPECT_EQ(list.get_head(), nullptr);
  EXPECT_EQ(list.get_tail(), nullptr);
  EXPECT_TRUE(list.empty());
}

TEST(DLinkedListTest, copy_constructor) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);

  DLinkedList<int> copy(list);
  list.pop_front();

  EXPECT_EQ(copy.get_size(), 2u);
  EXPECT_EQ(copy.get_head()->_data, 10);
  EXPECT_EQ(copy.get_tail()->_data, 20);
  EXPECT_EQ(copy.get_tail()->_prev, copy.get_head());
}

TEST(DLinkedListTest, assignment) {
  DLinkedList<int> a;
  a.push_back(1);
  a.push_back(2);
  DLinkedList<int> b;
  b.push_back(7);

  b = a;
  a.pop_front();

  EXPECT_EQ(b.get_size(), 2u);
  EXPECT_EQ(b.get_head()->_data, 1);
  EXPECT_EQ(b.get_tail()->_data, 2);
}

TEST(DLinkedListTest, iterator_begin_end_empty) {
  DLinkedList<int> list;

  EXPECT_TRUE(list.begin() == list.end());
}

TEST(DLinkedListTest, iterator_begin_not_end) {
  DLinkedList<int> list;
  list.push_front(10);

  EXPECT_TRUE(list.begin() != list.end());
}

TEST(DLinkedListTest, iterator_dereference) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  DLinkedList<int>::Iterator it = list.begin();
  EXPECT_EQ(*it, 20);
}

TEST(DLinkedListTest, iterator_dereference_modify) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  DLinkedList<int>::Iterator it = list.begin();
  *it = 99;

  EXPECT_EQ(*it, 99);
  EXPECT_EQ(list.get_head()->_data, 99);
  EXPECT_EQ(list.get_head()->_next->_data, 10);
}

TEST(DLinkedListTest, iterator_assignment) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  DLinkedList<int>::Iterator it1 = list.begin();
  DLinkedList<int>::Iterator it2 = list.end();
  it2 = it1;

  EXPECT_TRUE(it1 == it2);
  EXPECT_EQ(*it2, 20);
}

TEST(DLinkedListTest, iterator_equal_not_equal) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  DLinkedList<int>::Iterator it1 = list.begin();
  DLinkedList<int>::Iterator it2 = list.begin();
  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);

  ++it2;
  EXPECT_FALSE(it1 == it2);
  EXPECT_TRUE(it1 != it2);
}

TEST(DLinkedListTest, iterator_prefix_increment) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  DLinkedList<int>::Iterator it = list.begin();
  DLinkedList<int>::Iterator res = ++it;

  EXPECT_EQ(*it, 20);
  EXPECT_EQ(*res, 20);
  EXPECT_TRUE(res == it);
}

TEST(DLinkedListTest, iterator_postfix_increment) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  DLinkedList<int>::Iterator it = list.begin();
  DLinkedList<int>::Iterator res = it++;

  EXPECT_EQ(*res, 30);
  EXPECT_EQ(*it, 20);
}

TEST(DLinkedListTest, iterator_increment_to_end) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  DLinkedList<int>::Iterator it = list.begin();
  ++it;
  ++it;

  EXPECT_TRUE(it == list.end());
  EXPECT_NO_THROW(++it);
  EXPECT_TRUE(it == list.end());
}

TEST(DLinkedListTest, iterator_prefix_decrement) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  DLinkedList<int>::Iterator it = list.begin();
  ++it;
  DLinkedList<int>::Iterator res = --it;

  EXPECT_EQ(*it, 10);
  EXPECT_EQ(*res, 10);
  EXPECT_TRUE(res == it);
}

TEST(DLinkedListTest, iterator_postfix_decrement) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  DLinkedList<int>::Iterator it = list.begin();
  ++it;
  DLinkedList<int>::Iterator res = it--;

  EXPECT_EQ(*res, 20);
  EXPECT_EQ(*it, 10);
}

TEST(DLinkedListTest, iterator_decrement_from_end) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  DLinkedList<int>::Iterator it = list.end();
  --it;
  EXPECT_EQ(*it, 30);
  --it;
  EXPECT_EQ(*it, 20);
}

TEST(DLinkedListTest, iterator_decrement_at_begin) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);

  DLinkedList<int>::Iterator it = list.begin();
  EXPECT_NO_THROW(--it);
  EXPECT_TRUE(it == list.begin());
  EXPECT_EQ(*it, 10);
}

TEST(DLinkedListTest, iterator_decrement_empty) {
  DLinkedList<int> list;

  DLinkedList<int>::Iterator it = list.end();
  EXPECT_NO_THROW(--it);
  EXPECT_TRUE(it == list.end());
}

TEST(DLinkedListTest, iterator_plus_equal) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);
  list.push_front(40);

  DLinkedList<int>::Iterator it = list.begin();
  it += 2;
  EXPECT_EQ(*it, 20);

  it += 0;
  EXPECT_EQ(*it, 20);

  it += 5;
  EXPECT_TRUE(it == list.end());
}

TEST(DLinkedListTest, iterator_plus) {
  DLinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  DLinkedList<int>::Iterator it = list.begin();
  DLinkedList<int>::Iterator it2 = it + 2;

  EXPECT_EQ(*it, 30);
  EXPECT_EQ(*it2, 10);
  EXPECT_TRUE((it + 3) == list.end());
  EXPECT_TRUE((it + 10) == list.end());
}

TEST(DLinkedListTest, iterator_minus_equal) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);
  list.push_back(40);

  DLinkedList<int>::Iterator it = list.end();
  it -= 1;
  EXPECT_EQ(*it, 40);

  it -= 2;
  EXPECT_EQ(*it, 20);

  it -= 0;
  EXPECT_EQ(*it, 20);

  it -= 10;
  EXPECT_TRUE(it == list.begin());
  EXPECT_EQ(*it, 10);
}

TEST(DLinkedListTest, iterator_minus) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  DLinkedList<int>::Iterator it = list.end();
  DLinkedList<int>::Iterator it2 = it - 2;

  EXPECT_TRUE(it == list.end());
  EXPECT_EQ(*it2, 20);
  EXPECT_TRUE((it - 3) == list.begin());
  EXPECT_TRUE((it - 10) == list.begin());
}

TEST(DLinkedListTest, iterator_loop_forward) {
  DLinkedList<int> list;
  list.push_back(30);
  list.push_back(20);
  list.push_back(10);

  int expected[] = {30, 20, 10};
  int i = 0;
  for (DLinkedList<int>::Iterator it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(DLinkedListTest, iterator_loop_backward) {
  DLinkedList<int> list;
  list.push_back(30);
  list.push_back(20);
  list.push_back(10);

  int expected[] = {10, 20, 30};
  int i = 0;
  DLinkedList<int>::Iterator it = list.end();
  do {
    --it;
    EXPECT_EQ(*it, expected[i]);
    ++i;
  } while (it != list.begin());
  EXPECT_EQ(i, 3);
}
