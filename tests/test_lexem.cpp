// Copyright 2026 Khaferl Pavel

#include <gtest/gtest.h>
#include "lib_expression/lexem.h"

TEST(TESTLEXEM, EqualConstantas) {
  Lexem l1("n", LexemType::Constanta, 0);
  Lexem l2("n", LexemType::Constanta, 0);
  EXPECT_TRUE(l1 == l2);
}

TEST(TESTLEXEM, NotEqualConstantas) {
  Lexem l1("n", LexemType::Constanta, 1);
  Lexem l2("n", LexemType::Constanta, 2);
  EXPECT_FALSE(l1 == l2);
}

TEST(TESTLEXEM, EqualNamesForVariables) {
  Lexem l1("n", LexemType::Variable, 1);
  Lexem l2("n", LexemType::Variable, 2);
  EXPECT_TRUE(l1 == l2);
}

TEST(TESTLEXEM, NotEqualNamesForVariables) {
  Lexem l1("name1", LexemType::Variable, 1);
  Lexem l2("name2", LexemType::Variable, 2);
  EXPECT_FALSE(l1 == l2);
}

TEST(TESTLEXEM, EqualOperators) {
  Lexem l1("+", LexemType::Operator, 1, 1);
  Lexem l2("+", LexemType::Operator, 2, 1);
  EXPECT_TRUE(l1 == l2);
}

TEST(TESTLEXEM, NotEqualOperators) {
  Lexem l1("+", LexemType::Operator, 1, 1);
  Lexem l2("+", LexemType::Operator, 2, 3);
  EXPECT_FALSE(l1 == l2);
}

TEST(TESTLEXEM, DifferenceBetweenUnaryAndBinary) {
  Lexem l1("name1", LexemType::Operator, 1, 1);
  Lexem l2("name2", LexemType::UnaryOperator, 2, 3);
  EXPECT_FALSE(l1 == l2);
}

TEST(TESTLEXEM, ToStringMethodWithConstantas) {
  Lexem l1("name1", LexemType::Constanta, 3.14, 1);
  EXPECT_EQ(l1.ToString(), std::to_string(3.14));
}

TEST(TESTLEXEM, ToStringMethodWithVariables) {
  Lexem l1("x", LexemType::Variable);
  EXPECT_EQ(l1.ToString(), "x");
}

TEST(TESTLEXEM, ToStringMethodWithOperators) {
  Lexem l1("+", LexemType::Operator);
  EXPECT_EQ(l1.ToString(), "+");
}

TEST(TESTLEXEM, ToStringMethodWithOpenBrackets) {
  Lexem l1("(", LexemType::OpenBracket);
  EXPECT_EQ(l1.ToString(), "(");
}

TEST(TESTLEXEM, ToStringMethodWithCloseBrackets) {
  Lexem l1(")", LexemType::CloseBracket);
  EXPECT_EQ(l1.ToString(), ")");
}

TEST(TESTLEXEM, DefaultConstructor) {
  Lexem l("x", LexemType::Variable);
  EXPECT_EQ(l.value, DBL_MAX);
  EXPECT_EQ(l.priority, -1);
  EXPECT_EQ(l.function, nullptr);
  EXPECT_EQ(l.position, 0);
}

TEST(TESTLEXEM, ConstructorWithPosition) {
  Lexem l("3.14", LexemType::Constanta, 3.14, -1, nullptr, 5);
  EXPECT_EQ(l.position, 5);
}
