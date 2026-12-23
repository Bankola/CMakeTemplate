// Copyright 2026 Ivan Trushkov

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "../lib_calculator/parser.h"

static std::string names(const LinkedList<Lexem>& list) {
  std::string s;
  for (Node<Lexem>* cur = list.get_head(); cur != nullptr; cur = cur->_next) {
    if (!s.empty()) s += " ";
    s += (cur->_data.type == UnOperator) ? "u-" : cur->_data.name;
  }
  return s;
}

static std::string rpn(const std::string& expr) {
  return names(Parser::to_rpn(Parser::parse(expr), expr));
}

static std::string error_text(const std::string& expr) {
  try {
    Parser::to_rpn(Parser::parse(expr), expr);
  } catch (const std::runtime_error& e) {
    return e.what();
  }
  return "";
}

TEST(ParserParse, EmptyStringGivesEmptyList) {
  EXPECT_TRUE(Parser::parse("").empty());
  EXPECT_TRUE(Parser::parse("   ").empty());
}

TEST(ParserParse, SplitsIntoLexems) {
  LinkedList<Lexem> l = Parser::parse("x_1 + 2.5");
  ASSERT_EQ(l.get_size(), 3u);
  Node<Lexem>* cur = l.get_head();
  EXPECT_EQ(cur->_data.type, Variable);
  EXPECT_EQ(cur->_data.name, "x_1");
  cur = cur->_next;
  EXPECT_EQ(cur->_data.type, Operator);
  cur = cur->_next;
  EXPECT_EQ(cur->_data.type, Constant);
  EXPECT_DOUBLE_EQ(cur->_data.value, 2.5);
}

TEST(ParserParse, SpacesAreIgnored) {
  EXPECT_EQ(Parser::parse("  1+   2 ").get_size(), 3u);
  EXPECT_EQ(Parser::parse("1+2").get_size(), 3u);
}

TEST(ParserParse, IntegerAndRealConstants) {
  EXPECT_DOUBLE_EQ(Parser::parse("42").get_head()->_data.value, 42);
  EXPECT_DOUBLE_EQ(Parser::parse("3.14").get_head()->_data.value, 3.14);
}

TEST(ParserParse, FunctionHasPointerAndPriority) {
  LinkedList<Lexem> l = Parser::parse("sin(x)");
  ASSERT_EQ(l.get_size(), 4u);
  Lexem f = l.get_head()->_data;
  EXPECT_EQ(f.type, Function);
  EXPECT_NE(f.function, nullptr);
}

TEST(ParserParse, AllFunctionNamesAreKnown) {
  const char* funcs[] = {"sin", "cos", "tg", "ctg", "ln", "exp", "abs"};
  for (const char* name : funcs) {
    LinkedList<Lexem> l = Parser::parse(std::string(name) + "(1)");
    EXPECT_EQ(l.get_head()->_data.type, Function) << name;
  }
}

TEST(ParserParse, OperatorPriorities) {
  EXPECT_LT(Parser::parse("+").get_head()->_data.priority,
            Parser::parse("*").get_head()->_data.priority);
  EXPECT_LT(Parser::parse("*").get_head()->_data.priority,
            Parser::parse("^").get_head()->_data.priority);
}

TEST(ParserParse, MinusAtStartIsUnary) {
  EXPECT_EQ(Parser::parse("-x").get_head()->_data.type, UnOperator);
}

TEST(ParserParse, MinusBetweenOperandsIsBinary) {
  EXPECT_EQ(Parser::parse("2-x").get_head()->_next->_data.type, Operator);
  EXPECT_EQ(Parser::parse("(1)-2").get_head()->_next->_next->_next->_data.type,
            Operator);
}

TEST(ParserParse, MinusAfterOperatorOrBracketIsUnary) {
  EXPECT_EQ(Parser::parse("2*-x").get_head()->_next->_next->_data.type,
            UnOperator);
  EXPECT_EQ(Parser::parse("(-x)").get_head()->_next->_data.type, UnOperator);
}

TEST(ParserParse, LexemRemembersPosition) {
  LinkedList<Lexem> l = Parser::parse("12 + x");
  EXPECT_EQ(l.get_head()->_data.pos, 0u);
  EXPECT_EQ(l.get_head()->_next->_data.pos, 3u);
  EXPECT_EQ(l.get_head()->_next->_next->_data.pos, 5u);
}

TEST(ParserParse, TwoDotsInNumberThrows) {
  EXPECT_THROW(Parser::parse("3.14.3"), std::runtime_error);
}

TEST(ParserParse, DotWithoutDigitThrows) {
  EXPECT_THROW(Parser::parse("3."), std::runtime_error);
  EXPECT_THROW(Parser::parse("3.+1"), std::runtime_error);
  EXPECT_THROW(Parser::parse(".5"), std::runtime_error);
}

TEST(ParserParse, WrongFunctionNameThrows) {
  EXPECT_THROW(Parser::parse("Sin(x)"), std::runtime_error);
  EXPECT_THROW(Parser::parse("sinx"), std::runtime_error);
  EXPECT_THROW(Parser::parse("foo(1)"), std::runtime_error);
}

TEST(ParserParse, WrongVariableNameThrows) {
  EXPECT_THROW(Parser::parse("x4"), std::runtime_error);
  EXPECT_THROW(Parser::parse("xy + 1"), std::runtime_error);
  EXPECT_THROW(Parser::parse("x_ + 1"), std::runtime_error);
}

TEST(ParserParse, InvalidCharacterThrows) {
  EXPECT_THROW(Parser::parse("2 $ 3"), std::runtime_error);
  EXPECT_THROW(Parser::parse("2 & 3"), std::runtime_error);
  EXPECT_THROW(Parser::parse("[1]"), std::runtime_error);
}

TEST(ParserParse, ErrorTextHasFunctionNameAndPosition) {
  try {
    Parser::parse("3.14.3");
    FAIL() << "exception expected";
  } catch (const std::runtime_error& e) {
    std::string msg = e.what();
    EXPECT_NE(msg.find("Input expression: 3.14.3"), std::string::npos);
    EXPECT_NE(msg.find("Parser::parse()"), std::string::npos);
    EXPECT_NE(msg.find("at 5 symbol"), std::string::npos);
  }
}

TEST(ParserRpn, PriorityOfOperators) {
  EXPECT_EQ(rpn("1+2*3"), "1 2 3 * +");
  EXPECT_EQ(rpn("1*2+3"), "1 2 * 3 +");
}

TEST(ParserRpn, Brackets) { EXPECT_EQ(rpn("(1+2)*3"), "1 2 + 3 *"); }

TEST(ParserRpn, LeftAssociativity) {
  EXPECT_EQ(rpn("1-2-3"), "1 2 - 3 -");
  EXPECT_EQ(rpn("8/4/2"), "8 4 / 2 /");
}

TEST(ParserRpn, PowerIsRightAssociative) {
  EXPECT_EQ(rpn("2^3^2"), "2 3 2 ^ ^");
}

TEST(ParserRpn, UnaryMinusIsWeakerThanPower) {
  EXPECT_EQ(rpn("-2^2"), "2 2 ^ u-");
}

TEST(ParserRpn, UnaryMinusAfterOperator) {
  EXPECT_EQ(rpn("2*-3"), "2 3 u- *");
  EXPECT_EQ(rpn("2^-1"), "2 1 u- ^");
}

TEST(ParserRpn, FunctionGoesAfterItsArgument) {
  EXPECT_EQ(rpn("sin(x)+1"), "x sin 1 +");
  EXPECT_EQ(rpn("sin(cos(x))"), "x cos sin");
  EXPECT_EQ(rpn("abs(x-17)"), "x 17 - abs");
}

TEST(ParserRpn, ExpressionFromTask) {
  EXPECT_EQ(rpn("x_1 * sin(y + 7) + y * (-abs(x_2 - 17) + 23)"),
            "x_1 y 7 + sin * y x_2 17 - abs u- 23 + * +");
}

TEST(ParserRpn, SingleOperand) { EXPECT_EQ(rpn("x"), "x"); }

TEST(ParserRpn, TwoOperatorsInARowThrow) {
  EXPECT_NE(error_text("2++3"), "");
  EXPECT_NE(error_text("2*+3"), "");
  EXPECT_NE(error_text("2+*3"), "");
  EXPECT_NE(error_text("2*/3"), "");
}

TEST(ParserRpn, OperatorAtStartThrows) {
  EXPECT_NE(error_text("*2"), "");
  EXPECT_NE(error_text("+2"), "");
}

TEST(ParserRpn, OperatorAtEndThrows) {
  EXPECT_NE(error_text("2+"), "");
  EXPECT_NE(error_text("2-"), "");
}

TEST(ParserRpn, EmptyExpressionThrows) {
  EXPECT_NE(error_text(""), "");
  EXPECT_NE(error_text("   "), "");
}

TEST(ParserRpn, UnbalancedBracketsThrow) {
  EXPECT_NE(error_text("(2+3"), "");
  EXPECT_NE(error_text("2+3)"), "");
  EXPECT_NE(error_text("((1)"), "");
}

TEST(ParserRpn, EmptyBracketsThrow) {
  EXPECT_NE(error_text("()"), "");
  EXPECT_NE(error_text("sin()"), "");
}

TEST(ParserRpn, FunctionWithoutBracketThrows) {
  EXPECT_NE(error_text("sin 2"), "");
  EXPECT_NE(error_text("sin"), "");
}

TEST(ParserRpn, TwoOperandsInARowThrow) {
  EXPECT_NE(error_text("2 3"), "");
  EXPECT_NE(error_text("x y"), "");
  EXPECT_NE(error_text("2x"), "");
}

TEST(ParserRpn, MissingOperatorBeforeBracketThrows) {
  EXPECT_NE(error_text("2(3)"), "");
  EXPECT_NE(error_text("(1)(2)"), "");
}

TEST(ParserRpn, ErrorTextFromTask) {
  std::string msg = error_text("x + y * (x^2 - 16*)x");
  EXPECT_NE(msg.find("Parser::to_rpn()"), std::string::npos);
  EXPECT_NE(msg.find("at 19 symbol"), std::string::npos);
}
