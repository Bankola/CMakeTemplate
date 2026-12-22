// Copyright 2026 Ivan Trushkov

#include "../lib_calculator/mymath.h"

#include <cmath>
#include <stdexcept>

const double PI = 3.14159265358979323846;
const double LN2 = 0.69314718055994530942;

namespace mymath {

double my_abs(double x) {
  if (x < 0) return -x;
  return x;
}

double my_sin(double x) {
  x = std::fmod(x, 2 * PI);
  if (x > PI) x -= 2 * PI;
  if (x < -PI) x += 2 * PI;
  double term = x;
  double sum = x;
  for (int n = 1; n < 30; n++) {
    term = -term * x * x / ((2 * n) * (2 * n + 1));
    sum += term;
  }
  return sum;
}

double my_cos(double x) {
  x = std::fmod(x, 2 * PI);
  if (x > PI) x -= 2 * PI;
  if (x < -PI) x += 2 * PI;
  double term = 1;
  double sum = 1;
  for (int n = 1; n < 30; n++) {
    term = -term * x * x / ((2 * n - 1) * (2 * n));
    sum += term;
  }
  return sum;
}

double my_tg(double x) {
  double c = my_cos(x);
  if (my_abs(c) < 1e-12) throw std::domain_error("tg: cos(x) = 0");
  return my_sin(x) / c;
}

double my_ctg(double x) {
  double s = my_sin(x);
  if (my_abs(s) < 1e-12) throw std::domain_error("ctg: sin(x) = 0");
  return my_cos(x) / s;
}

double my_exp(double x) {
  if (x > 700) throw std::domain_error("exp: argument too large");
  if (x < -700) return 0;
  int k = 0;
  while (my_abs(x) > 1) {
    x /= 2;
    k++;
  }
  double term = 1;
  double sum = 1;
  for (int n = 1; n < 30; n++) {
    term = term * x / n;
    sum += term;
  }
  for (int i = 0; i < k; i++) sum = sum * sum;
  return sum;
}

double my_ln(double x) {
  if (x <= 0) throw std::domain_error("ln: argument must be positive");
  if (x > 1e300) throw std::domain_error("ln: argument too large");
  int k = 0;
  while (x >= 2) {
    x /= 2;
    k++;
  }
  while (x < 0.5) {
    x *= 2;
    k--;
  }
  double y = (x - 1) / (x + 1);
  double power = y;
  double sum = 0;
  for (int n = 0; n < 40; n++) {
    sum += power / (2 * n + 1);
    power *= y * y;
  }
  return 2 * sum + k * LN2;
}

}  // namespace mymath
