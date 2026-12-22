// Copyright 2026 Ivan Trushkov

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "../lib_calculator/mymath.h"

static void expect_close(double mine, double expected) {
  double eps = 1e-9 * std::max(1.0, std::fabs(expected));
  EXPECT_NEAR(mine, expected, eps);
}

TEST(MyMath, AbsOfNegativeIsPositive) {
  EXPECT_DOUBLE_EQ(mymath::my_abs(-3.5), 3.5);
}

TEST(MyMath, AbsOfPositiveAndZeroDoNotChange) {
  EXPECT_DOUBLE_EQ(mymath::my_abs(2.0), 2.0);
  EXPECT_DOUBLE_EQ(mymath::my_abs(0.0), 0.0);
}

TEST(MyMath, SinKnownValues) {
  expect_close(mymath::my_sin(0), 0);
  expect_close(mymath::my_sin(3.14159265358979 / 2), 1);
  expect_close(mymath::my_sin(1), std::sin(1.0));
}

TEST(MyMath, SinMatchesStdOnDifferentArguments) {
  double args[] = {-10, -3, -1, 0.5, 2, 3.14, 7, 100};
  for (double x : args) expect_close(mymath::my_sin(x), std::sin(x));
}

TEST(MyMath, CosKnownValues) {
  expect_close(mymath::my_cos(0), 1);
  expect_close(mymath::my_cos(3.14159265358979), -1);
  expect_close(mymath::my_cos(1), std::cos(1.0));
}

TEST(MyMath, CosMatchesStdOnDifferentArguments) {
  double args[] = {-10, -3, -1, 0.5, 2, 3.14, 7, 100};
  for (double x : args) expect_close(mymath::my_cos(x), std::cos(x));
}

TEST(MyMath, TgMatchesStd) {
  double args[] = {-1, 0, 0.5, 1, 2};
  for (double x : args) expect_close(mymath::my_tg(x), std::tan(x));
}

TEST(MyMath, CtgMatchesStd) {
  double args[] = {-1, 0.5, 1, 2};
  for (double x : args) expect_close(mymath::my_ctg(x), 1.0 / std::tan(x));
}

TEST(MyMath, TgAtPiHalfThrows) {
  EXPECT_THROW(mymath::my_tg(3.14159265358979323846 / 2), std::domain_error);
}

TEST(MyMath, CtgAtZeroThrows) {
  EXPECT_THROW(mymath::my_ctg(0), std::domain_error);
}

TEST(MyMath, ExpMatchesStd) {
  double args[] = {-5, -1, 0, 0.3, 1, 2.5, 10};
  for (double x : args) expect_close(mymath::my_exp(x), std::exp(x));
}

TEST(MyMath, ExpOfTooLargeArgumentThrows) {
  EXPECT_THROW(mymath::my_exp(1000), std::domain_error);
}

TEST(MyMath, LnMatchesStd) {
  double args[] = {0.001, 0.5, 1, 2, 2.718281828, 10, 12345, 1e10};
  for (double x : args) expect_close(mymath::my_ln(x), std::log(x));
}

TEST(MyMath, LnOfOneIsZero) { EXPECT_DOUBLE_EQ(mymath::my_ln(1), 0); }

TEST(MyMath, LnOfZeroOrNegativeThrows) {
  EXPECT_THROW(mymath::my_ln(0), std::domain_error);
  EXPECT_THROW(mymath::my_ln(-1), std::domain_error);
}

TEST(MyMath, ExpAndLnAreInverse) {
  expect_close(mymath::my_ln(mymath::my_exp(1.7)), 1.7);
}

TEST(MyMath, SinSquaredPlusCosSquaredIsOne) {
  double x = 2.3;
  double s = mymath::my_sin(x);
  double c = mymath::my_cos(x);
  expect_close(s * s + c * c, 1);
}
