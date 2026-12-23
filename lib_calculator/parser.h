// Copyright 2026 Ivan Trushkov

#ifndef LIB_CALCULATOR_PARSER_H_
#define LIB_CALCULATOR_PARSER_H_

#include <string>

#include "../lib_calculator/lexem.h"
#include "../lib_linked_list/llist.h"

class Parser {
 public:
  static LinkedList<Lexem> parse(const std::string& expr);
  static LinkedList<Lexem> to_rpn(const LinkedList<Lexem>& lexems,
                                  const std::string& expr);
};

#endif  // LIB_CALCULATOR_PARSER_H_
