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
