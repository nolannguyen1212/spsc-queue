#include "spsc_queue.hpp"

#include <gtest/gtest.h>

#include <atomic>
#include <thread>

TEST(SpscQueue, PopFromEmptyFails) {
  SpscQueue<int, 4> q;
  int out = 0;

  EXPECT_FALSE(q.pop(out));
}

TEST(SpscQueue, PushThenPopKeepsOrder) {
  SpscQueue<int, 4> q;
  int out = 0;

  EXPECT_TRUE(q.push(1));
  EXPECT_TRUE(q.push(2));
  EXPECT_TRUE(q.pop(out));
  EXPECT_EQ(out, 1);
  EXPECT_TRUE(q.pop(out));
  EXPECT_EQ(out, 2);
}

TEST(SpscQueue, PushToFullFails) {
  SpscQueue<int, 4> q;

  for (int i = 0; i < 4; ++i) {
    EXPECT_TRUE(q.push(i));
  }
  EXPECT_FALSE(q.push(4));
}

TEST(SpscQueue, WrapsAround) {
  SpscQueue<int, 4> q;
  int out = 0;

  for (int i = 0; i < 20; ++i) {
    ASSERT_TRUE(q.push(i));
    ASSERT_TRUE(q.pop(out));
    EXPECT_EQ(out, i);
  }
}

TEST(SpscQueue, ProducerConsumerThreads) {
  constexpr int kTotal = 100000;

  SpscQueue<int, 1024> q;
  std::atomic<bool> done{false};
  long long sum = 0;

  std::thread producer([&] {
    for (int i = 0; i < kTotal; ++i) {
      while (!q.push(i)) {
        std::this_thread::yield();
      }
    }
    done.store(true, std::memory_order_release);
  });

  std::thread consumer([&] {
    int out = 0;

    while (!done.load(std::memory_order_acquire)) {
      if (!q.pop(out)) {
        std::this_thread::yield();
        continue;
      }
      sum += out;
    }

    while (q.pop(out)) {
      sum += out;
    }
  });

  producer.join();
  consumer.join();

  EXPECT_EQ(sum, static_cast<long long>(kTotal - 1) * kTotal / 2);
}
