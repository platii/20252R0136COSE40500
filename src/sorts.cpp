#include "sorts.h"
#include <cstddef>
#include <utility>

void bubble_sort(std::vector<int>& a) {
    const std::size_t n = a.size();
    for (std::size_t i = 0; i < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 1; j < n - i; ++j) {
            if (a[j - 1] > a[j]) {
                std::swap(a[j - 1], a[j]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selection_sort(std::vector<int>& a) {
    const std::size_t n = a.size();
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t min_idx = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (a[j] < a[min_idx]) min_idx = j;
        }
        if (min_idx != i) std::swap(a[i], a[min_idx]);
    }
}
