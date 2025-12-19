#include "bench.h"
#include "utils.h"
#include <chrono>

BenchResult benchmark_sort(const std::vector<int>& base, void (*sort_fn)(std::vector<int>&)) {
    std::vector<int> a = base;

    const auto t0 = std::chrono::steady_clock::now();
    sort_fn(a);
    const auto t1 = std::chrono::steady_clock::now();

    const auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    const bool ok = is_sorted_non_decreasing(a);

    return BenchResult{ us, ok };
}
