// Copyright 2026 Ivan Trushkov

#ifndef LIB_CALCULATOR_EXPRESSION_H_
#define LIB_CALCULATOR_EXPRESSION_H_

#include <string>
#include <utility>
#include <vector>

#include "../lib_calculator/lexem.h"
#include "../lib_linked_list/llist.h"

class Expression {
 private:
  std::string _source;
  LinkedList<Lexem> _lexems;
  LinkedList<Lexem> _rpn;
  std::vector<std::pair<std::string, double>> _vars;

 public:
  Expression() {}

  void set_expression(const std::string& source);
  void set_variable(const std::string& name, double value);
  double calculate() const;

  bool has_expression() const { return !_source.empty(); }
  const std::string& source() const { return _source; }
  const std::vector<std::pair<std::string, double>>& variables() const {
    return _vars;
  }
  std::string rpn_string() const;
};

#endif  // LIB_CALCULATOR_EXPRESSION_H_
