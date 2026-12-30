# SpscQueue (C++23)

Header-only single-producer, single-consumer ring buffer (`include/spsc_queue.hpp`).

- Non-blocking `push` / `pop`
- Power-of-two capacity `N` with bitmask indexing
- `alignas(128)` on `buf_`, `head_`, and `tail_` to avoid false sharing

## Build & Test

```bash
cmake -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Run the gtest binary directly:

```bash
./build/spsc_test
```
