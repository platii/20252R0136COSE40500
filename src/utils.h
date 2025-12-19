#pragma once
#include <vector>
#include <cstddef>

std::vector<int> make_random_vector(std::size_t n, int min_val, int max_val, unsigned seed);
void print_vector(const std::vector<int>& v, std::size_t max_elems = 30);
bool is_sorted_non_decreasing(const std::vector<int>& v);
