// Copyright 2026 Ivan Trushkov
#include <gtest/gtest.h>

#include "../lib_linked_list/llist.h"

TEST(LinkedListTest, init_constructor) {
  LinkedList<int> list;

  EXPECT_EQ(list.get_size(), 0);
  EXPECT_EQ(list.get_head(), nullptr);
}

TEST(LinkedListTest, push_front) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(11);
  list.push_front(12);

  EXPECT_EQ(list.get_size(), 3);

  Node<int>* cur = list.get_head();
  EXPECT_EQ(cur->_data, 12);
  cur = cur->_next;
  EXPECT_EQ(cur->_data, 11);
  cur = cur->_next;
  EXPECT_EQ(cur->_data, 10);
  EXPECT_EQ(cur->_next, nullptr);
}

TEST(LinkedListTest, pop_front) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  list.pop_front();
  EXPECT_EQ(list.get_size(), 1);
  EXPECT_EQ(list.get_head()->_data, 10);
  EXPECT_EQ(list.get_head()->_next, nullptr);

  list.pop_front();
  EXPECT_EQ(list.get_size(), 0);
  EXPECT_EQ(list.get_head(), nullptr);

  EXPECT_NO_THROW(list.pop_front());
  EXPECT_EQ(list.get_size(), 0);
}

TEST(LinkedListTest, iterator_begin_end_empty) {
  LinkedList<int> list;

  EXPECT_TRUE(list.begin() == list.end());
}

TEST(LinkedListTest, iterator_begin_not_end) {
  LinkedList<int> list;
  list.push_front(10);

  EXPECT_TRUE(list.begin() != list.end());
}

TEST(LinkedListTest, iterator_dereference) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  LinkedList<int>::Iterator it = list.begin();
  EXPECT_EQ(*it, 20);
}

TEST(LinkedListTest, iterator_dereference_modify) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  LinkedList<int>::Iterator it = list.begin();
  *it = 99;

  EXPECT_EQ(*it, 99);
  EXPECT_EQ(list.get_head()->_data, 99);
  EXPECT_EQ(list.get_head()->_next->_data, 10);
}

TEST(LinkedListTest, iterator_assignment) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  LinkedList<int>::Iterator it1 = list.begin();
  LinkedList<int>::Iterator it2 = list.end();
  it2 = it1;

  EXPECT_TRUE(it1 == it2);
  EXPECT_EQ(*it2, 20);
}

TEST(LinkedListTest, iterator_equal_not_equal) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  LinkedList<int>::Iterator it1 = list.begin();
  LinkedList<int>::Iterator it2 = list.begin();
  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);

  ++it2;
  EXPECT_FALSE(it1 == it2);
  EXPECT_TRUE(it1 != it2);
}

TEST(LinkedListTest, iterator_prefix_increment) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  LinkedList<int>::Iterator it = list.begin();
  LinkedList<int>::Iterator res = ++it;

  EXPECT_EQ(*it, 20);
  EXPECT_EQ(*res, 20);
  EXPECT_TRUE(res == it);
}

TEST(LinkedListTest, iterator_postfix_increment) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  LinkedList<int>::Iterator it = list.begin();
  LinkedList<int>::Iterator res = it++;

  EXPECT_EQ(*res, 30);
  EXPECT_EQ(*it, 20);
}

TEST(LinkedListTest, iterator_increment_to_end) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);

  LinkedList<int>::Iterator it = list.begin();
  ++it;
  ++it;

  EXPECT_TRUE(it == list.end());
  EXPECT_NO_THROW(++it);
  EXPECT_TRUE(it == list.end());
}

TEST(LinkedListTest, iterator_plus_equal) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);
  list.push_front(40);

  LinkedList<int>::Iterator it = list.begin();
  it += 2;
  EXPECT_EQ(*it, 20);

  it += 0;
  EXPECT_EQ(*it, 20);

  it += 5;
  EXPECT_TRUE(it == list.end());
}

TEST(LinkedListTest, iterator_plus) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  LinkedList<int>::Iterator it = list.begin();
  LinkedList<int>::Iterator it2 = it + 2;

  EXPECT_EQ(*it, 30);
  EXPECT_EQ(*it2, 10);
  EXPECT_TRUE((it + 3) == list.end());
  EXPECT_TRUE((it + 10) == list.end());
}

TEST(LinkedListTest, iterator_loop) {
  LinkedList<int> list;
  list.push_front(10);
  list.push_front(20);
  list.push_front(30);

  int expected[] = {30, 20, 10};
  int i = 0;
  for (LinkedList<int>::Iterator it = list.begin(); it != list.end(); ++it) {
    EXPECT_EQ(*it, expected[i]);
    ++i;
  }
  EXPECT_EQ(i, 3);
}

TEST(LinkedListTest, push_back) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  EXPECT_EQ(list.get_size(), 3u);
  EXPECT_EQ(list.get_head()->_data, 1);
  EXPECT_EQ(list.get_tail()->_data, 3);
  EXPECT_EQ(list.get_tail()->_next, nullptr);
}

TEST(LinkedListTest, tail_after_push_front_and_pop_front) {
  LinkedList<int> list;
  list.push_front(1);
  EXPECT_EQ(list.get_head(), list.get_tail());

  list.pop_front();
  EXPECT_EQ(list.get_tail(), nullptr);
  EXPECT_TRUE(list.empty());

  list.push_back(2);
  EXPECT_EQ(list.get_head(), list.get_tail());
}

TEST(LinkedListTest, clear) {
  LinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.clear();

  EXPECT_EQ(list.get_size(), 0u);
  EXPECT_EQ(list.get_head(), nullptr);
  EXPECT_EQ(list.get_tail(), nullptr);
}

TEST(LinkedListTest, copy_constructor_and_assignment) {
  LinkedList<int> a;
  a.push_back(1);
  a.push_back(2);

  LinkedList<int> b(a);
  *b.begin() = 100;
  EXPECT_EQ(a.get_head()->_data, 1);
  EXPECT_NE(a.get_head(), b.get_head());

  LinkedList<int> c;
  c.push_back(9);
  c = a;
  c.pop_front();
  EXPECT_EQ(a.get_size(), 2u);
  EXPECT_EQ(c.get_size(), 1u);
  EXPECT_EQ(c.get_tail()->_data, 2);
}
