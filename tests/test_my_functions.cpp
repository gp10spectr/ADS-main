// Copyright 2026 Khaferl Pavel

#include <gtest/gtest.h>
#include "lib_expression/my_functions.h"

constexpr double Pi = 3.14159265358979323846;

TEST(MYFUNCTIONS, MySinTest) {
  EXPECT_NEAR(calculator::MySin(0.0), 0.0, 1e-12);
  EXPECT_NEAR(calculator::MySin(Pi / 2.0), 1.0, 1e-12);
}

TEST(MYFUNCTIONS, MySinMorePoints) {
  EXPECT_NEAR(calculator::MySin(Pi), 0.0, 1e-12);
  EXPECT_NEAR(calculator::MySin(-Pi / 2.0), -1.0, 1e-12);
  EXPECT_NEAR(calculator::MySin(Pi / 6.0), 0.5, 1e-12);
  EXPECT_NEAR(calculator::MySin(100 * Pi), 0.0, 1e-12);
}

TEST(MYFUNCTIONS, MyCosTest) {
  EXPECT_NEAR(calculator::MyCos(0.0), 1.0, 1e-12);
  EXPECT_NEAR(calculator::MyCos(Pi / 2.0), 0.0, 1e-12);
}

TEST(MYFUNCTIONS, MyCosMorePoints) {
  EXPECT_NEAR(calculator::MyCos(Pi), -1.0, 1e-12);
  EXPECT_NEAR(calculator::MyCos(-Pi / 2.0), 0.0, 1e-12);
  EXPECT_NEAR(calculator::MyCos(Pi / 3.0), 0.5, 1e-12);
  EXPECT_NEAR(calculator::MyCos(100 * Pi), 1.0, 1e-12);
}

TEST(MYFUNCTIONS, MyTgTest) {
  EXPECT_NEAR(calculator::MyTg(0.0), 0.0, 1e-12);
  EXPECT_NEAR(calculator::MyTg(Pi / 4.0), 1.0, 1e-12);
  EXPECT_NEAR(calculator::MyTg(3 * Pi / 4.0), -1.0, 1e-12);
}

TEST(MYFUNCTIONS, MyTgForbiddenPoints) {
  EXPECT_THROW(calculator::MyTg(Pi / 2.0), std::logic_error);
  EXPECT_THROW(calculator::MyTg(-Pi / 2.0), std::logic_error);
}

TEST(MYFUNCTIONS, MyCtgTest) {
  EXPECT_NEAR(calculator::MyCtg(Pi / 2.0), 0.0, 1e-12);
  EXPECT_NEAR(calculator::MyCtg(Pi / 4.0), 1.0, 1e-12);
  EXPECT_NEAR(calculator::MyCtg(-Pi / 4.0), -1.0, 1e-12);
}

TEST(MYFUNCTIONS, MyCtgForbiddenPoints) {
  EXPECT_THROW(calculator::MyCtg(0.0), std::logic_error);
  EXPECT_THROW(calculator::MyCtg(Pi), std::logic_error);
}

TEST(MYFUNCTIONS, MyAbsTest) {
  EXPECT_EQ(calculator::MyAbs(-3.5), 3.5);
  EXPECT_EQ(calculator::MyAbs(3.5), 3.5);
  EXPECT_EQ(calculator::MyAbs(0.0), 0.0);
}
