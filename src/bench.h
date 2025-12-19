#pragma once
#include <vector>

struct BenchResult {
    long long microseconds;
    bool sorted;
};

BenchResult benchmark_sort(const std::vector<int>& base, void (*sort_fn)(std::vector<int>&));
