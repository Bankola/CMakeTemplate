// Copyright 2026 Ivan Trushkov
#include <gtest/gtest.h>

#include "../lib_disjoint_set_union/dsu.h"

TEST(DSUConstructors, InitConstructor) {
  DSU a(4);
  size_t expected_data[] = {0, 1, 2, 3};
  size_t expected_rank[] = {0, 0, 0, 0};
  const size_t* actual_data = a.get_data();
  const size_t* actual_rank = a.get_rank();

  EXPECT_EQ(a.get_size(), 4);
  for (size_t i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(actual_data[i], expected_data[i]);
    EXPECT_EQ(actual_rank[i], expected_rank[i]);
  }
}

TEST(DSUFind, FindWithWrongSize) {
  DSU a(4);

  EXPECT_ANY_THROW(a.find(15));
  EXPECT_ANY_THROW(a.find(0));
}

TEST(DSUFind, BaseFind) {
  DSU a(4);

  EXPECT_EQ(a.find(3), 3);
  EXPECT_EQ(a.find(2), 2);
  EXPECT_EQ(a.find(1), 1);
}

TEST(DSUUnions, BaseUnions) {
  DSU a(4);
  a.unions(1, 2);
  size_t expected_data[] = {0, 0, 2, 3};
  size_t expected_rank[] = {1, 0, 0, 0};
  const size_t* actual_data = a.get_data();
  const size_t* actual_rank = a.get_rank();

  for (int i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(expected_data[i], actual_data[i]);
    EXPECT_EQ(expected_rank[i], actual_rank[i]);
  }
}

TEST(DSUFind, FindAfterUnions) {
  DSU a(4);
  a.unions(1, 2);

  EXPECT_EQ(a.find(1), 1);
  EXPECT_EQ(a.find(2), 1);
  EXPECT_EQ(a.find(3), 3);
  EXPECT_EQ(a.find(4), 4);
}

TEST(DSUUnions, ManyUnions) {
  DSU a(4);
  a.unions(1, 2);
  a.unions(2, 3);
  size_t expected_data[] = {0, 0, 0, 3};
  size_t expected_rank[] = {1, 0, 0, 0};
  const size_t* actual_data = a.get_data();
  const size_t* actual_rank = a.get_rank();

  for (int i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(expected_data[i], actual_data[i]);
    EXPECT_EQ(expected_rank[i], actual_rank[i]);
  }
}

TEST(DSUUnions, DifficultUnions) {
  DSU a(6);
  a.unions(1, 2);
  a.unions(2, 3);
  a.unions(4, 5);
  a.unions(5, 6);
  size_t expected_data[] = {0, 0, 0, 3, 3, 3};
  size_t expected_rank[] = {1, 0, 0, 1, 0, 0};
  const size_t* actual_data = a.get_data();
  const size_t* actual_rank = a.get_rank();

  for (int i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(expected_data[i], actual_data[i]);
    EXPECT_EQ(expected_rank[i], actual_rank[i]);
  }
}

TEST(DSUUnions, UnionOfUnions) {
  DSU a(6);
  a.unions(1, 2);
  a.unions(2, 3);
  a.unions(4, 5);
  a.unions(5, 6);
  a.unions(1, 4);
  size_t expected_data[] = {0, 0, 0, 0, 3, 3};
  size_t expected_rank[] = {2, 0, 0, 1, 0, 0};
  const size_t* actual_data = a.get_data();
  const size_t* actual_rank = a.get_rank();

  for (int i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(expected_data[i], actual_data[i]);
    EXPECT_EQ(expected_rank[i], actual_rank[i]);
  }
}

TEST(DSUFind, FindOfUnionsOfUnions) {
  DSU a(6);
  a.unions(1, 2);
  a.unions(2, 3);
  a.unions(4, 5);
  a.unions(5, 6);
  a.unions(1, 4);

  for (int i = 1; i < a.get_size(); i++) {
    EXPECT_EQ(a.find(i), 1);
  }
}

TEST(DSUUnions, UnionsWrongArgument) {
  DSU a(4);

  EXPECT_ANY_THROW(a.unions(0, 1));
  EXPECT_ANY_THROW(a.unions(1, 0));
  EXPECT_ANY_THROW(a.unions(5, 1));
  EXPECT_ANY_THROW(a.unions(1, 5));
}

TEST(DSUUnions, UnionAlreadyConnected) {
  DSU a(4);
  a.unions(1, 2);
  a.unions(1, 2);
  size_t expected_data[] = {0, 0, 2, 3};
  size_t expected_rank[] = {1, 0, 0, 0};
  const size_t* actual_data = a.get_data();
  const size_t* actual_rank = a.get_rank();

  for (int i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(expected_data[i], actual_data[i]);
    EXPECT_EQ(expected_rank[i], actual_rank[i]);
  }
}

TEST(DSUFind, PathCompression) {
  DSU a(4);
  a.unions(1, 2);
  a.unions(2, 3);
  a.unions(3, 4);

  EXPECT_EQ(a.find(4), 1);

  size_t expected_data[] = {0, 0, 0, 0};
  const size_t* actual_data = a.get_data();
  for (int i = 0; i < a.get_size(); i++) {
    EXPECT_EQ(expected_data[i], actual_data[i]);
  }
}
