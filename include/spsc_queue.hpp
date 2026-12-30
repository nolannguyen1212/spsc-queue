#pragma once

#include <atomic>
#include <cstddef>

template <typename T, std::size_t N>
class SpscQueue {
  static_assert(N > 0, "N must be greater than 0");
  static_assert((N & (N - 1)) == 0, "N must be a power of 2");  

public:
  SpscQueue() = default;
  SpscQueue(const SpscQueue&) = delete;
  SpscQueue& operator = (const SpscQueue&) = delete;

  bool push(const T& x) {
    auto t = tail_.load(std::memory_order_relaxed);
    auto h = head_.load(std::memory_order_acquire);
    
    if (t - h == N) 
      return false;
    
    buf_[t & (N - 1)] = x;
    tail_.store(t + 1, std::memory_order_release);
    
    return true;
  }

  bool pop(T& out) {
    auto h = head_.load(std::memory_order_relaxed);
    auto t = tail_.load(std::memory_order_acquire);
    
    if (h == t) 
      return false;

    out = buf_[h & (N - 1)];
    head_.store(h + 1, std::memory_order_release);

    return true;
  }

private:
  static constexpr size_t kCacheLine = 128;

  alignas(kCacheLine) T buf_[N];
  alignas(kCacheLine) std::atomic<std::size_t> head_{0};
  alignas(kCacheLine) std::atomic<std::size_t> tail_{0};
};
