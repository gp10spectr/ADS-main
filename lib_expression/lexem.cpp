// Copyright 2026 Khaferl Pavel

#include "lib_expression/lexem.h"

Lexem::Lexem(std::string n, LexemType t, double v, int p,
    double(*f)(double), int pos)
    : name(n), type(t), value(v), priority(p), function(f), position(pos) {}

bool Lexem::operator==(const Lexem& other) const {
  if (type != other.type) {
    return false;
  }
  if (type != LexemType::Constanta) {
    if (name != other.name) {
      return false;
    }
  }
  if (type == LexemType::Constanta) {
    if (value != other.value) {
      return false;
    }
  }
  if (type == LexemType::Operator || type == LexemType::UnaryOperator) {
    if (priority != other.priority) {
      return false;
    }
  }
  return true;
}

bool Lexem::operator!=(const Lexem& other) const {
  return (!((*this) == other));
}

std::string Lexem::ToString() const {
  if (type == LexemType::Constanta) {
    return std::to_string(value);
  }
  return name;
}
