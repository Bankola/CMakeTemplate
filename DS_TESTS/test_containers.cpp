// Copyright 2026 Ivan Trushkov

#include <gtest/gtest.h>

#include "../lib_calculator/lexem.h"
#include "../lib_linked_list/llist.h"
#include "../lib_stack_on_list/lstack.h"

TEST(LexemList, PushBackKeepsOrder) {
  LinkedList<Lexem> list;
  list.push_back(Lexem("x", Variable));
  list.push_back(Lexem("+", Operator, DBL_MAX, 1));
  list.push_back(Lexem("2", Constant, 2));

  ASSERT_EQ(list.get_size(), 3u);
  Node<Lexem>* cur = list.get_head();
  EXPECT_EQ(cur->_data.name, "x");
  cur = cur->_next;
  EXPECT_EQ(cur->_data.type, Operator);
  cur = cur->_next;
  EXPECT_DOUBLE_EQ(cur->_data.value, 2);
  EXPECT_EQ(cur->_next, nullptr);
}

TEST(LexemList, CopyIsIndependent) {
  LinkedList<Lexem> a;
  a.push_back(Lexem("x", Variable));
  LinkedList<Lexem> b = a;
  b.push_back(Lexem("y", Variable));
  EXPECT_EQ(a.get_size(), 1u);
  EXPECT_EQ(b.get_size(), 2u);
}

TEST(LexemStack, PopReturnsLastPushed) {
  TStackOnList<Lexem> st;
  st.push(Lexem("(", OpenBrecket));
  st.push(Lexem("+", Operator, DBL_MAX, 1));
  EXPECT_EQ(st.top().name, "+");
  EXPECT_EQ(st.pop().name, "+");
  EXPECT_EQ(st.pop().name, "(");
  EXPECT_TRUE(st.is_empty());
}

TEST(LexemStack, PopFromEmptyThrows) {
  TStackOnList<Lexem> st;
  EXPECT_THROW(st.pop(), std::out_of_range);
  EXPECT_THROW(st.top(), std::out_of_range);
}

TEST(DoubleStack, WorksForCalculation) {
  TStackOnList<double> st;
  st.push(1.5);
  st.push(2.5);
  EXPECT_EQ(st.size(), 2u);
  EXPECT_DOUBLE_EQ(st.pop() + st.pop(), 4.0);
}
