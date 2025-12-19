#include "utils.h"
#include <random>
#include <iostream>

std::vector<int> make_random_vector(std::size_t n, int min_val, int max_val, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(min_val, max_val);
    std::vector<int> v;
    v.reserve(n);
    for (std::size_t i = 0; i < n; ++i) v.push_back(dist(rng));
    return v;
}

void print_vector(const std::vector<int>& v, std::size_t max_elems) {
    std::cout << "[";
    std::size_t shown = 0;
    for (std::size_t i = 0; i < v.size() && shown < max_elems; ++i, ++shown) {
        std::cout << v[i];
        if (i + 1 < v.size() && shown + 1 < max_elems) std::cout << ", ";
    }
    if (v.size() > max_elems) std::cout << ", ...";
    std::cout << "]\n";
}

bool is_sorted_non_decreasing(const std::vector<int>& v) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        if (v[i - 1] > v[i]) return false;
    }
    return true;
}
