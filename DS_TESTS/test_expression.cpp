// Copyright 2026 Ivan Trushkov

#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>
#include <string>

#include "../lib_calculator/expression.h"

static double calc(const std::string& s) {
  Expression e;
  e.set_expression(s);
  return e.calculate();
}

TEST(Expression, EmptyAtStart) {
  Expression e;
  EXPECT_FALSE(e.has_expression());
  EXPECT_TRUE(e.variables().empty());
}

TEST(Expression, CalculateWithoutExpressionThrows) {
  Expression e;
  EXPECT_THROW(e.calculate(), std::logic_error);
}

TEST(Expression, SetExpressionRemembersSource) {
  Expression e;
  e.set_expression("1 + 2");
  EXPECT_TRUE(e.has_expression());
  EXPECT_EQ(e.source(), "1 + 2");
}

TEST(Expression, FourOperations) {
  EXPECT_DOUBLE_EQ(calc("1+2"), 3);
  EXPECT_DOUBLE_EQ(calc("5-7"), -2);
  EXPECT_DOUBLE_EQ(calc("3*4"), 12);
  EXPECT_DOUBLE_EQ(calc("10/4"), 2.5);
}

TEST(Expression, Priorities) {
  EXPECT_DOUBLE_EQ(calc("1+2*3"), 7);
  EXPECT_DOUBLE_EQ(calc("(1+2)*3"), 9);
  EXPECT_DOUBLE_EQ(calc("2*3+4*5"), 26);
}

TEST(Expression, LeftAssociativity) {
  EXPECT_DOUBLE_EQ(calc("10-4-3"), 3);
  EXPECT_DOUBLE_EQ(calc("100/10/2"), 5);
}

TEST(Expression, Power) {
  EXPECT_DOUBLE_EQ(calc("2^10"), 1024);
  EXPECT_DOUBLE_EQ(calc("2^3^2"), 512);
  EXPECT_DOUBLE_EQ(calc("2^-1"), 0.5);
}

TEST(Expression, UnaryMinus) {
  EXPECT_DOUBLE_EQ(calc("-5"), -5);
  EXPECT_DOUBLE_EQ(calc("-2^2"), -4);
  EXPECT_DOUBLE_EQ(calc("2--3"), 5);
  EXPECT_DOUBLE_EQ(calc("-(1+2)"), -3);
  EXPECT_DOUBLE_EQ(calc("3*-2"), -6);
}

TEST(Expression, RealNumbers) {
  EXPECT_DOUBLE_EQ(calc("0.5+0.25"), 0.75);
  EXPECT_NEAR(calc("3.14*2"), 6.28, 1e-12);
}

TEST(Expression, NestedBrackets) {
  EXPECT_DOUBLE_EQ(calc("((1+2)*(3+4))"), 21);
}

TEST(Expression, Functions) {
  EXPECT_NEAR(calc("sin(0)"), 0, 1e-12);
  EXPECT_NEAR(calc("cos(0)"), 1, 1e-12);
  EXPECT_NEAR(calc("tg(0)"), 0, 1e-12);
  EXPECT_NEAR(calc("ctg(1)"), 1.0 / std::tan(1.0), 1e-9);
  EXPECT_NEAR(calc("exp(0)"), 1, 1e-12);
  EXPECT_NEAR(calc("ln(1)"), 0, 1e-12);
  EXPECT_DOUBLE_EQ(calc("abs(-5)"), 5);
}

TEST(Expression, NestedFunctions) {
  EXPECT_NEAR(calc("sin(cos(0))"), std::sin(1.0), 1e-9);
  EXPECT_DOUBLE_EQ(calc("abs(abs(-3)-10)"), 7);
}

TEST(Expression, FunctionInsideArithmetic) {
  EXPECT_NEAR(calc("2*sin(1)+1"), 2 * std::sin(1.0) + 1, 1e-9);
}

TEST(Expression, VariablesAreCollectedWithoutRepeats) {
  Expression e;
  e.set_expression("x + x * y");
  ASSERT_EQ(e.variables().size(), 2u);
  EXPECT_EQ(e.variables()[0].first, "x");
  EXPECT_EQ(e.variables()[1].first, "y");
}

TEST(Expression, VariablesHaveNoValueAtFirst) {
  Expression e;
  e.set_expression("x");
  EXPECT_TRUE(std::isnan(e.variables()[0].second));
}

TEST(Expression, CalculateWithVariables) {
  Expression e;
  e.set_expression("x*y+1");
  e.set_variable("x", 3);
  e.set_variable("y", 4);
  EXPECT_DOUBLE_EQ(e.calculate(), 13);
}

TEST(Expression, VariableCanBeChanged) {
  Expression e;
  e.set_expression("x*2");
  e.set_variable("x", 1);
  EXPECT_DOUBLE_EQ(e.calculate(), 2);
  e.set_variable("x", 10);
  EXPECT_DOUBLE_EQ(e.calculate(), 20);
}

TEST(Expression, ExpressionFromTask) {
  Expression e;
  e.set_expression("x_1 * sin(y + 7) + y * (-abs(x_2 - 17) + 23)");
  e.set_variable("x_1", 2);
  e.set_variable("y", 3);
  e.set_variable("x_2", 20);
  double expected = 2 * std::sin(3 + 7) + 3 * (-std::fabs(20 - 17) + 23);
  EXPECT_NEAR(e.calculate(), expected, 1e-9);
}

TEST(Expression, NewExpressionReplacesVariables) {
  Expression e;
  e.set_expression("x + 1");
  e.set_expression("y + 1");
  ASSERT_EQ(e.variables().size(), 1u);
  EXPECT_EQ(e.variables()[0].first, "y");
}

TEST(Expression, SetUnknownVariableThrows) {
  Expression e;
  e.set_expression("x + 1");
  EXPECT_THROW(e.set_variable("z", 1), std::invalid_argument);
}

TEST(Expression, VariableWithoutValueThrows) {
  Expression e;
  e.set_expression("x + 1");
  EXPECT_THROW(e.calculate(), std::runtime_error);
}

TEST(Expression, DivisionByZeroThrows) {
  EXPECT_THROW(calc("1/0"), std::domain_error);
  Expression e;
  e.set_expression("1/(x-x)");
  e.set_variable("x", 5);
  EXPECT_THROW(e.calculate(), std::domain_error);
}

TEST(Expression, FunctionDomainErrorsThrow) {
  EXPECT_THROW(calc("ln(0-1)"), std::domain_error);
  EXPECT_THROW(calc("ctg(0)"), std::domain_error);
}

TEST(Expression, NegativeBaseWithFractionalPowerThrows) {
  EXPECT_THROW(calc("(0-8)^0.5"), std::domain_error);
}

TEST(Expression, SyntaxErrorThrowsOnSet) {
  Expression e;
  EXPECT_THROW(e.set_expression("2 ++ 3"), std::runtime_error);
  EXPECT_THROW(e.set_expression("3.14.3"), std::runtime_error);
  EXPECT_THROW(e.set_expression("(1+2"), std::runtime_error);
}

TEST(Expression, FailedSetKeepsOldExpression) {
  Expression e;
  e.set_expression("1+2");
  EXPECT_THROW(e.set_expression("1+"), std::runtime_error);
  EXPECT_EQ(e.source(), "1+2");
  EXPECT_DOUBLE_EQ(e.calculate(), 3);
}

TEST(Expression, RpnString) {
  Expression e;
  e.set_expression("1+2*3");
  EXPECT_EQ(e.rpn_string(), "1 2 3 * + ");
}

TEST(Expression, CopyIsIndependent) {
  Expression a;
  a.set_expression("x+1");
  a.set_variable("x", 1);
  Expression b = a;
  b.set_variable("x", 100);
  EXPECT_DOUBLE_EQ(a.calculate(), 2);
  EXPECT_DOUBLE_EQ(b.calculate(), 101);
}
