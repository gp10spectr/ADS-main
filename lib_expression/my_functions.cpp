// Copyright 2026 Khaferl Pavel

#include <cmath>
#include <stdexcept>
#include <cstddef>
#include "lib_expression/my_functions.h"

namespace calculator {

constexpr double Pi = 3.14159265358979323846;
constexpr double eps = 1e-15;

static double ReduceAngle(double x) {
  return x - 2 * Pi * std::round(x / (2 * Pi));
}

double MySin(double x) {
  x = ReduceAngle(x);
  double t = x;
  double sum = x;
  double x2 = x * x;
  for (size_t i = 1; i < 100; i++) {
    t *= -x2 / ((2 * i) * (2 * i + 1));
    sum += t;
    if (std::fabs(t) < eps) {
      break;
    }
  }
  return sum;
}

double MyCos(double x) {
  x = ReduceAngle(x);
  double t = 1;
  double sum = 1;
  double x2 = x * x;
  for (size_t i = 1; i < 100; i++) {
    t *= -x2 / ((2 * i) * (2 * i - 1));
    sum += t;
    if (std::fabs(t) < eps) {
      break;
    }
  }
  return sum;
}

double MyTg(double x) {
  if (std::fabs(MyCos(x)) < 1e-12) {
    throw std::logic_error("cos is 0");
  }
  return (MySin(x) / MyCos(x));
}

double MyCtg(double x) {
  if (std::fabs(MySin(x)) < 1e-12) {
    throw std::logic_error("sin is 0");
  }
  return (MyCos(x) / MySin(x));
}

double MyAbs(double x) {
  return std::fabs(x);
}

}  // namespace calculator