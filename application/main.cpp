// Copyright 2026 Ivan Trushkov

#include <windows.h>

#include <cmath>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "../lib_calculator/expression.h"

void print_screen(const Expression& e) {
  SetConsoleCP(65001);
  SetConsoleOutputCP(65001);
  std::cout << "\nТекущее выражение:\n";
  if (e.has_expression()) {
    std::cout << e.source() << "\n";
  } else {
    std::cout << "(не задано)\n";
  }
  std::cout << "\nПеременные и значения:\n";
  for (size_t i = 0; i < e.variables().size(); i++) {
    if (i > 0) std::cout << ", ";
    std::cout << e.variables()[i].first << " = ";
    if (std::isnan(e.variables()[i].second)) {
      std::cout << "?";
    } else {
      std::cout << e.variables()[i].second;
    }
  }
  std::cout << "\n\nМеню:\n";
  std::cout << "1. Создать новое выражение\n";
  std::cout << "2. Задать переменные\n";
  std::cout << "3. Вычислить значение выражения\n";
  std::cout << "0. Выход\n\nВаш выбор: ";
}

int main() {
  Expression expr;
  std::string line;

  while (true) {
    print_screen(expr);
    if (!std::getline(std::cin, line)) break;

    try {
      if (line == "0") {
        break;
      } else if (line == "1") {
        std::cout << "Введите выражение: ";
        std::getline(std::cin, line);
        expr.set_expression(line);
      } else if (line == "2") {
        if (!expr.has_expression()) {
          std::cout << "Сначала задайте выражение\n";
          continue;
        }
        std::vector<std::pair<std::string, double>> vars = expr.variables();
        for (size_t i = 0; i < vars.size(); i++) {
          std::cout << vars[i].first << " = ";
          std::getline(std::cin, line);
          expr.set_variable(vars[i].first, std::stod(line));
        }
      } else if (line == "3") {
        std::cout << "ОПЗ: " << expr.rpn_string() << "\n";
        std::cout << "Результат: " << expr.calculate() << "\n";
      } else {
        std::cout << "Нет такого пункта меню\n";
      }
    } catch (const std::exception& ex) {
      std::cout << ex.what() << "\n";
    }
  }
  return 0;
}
