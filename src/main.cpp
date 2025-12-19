#include <iostream>
#include "utils.h"
#include "sorts.h"

int main() {
    auto v = make_random_vector(20, 0, 99, 42);
    std::cout << "Before: ";
    print_vector(v);

    bubble_sort(v);

    std::cout << "After : ";
    print_vector(v);
    std::cout << "Sorted? " << (is_sorted_non_decreasing(v) ? "yes" : "no") << "\n";
    return 0;
}
