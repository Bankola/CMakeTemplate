// Copyright 2026 Ivan Trushkov
#include <gtest/gtest.h>

#include <cstddef>
#include <random>
#include <stdexcept>
#include <vector>

#include "../lib_multistack/multistack.h"

TEST(MultiStackInit, AllStacksAreEmpty) {
  MultiStack<int> ms(3, 14);
  EXPECT_EQ(ms.stacks_count(), 3u);
  EXPECT_EQ(ms.total_size(), 14u);
  for (std::size_t i = 0; i < 3; ++i) {
    EXPECT_TRUE(ms.is_empty(i));
    EXPECT_EQ(ms.size(i), 0u);
  }
  EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackInit, ZeroStacksThrows) {
  EXPECT_THROW(MultiStack<int>(0, 10), std::invalid_argument);
}

TEST(MultiStackIndex, WrongIndexThrows) {
  MultiStack<int> ms(2, 4);
  EXPECT_THROW(ms.push(2, 1), std::out_of_range);
  EXPECT_THROW(ms.pop(2), std::out_of_range);
  EXPECT_THROW(ms.top(2), std::out_of_range);
  EXPECT_THROW(ms.is_empty(2), std::out_of_range);
  EXPECT_THROW(ms.size(2), std::out_of_range);
}

TEST(MultiStackPush, PushMakesStackNonEmpty) {
  MultiStack<int> ms(3, 9);
  ms.push(1, 42);
  EXPECT_TRUE(ms.is_empty(0));
  EXPECT_FALSE(ms.is_empty(1));
  EXPECT_TRUE(ms.is_empty(2));
  EXPECT_EQ(ms.size(1), 1u);
}

TEST(MultiStackTop, TopReturnsLastPushedAndKeepsIt) {
  MultiStack<int> ms(2, 6);
  ms.push(0, 10);
  ms.push(0, 20);
  EXPECT_EQ(ms.top(0), 20);
  EXPECT_EQ(ms.top(0), 20);
  EXPECT_EQ(ms.size(0), 2u);
}

TEST(MultiStackTop, TopIsWritable) {
  MultiStack<int> ms(2, 6);
  ms.push(1, 5);
  ms.top(1) = 10;
  EXPECT_EQ(ms.top(1), 10);
}

TEST(MultiStackTop, TopOnEmptyThrows) {
  MultiStack<int> ms(2, 6);
  EXPECT_THROW(ms.top(0), std::out_of_range);
}

TEST(MultiStackTop, ConstTopWorks) {
  MultiStack<int> ms(2, 6);
  ms.push(0, 3);
  const MultiStack<int>& cms = ms;
  EXPECT_EQ(cms.top(0), 3);
}

TEST(MultiStackPop, PopReturnsInLifoOrder) {
  MultiStack<int> ms(2, 6);
  ms.push(0, 1);
  ms.push(0, 2);
  ms.push(0, 3);
  EXPECT_EQ(ms.pop(0), 3);
  EXPECT_EQ(ms.pop(0), 2);
  EXPECT_EQ(ms.pop(0), 1);
  EXPECT_TRUE(ms.is_empty(0));
}

TEST(MultiStackPop, PopOnEmptyThrows) {
  MultiStack<int> ms(2, 6);
  EXPECT_THROW(ms.pop(1), std::out_of_range);
}

TEST(MultiStackIsolation, StacksDoNotAffectEachOther) {
  MultiStack<int> ms(3, 9);
  ms.push(0, 1);
  ms.push(1, 2);
  ms.push(2, 3);
  EXPECT_EQ(ms.top(0), 1);
  EXPECT_EQ(ms.top(1), 2);
  EXPECT_EQ(ms.top(2), 3);
  EXPECT_EQ(ms.pop(1), 2);
  EXPECT_EQ(ms.top(0), 1);
  EXPECT_EQ(ms.top(2), 3);
}

TEST(MultiStackRepack, ScenarioFromTask) {
  MultiStack<int> ms(3, 14);
  ms.push(0, 3);
  ms.push(0, 7);
  ms.push(2, 4);
  ms.push(2, 9);
  ms.push(2, 8);
  ms.push(2, 4);
  ms.pop(0);
  ms.push(0, 4);
  ms.push(2, 5);

  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_EQ(ms.size(1), 0u);
  EXPECT_EQ(ms.size(2), 5u);

  EXPECT_EQ(ms.pop(2), 5);
  EXPECT_EQ(ms.pop(2), 4);
  EXPECT_EQ(ms.pop(2), 8);
  EXPECT_EQ(ms.pop(2), 9);
  EXPECT_EQ(ms.pop(2), 4);
  EXPECT_EQ(ms.pop(0), 4);
  EXPECT_EQ(ms.pop(0), 3);
}

TEST(MultiStackRepack, SingleStackCanTakeAllMemory) {
  MultiStack<int> ms(3, 14);
  for (int i = 0; i < 14; ++i) {
    ms.push(1, i);
  }
  EXPECT_TRUE(ms.is_full());
  for (int i = 13; i >= 0; --i) {
    EXPECT_EQ(ms.pop(1), i);
  }
}

TEST(MultiStackRepack, LastStackCanTakeAllMemory) {
  MultiStack<int> ms(3, 14);
  for (int i = 0; i < 14; ++i) {
    ms.push(2, i);
  }
  EXPECT_TRUE(ms.is_full());
  EXPECT_EQ(ms.top(2), 13);
}

TEST(MultiStackRepack, FirstStackCanTakeAllMemory) {
  MultiStack<int> ms(3, 14);
  for (int i = 0; i < 14; ++i) {
    ms.push(0, i);
  }
  EXPECT_TRUE(ms.is_full());
  EXPECT_EQ(ms.top(0), 13);
}

TEST(MultiStackRepack, RepackKeepsDataOfOtherStacks) {
  MultiStack<int> ms(3, 12);
  for (int i = 0; i < 4; ++i) {
    ms.push(0, 100 + i);
    ms.push(1, 200 + i);
    ms.push(2, 300 + i);
  }
  EXPECT_TRUE(ms.is_full());
  for (int i = 3; i >= 0; --i) {
    EXPECT_EQ(ms.pop(0), 100 + i);
    EXPECT_EQ(ms.pop(1), 200 + i);
    EXPECT_EQ(ms.pop(2), 300 + i);
  }
}

TEST(MultiStackOverflow, PushToFullMemoryThrows) {
  MultiStack<int> ms(2, 3);
  ms.push(0, 1);
  ms.push(0, 2);
  ms.push(1, 3);
  EXPECT_TRUE(ms.is_full());
  EXPECT_THROW(ms.push(0, 4), std::out_of_range);
  EXPECT_THROW(ms.push(1, 4), std::out_of_range);
}

TEST(MultiStackOverflow, PopFreesSpaceForOtherStack) {
  MultiStack<int> ms(2, 2);
  ms.push(0, 1);
  ms.push(1, 2);
  EXPECT_THROW(ms.push(0, 3), std::out_of_range);
  ms.pop(1);
  EXPECT_FALSE(ms.is_full());
  ms.push(0, 3);
  EXPECT_EQ(ms.top(0), 3);
}

TEST(MultiStackEdge, MoreStacksThanMemory) {
  MultiStack<int> ms(5, 3);
  ms.push(4, 1);
  ms.push(4, 2);
  ms.push(0, 3);
  EXPECT_TRUE(ms.is_full());
  EXPECT_EQ(ms.pop(4), 2);
  EXPECT_EQ(ms.pop(4), 1);
  EXPECT_EQ(ms.pop(0), 3);
}

TEST(MultiStackEdge, WorksWithDouble) {
  MultiStack<double> ms(2, 4);
  ms.push(0, 1.5);
  ms.push(1, 2.5);
  EXPECT_DOUBLE_EQ(ms.top(0), 1.5);
  EXPECT_DOUBLE_EQ(ms.top(1), 2.5);
}

TEST(MultiStackRandom, MatchesReferenceImplementation) {
  const std::size_t n = 4;
  const std::size_t memory = 40;
  MultiStack<int> ms(n, memory);
  std::vector<std::vector<int>> ref(n);
  std::mt19937 gen(12345);
  std::size_t total = 0;

  for (int step = 0; step < 20000; ++step) {
    const std::size_t index = gen() % n;
    if (gen() % 2 == 0) {
      if (total == memory) {
        EXPECT_THROW(ms.push(index, step), std::out_of_range);
      } else {
        ms.push(index, step);
        ref[index].push_back(step);
        ++total;
      }
    } else {
      if (ref[index].empty()) {
        EXPECT_THROW(ms.pop(index), std::out_of_range);
      } else {
        EXPECT_EQ(ms.pop(index), ref[index].back());
        ref[index].pop_back();
        --total;
      }
    }
    for (std::size_t i = 0; i < n; ++i) {
      ASSERT_EQ(ms.size(i), ref[i].size());
      if (!ref[i].empty()) {
        ASSERT_EQ(ms.top(i), ref[i].back());
      }
    }
  }
}

TEST(MultiStackCopy, CopyConstructorCopiesElements) {
  MultiStack<int> a(3, 9);
  a.push(0, 1);
  a.push(2, 2);
  a.push(2, 3);
  MultiStack<int> b(a);
  EXPECT_EQ(b.size(0), 1u);
  EXPECT_EQ(b.size(1), 0u);
  EXPECT_EQ(b.pop(2), 3);
  EXPECT_EQ(b.pop(2), 2);
  EXPECT_EQ(b.pop(0), 1);
}

TEST(MultiStackCopy, CopyIsIndependent) {
  MultiStack<int> a(2, 6);
  a.push(0, 1);
  MultiStack<int> b(a);
  b.push(0, 2);
  EXPECT_EQ(a.size(0), 1u);
  EXPECT_EQ(a.top(0), 1);
  EXPECT_EQ(b.top(0), 2);
}

TEST(MultiStackCopy, CopyAssignmentReplacesContent) {
  MultiStack<int> a(3, 9);
  a.push(1, 7);
  a.push(1, 8);
  MultiStack<int> b(2, 4);
  b.push(0, 99);
  b = a;
  EXPECT_EQ(b.stacks_count(), 3u);
  EXPECT_EQ(b.total_size(), 9u);
  EXPECT_EQ(b.pop(1), 8);
  EXPECT_EQ(b.pop(1), 7);
  EXPECT_TRUE(b.is_empty(1));
}

TEST(MultiStackCopy, SelfAssignmentSafe) {
  MultiStack<int> a(2, 6);
  a.push(1, 5);
  a = a;
  EXPECT_EQ(a.top(1), 5);
}
