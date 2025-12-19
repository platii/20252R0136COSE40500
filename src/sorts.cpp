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

static int median_of_three(int a, int b, int c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

static void quick_sort_impl(std::vector<int>& a, int lo, int hi) {
    while (lo < hi) {
        const int mid = lo + (hi - lo) / 2;
        const int pivot = median_of_three(a[lo], a[mid], a[hi]);

        int i = lo;
        int j = hi;
        while (i <= j) {
            while (a[i] < pivot) ++i;
            while (a[j] > pivot) --j;
            if (i <= j) {
                std::swap(a[i], a[j]);
                ++i;
                --j;
            }
        }

        // Recurse on smaller partition first (reduces max recursion depth)
        if (j - lo < hi - i) {
            if (lo < j) quick_sort_impl(a, lo, j);
            lo = i;
        } else {
            if (i < hi) quick_sort_impl(a, i, hi);
            hi = j;
        }
    }
}

void quick_sort(std::vector<int>& a) {
    if (a.empty()) return;
    quick_sort_impl(a, 0, static_cast<int>(a.size()) - 1);
}
