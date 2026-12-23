
// Copyright 2026 Ivan Trushkov

#include "../lib_calculator/parser.h"

#include <cctype>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include "../lib_calculator/mymath.h"
#include "../lib_stack_on_list/lstack.h"

const int START = 0;
const int INT_PART = 1;
const int AFTER_DOT = 2;
const int FRAC_PART = 3;
const int IDENT = 4;

const int PRIO_PLUS = 1;
const int PRIO_MUL = 2;
const int PRIO_UNARY = 3;
const int PRIO_POW = 4;

static void error(const std::string& func, const std::string& expr, int pos,
                  const std::string& msg) {
  std::string prefix = "Input expression: ";
  std::string text = prefix + expr + "\n";
  text += std::string(prefix.size() + pos, ' ') + "^\n";
  text += "Error in function '" + func + "' at " + std::to_string(pos + 1) +
          " symbol: " + msg;
  throw std::runtime_error(text);
}

static bool is_variable(const std::string& s) {
  if (s.size() == 1) return std::isalpha(s[0]);
  if (s.size() < 3 || !std::isalpha(s[0]) || s[1] != '_') return false;
  for (size_t i = 2; i < s.size(); i++) {
    if (!std::isdigit(s[i])) return false;
  }
  return true;
}

LinkedList<Lexem> Parser::parse(const std::string& expr) {
  LinkedList<Lexem> res;
  int state = START;
  int begin = 0;
  int n = expr.size();

  for (int i = 0; i <= n; i++) {
    char c = '\0';
    if (i < n) c = expr[i];

    if (state == START) {
      if (c == '\0' || c == ' ' || c == '\t') {
        continue;
      } else if (std::isdigit(c)) {
        state = INT_PART;
        begin = i;
      } else if (std::isalpha(c)) {
        state = IDENT;
        begin = i;
      } else if (c == '.') {
        error("Parser::parse()", expr, i, "number must start with a digit");
      } else if (c == '(') {
        res.push_back(Lexem("(", OpenBrecket, DBL_MAX, -1, nullptr, i));
      } else if (c == ')') {
        res.push_back(Lexem(")", ClosedBrecket, DBL_MAX, -1, nullptr, i));
      } else if (c == '+') {
        res.push_back(Lexem("+", Operator, DBL_MAX, PRIO_PLUS, nullptr, i));
      } else if (c == '*' || c == '/') {
        res.push_back(
            Lexem(std::string(1, c), Operator, DBL_MAX, PRIO_MUL, nullptr, i));
      } else if (c == '^') {
        res.push_back(Lexem("^", Operator, DBL_MAX, PRIO_POW, nullptr, i));
      } else if (c == '-') {
        Node<Lexem>* last = res.get_tail();
        if (last != nullptr &&
            (last->_data.type == Constant || last->_data.type == Variable ||
             last->_data.type == ClosedBrecket)) {
          res.push_back(Lexem("-", Operator, DBL_MAX, PRIO_PLUS, nullptr, i));
        } else {
          res.push_back(
              Lexem("-", UnOperator, DBL_MAX, PRIO_UNARY, nullptr, i));
        }
      } else {
        error("Parser::parse()", expr, i,
              std::string("invalid character '") + c + "'");
      }
    } else if (state == INT_PART) {
      if (std::isdigit(c)) {
      } else if (c == '.') {
        state = AFTER_DOT;
      } else {
        std::string t = expr.substr(begin, i - begin);
        res.push_back(
            Lexem(t, Constant, std::atof(t.c_str()), -1, nullptr, begin));
        state = START;
        i--;
      }
    } else if (state == AFTER_DOT) {
      if (std::isdigit(c)) {
        state = FRAC_PART;
      } else {
        error("Parser::parse()", expr, i, "digit expected after '.'");
      }
    } else if (state == FRAC_PART) {
      if (std::isdigit(c)) {
      } else if (c == '.') {
        error("Parser::parse()", expr, i, "second '.' in a number");
      } else {
        std::string t = expr.substr(begin, i - begin);
        res.push_back(
            Lexem(t, Constant, std::atof(t.c_str()), -1, nullptr, begin));
        state = START;
        i--;
      }
    } else if (state == IDENT) {
      if (std::isalnum(c) || c == '_') {
      } else {
        std::string t = expr.substr(begin, i - begin);
        if (t == "sin") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_sin, begin));
        } else if (t == "cos") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_cos, begin));
        } else if (t == "tg") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_tg, begin));
        } else if (t == "ctg") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_ctg, begin));
        } else if (t == "ln") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_ln, begin));
        } else if (t == "exp") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_exp, begin));
        } else if (t == "abs") {
          res.push_back(Lexem(t, Function, DBL_MAX, 5, mymath::my_abs, begin));
        } else if (is_variable(t)) {
          res.push_back(Lexem(t, Variable, DBL_MAX, -1, nullptr, begin));
        } else {
          error("Parser::parse()", expr, begin,
                "unknown function or wrong variable name '" + t + "'");
        }
        state = START;
        i--;
      }
    }
  }
  return res;
}

LinkedList<Lexem> Parser::to_rpn(const LinkedList<Lexem>& lexems,
                                 const std::string& expr) {
  const std::string f = "Parser::to_rpn()";
  LinkedList<Lexem> out;
  TStackOnList<Lexem> st;
  bool need_operand = true;

  for (Node<Lexem>* cur = lexems.get_head(); cur != nullptr; cur = cur->_next) {
    Lexem lx = cur->_data;

    if (lx.type == Constant || lx.type == Variable) {
      if (!need_operand) error(f, expr, lx.pos, "operator expected");
      out.push_back(lx);
      need_operand = false;
    } else if (lx.type == Function) {
      if (!need_operand) error(f, expr, lx.pos, "operator expected");
      if (cur->_next == nullptr || cur->_next->_data.type != OpenBrecket) {
        error(f, expr, lx.pos + lx.name.size(), "'(' expected after function");
      }
      st.push(lx);
    } else if (lx.type == OpenBrecket) {
      if (!need_operand) error(f, expr, lx.pos, "operator expected before '('");
      st.push(lx);
    } else if (lx.type == ClosedBrecket) {
      if (need_operand)
        error(f, expr, lx.pos, "expression expected before ')'");
      bool found = false;
      while (!st.is_empty()) {
        Lexem t = st.pop();
        if (t.type == OpenBrecket) {
          found = true;
          break;
        }
        out.push_back(t);
      }
      if (!found) error(f, expr, lx.pos, "unmatched ')'");
      if (!st.is_empty() && st.top().type == Function) {
        out.push_back(st.pop());
      }
      need_operand = false;
    } else if (lx.type == Operator) {
      if (need_operand) {
        error(f, expr, lx.pos, "operand expected before '" + lx.name + "'");
      }
      while (!st.is_empty() &&
             (st.top().type == Operator || st.top().type == UnOperator)) {
        int p = st.top().priority;
        if (p > lx.priority || (p == lx.priority && lx.name != "^")) {
          out.push_back(st.pop());
        } else {
          break;
        }
      }
      st.push(lx);
      need_operand = true;
    } else if (lx.type == UnOperator) {
      st.push(lx);
    }
  }

  if (need_operand) error(f, expr, expr.size(), "unexpected end of expression");
  while (!st.is_empty()) {
    Lexem t = st.pop();
    if (t.type == OpenBrecket) error(f, expr, t.pos, "unmatched '('");
    out.push_back(t);
  }
  return out;
}
