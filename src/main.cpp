#include <iostream>
#include "utils.h"
#include "sorts.h"
#include "bench.h"

int main() {
    auto base = make_random_vector(2000, 0, 100000, 42);

    auto r = benchmark_sort(base, bubble_sort);
    std::cout << "Bubble sort: " << r.microseconds << " us, sorted=" << (r.sorted ? "yes" : "no") << "\n";

    return 0;
}
