// Copyright 2026 Ivan Trushkov

#include "../lib_calculator/expression.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

#include "../lib_calculator/parser.h"
#include "../lib_stack_on_list/lstack.h"

void Expression::set_expression(const std::string& source) {
  LinkedList<Lexem> lexems = Parser::parse(source);
  LinkedList<Lexem> rpn = Parser::to_rpn(lexems, source);

  _source = source;
  _lexems = lexems;
  _rpn = rpn;

  _vars.clear();
  for (Node<Lexem>* cur = _lexems.get_head(); cur != nullptr;
       cur = cur->_next) {
    if (cur->_data.type != Variable) continue;
    bool exists = false;
    for (size_t i = 0; i < _vars.size(); i++) {
      if (_vars[i].first == cur->_data.name) exists = true;
    }
    if (!exists) {
      _vars.push_back(std::make_pair(cur->_data.name, std::nan("")));
    }
  }
}

void Expression::set_variable(const std::string& name, double value) {
  for (size_t i = 0; i < _vars.size(); i++) {
    if (_vars[i].first == name) {
      _vars[i].second = value;
      return;
    }
  }
  throw std::invalid_argument("no variable " + name);
}

std::string Expression::rpn_string() const {
  std::string res;
  for (Node<Lexem>* cur = _rpn.get_head(); cur != nullptr; cur = cur->_next) {
    if (cur->_data.type == UnOperator) {
      res += "u- ";
    } else {
      res += cur->_data.name + " ";
    }
  }
  return res;
}

double Expression::calculate() const {
  if (!has_expression()) throw std::logic_error("expression is not set");

  TStackOnList<double> st;
  for (Node<Lexem>* cur = _rpn.get_head(); cur != nullptr; cur = cur->_next) {
    Lexem lx = cur->_data;

    if (lx.type == Constant) {
      st.push(lx.value);
    } else if (lx.type == Variable) {
      double value = std::nan("");
      for (size_t i = 0; i < _vars.size(); i++) {
        if (_vars[i].first == lx.name) value = _vars[i].second;
      }
      if (std::isnan(value)) {
        throw std::runtime_error("variable " + lx.name + " has no value");
      }
      st.push(value);
    } else if (lx.type == UnOperator) {
      double a = st.pop();
      st.push(-a);
    } else if (lx.type == Function) {
      double a = st.pop();
      st.push(lx.function(a));
    } else if (lx.type == Operator) {
      double b = st.pop();
      double a = st.pop();
      if (lx.name == "+") {
        st.push(a + b);
      } else if (lx.name == "-") {
        st.push(a - b);
      } else if (lx.name == "*") {
        st.push(a * b);
      } else if (lx.name == "/") {
        if (b == 0) throw std::domain_error("division by zero");
        st.push(a / b);
      } else {
        double r = std::pow(a, b);
        if (std::isnan(r)) throw std::domain_error("wrong power");
        st.push(r);
      }
    }
  }
  return st.pop();
}
