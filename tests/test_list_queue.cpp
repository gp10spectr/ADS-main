// Copyright 2026 Khaferl Pavel

#include <gtest/gtest.h>
#include "lib_list_queue/list_queue.h"

TEST(QueueListTest, Initialization) {
  TQueueList<int> q(5);
  EXPECT_EQ(q.get_size(), 0);
  EXPECT_EQ(q.get_count(), 5);
  EXPECT_TRUE(q.is_empty());
  EXPECT_FALSE(q.is_full());
}

TEST(QueueListTest, PushAndGetFront) {
  TQueueList<int> q(3);
  q.push(10);
  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.get_front(), 10);

  q.push(20);
  EXPECT_EQ(q.get_front(), 10);
  EXPECT_EQ(q.get_size(), 2);
}

TEST(QueueListTest, PopFIFO) {
  TQueueList<int> q(3);
  q.push(1);
  q.push(2);
  q.push(3);

  EXPECT_TRUE(q.is_full());
  EXPECT_EQ(q.pop(), 1);
  EXPECT_EQ(q.pop(), 2);
  EXPECT_FALSE(q.is_empty());
  EXPECT_EQ(q.pop(), 3);
  EXPECT_TRUE(q.is_empty());
}

TEST(QueueListTest, ManyPushPopCycles) {
  TQueueList<int> q(2);
  for (int i = 0; i < 100; ++i) {
    q.push(i);
    q.push(i + 100);
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.pop(), i);
    EXPECT_EQ(q.pop(), i + 100);
    EXPECT_TRUE(q.is_empty());
  }
}

TEST(QueueListTest, OverflowException) {
  TQueueList<int> q(2);
  q.push(100);
  q.push(200);
  EXPECT_THROW(q.push(300), std::logic_error);
}

TEST(QueueListTest, EmptyQueueExceptions) {
  TQueueList<int> q(2);
  EXPECT_THROW(q.get_front(), std::logic_error);
  EXPECT_THROW(q.pop(), std::logic_error);
}

TEST(QueueListTest, CopyConstructor) {
  TQueueList<int> q1(3);
  q1.push(1);
  q1.push(2);

  TQueueList<int> q2 = q1;
  EXPECT_EQ(q2.get_size(), q1.get_size());
  EXPECT_EQ(q2.get_count(), q1.get_count());

  EXPECT_EQ(q2.pop(), 1);
  EXPECT_EQ(q2.pop(), 2);
  EXPECT_TRUE(q2.is_empty());

  EXPECT_FALSE(q1.is_empty());
  EXPECT_EQ(q1.pop(), 1);
  EXPECT_EQ(q1.pop(), 2);
}

TEST(QueueListTest, UnlimitedQueue) {
  TQueueList<int> q;
  for (int i = 0; i < 1000; ++i) {
    ASSERT_NO_THROW(q.push(i));
    ASSERT_FALSE(q.is_full());
  }
  EXPECT_EQ(q.get_size(), 1000);
  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(q.pop(), i);
  }
  EXPECT_TRUE(q.is_empty());
}

TEST(QueueListTest, ConstGetFront) {
  TQueueList<int> q(3);
  q.push(7);
  const TQueueList<int>& cq = q;
  EXPECT_EQ(cq.get_front(), 7);
}
