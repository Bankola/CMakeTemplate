// Copyright 2026 Ivan Trushkov

#ifndef LIB_CALCULATOR_LEXEM_H_
#define LIB_CALCULATOR_LEXEM_H_

#include <cfloat>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

enum TypeLexem {
  Constant,
  Variable,
  OpenBrecket,
  ClosedBrecket,
  Function,
  Operator,
  UnOperator
};

struct Lexem {
  std::string name;
  TypeLexem type;
  double value;
  int priority;
  double (*function)(double);
  std::size_t pos;

  Lexem(std::string _name, TypeLexem _type, double _value = DBL_MAX,
        int _priority = -1, double (*_function)(double) = nullptr,
        std::size_t _pos = 0)
      : name(std::move(_name)),
        type(_type),
        value(_value),
        priority(_priority),
        function(_function),
        pos(_pos) {}
};

inline std::ostream& operator<<(std::ostream& os, const Lexem& lex) {
  return os << lex.name;
}

#endif  // LIB_CALCULATOR_LEXEM_H_
