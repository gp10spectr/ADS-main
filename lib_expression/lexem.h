// Copyright 2026 Khaferl Pavel

#ifndef LIB_EXPRESSION_LEXEM_H_
#define LIB_EXPRESSION_LEXEM_H_

#include <cfloat>
#include <string>

enum class LexemType {
  Constanta,
  Variable,
  OpenBracket,
  CloseBracket,
  Function,
  Operator,
  UnaryOperator
};

struct Lexem {
 public:
  std::string name;
  LexemType type;
  double value;
  int priority;
  double (*function)(double);
  int position;
  Lexem(std::string, LexemType, double v = DBL_MAX, int p = -1, double (*f)(double) = nullptr, int pos = 0);
  bool operator==(const Lexem&) const;
  bool operator!=(const Lexem&) const;
  std::string ToString() const;
};

#endif  // LIB_EXPRESSION_LEXEM_H_
