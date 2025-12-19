#include "sorts.h"
#include <cstddef>
#include <utility>
#include <vector>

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

void insertion_sort(std::vector<int>& a) {
    const std::size_t n = a.size();
    for (std::size_t i = 1; i < n; ++i) {
        int key = a[i];
        std::size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
}

static void merge_sort_impl(std::vector<int>& a, std::vector<int>& tmp, std::size_t l, std::size_t r) {
    if (r - l <= 1) return;
    const std::size_t m = l + (r - l) / 2;
    merge_sort_impl(a, tmp, l, m);
    merge_sort_impl(a, tmp, m, r);

    std::size_t i = l, j = m, k = l;
    while (i < m && j < r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else              tmp[k++] = a[j++];
    }
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];

    for (std::size_t t = l; t < r; ++t) a[t] = tmp[t];
}

void merge_sort(std::vector<int>& a) {
    std::vector<int> tmp(a.size());
    merge_sort_impl(a, tmp, 0, a.size());
}
