#include <iostream>
#include <limits>
#include "utils.h"
#include "sorts.h"
#include "bench.h"

static void flush_bad_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::size_t n = 0;
    std::cout << "Enter array size N (e.g., 10000): ";
    if (!(std::cin >> n) || n == 0) {
        std::cout << "Invalid N.\n";
        return 0;
    }

    std::cout << "\nChoose algorithm:\n";
    std::cout << "  1) Bubble sort\n";
    std::cout << "  2) Selection sort\n";
    std::cout << "  3) Insertion sort\n";
    std::cout << "  4) Merge sort\n";
    std::cout << "  5) Quick sort\n";
    std::cout << "Select (1-5): ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        flush_bad_input();
        std::cout << "Invalid choice.\n";
        return 0;
    }

    const unsigned seed = 42;
    auto base = make_random_vector(n, 0, 100000, seed);

    void (*fn)(std::vector<int>&) = nullptr;
    const char* name = "";

    switch (choice) {
        case 1: fn = bubble_sort;    name = "Bubble"; break;
        case 2: fn = selection_sort; name = "Selection"; break;
        case 3: fn = insertion_sort; name = "Insertion"; break;
        case 4: fn = merge_sort;     name = "Merge"; break;
        case 5: fn = quick_sort;     name = "Quick"; break;
        default:
            std::cout << "Choice must be 1-5.\n";
            return 0;
    }

    auto r = benchmark_sort(base, fn);
    std::cout << "\n" << name << " sort result:\n";
    std::cout << "  time: " << r.microseconds << " us\n";
    std::cout << "  sorted: " << (r.sorted ? "yes" : "no") << "\n";

    return 0;
}
