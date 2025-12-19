#include <iostream>
#include <limits>
#include <vector>
#include "utils.h"
#include "sorts.h"
#include "bench.h"

static void flush_bad_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

using SortFn = void (*)(std::vector<int>&);

struct Algo {
    const char* name;
    SortFn fn;
    bool quadratic; // O(n^2) sorts
};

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
    std::cout << "  6) Compare ALL\n";
    std::cout << "Select (1-6): ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        flush_bad_input();
        std::cout << "Invalid choice.\n";
        return 0;
    }

    const unsigned seed = 42;
    auto base = make_random_vector(n, 0, 100000, seed);

    const std::vector<Algo> algos = {
        {"Bubble",    bubble_sort,    true},
        {"Selection", selection_sort, true},
        {"Insertion", insertion_sort, true},
        {"Merge",     merge_sort,     false},
        {"Quick",     quick_sort,     false},
    };

    const std::size_t QUADRATIC_LIMIT = 20000; // avoid painfully slow runs

    if (choice >= 1 && choice <= 5) {
        const Algo& a = algos[static_cast<std::size_t>(choice - 1)];
        if (a.quadratic && n > QUADRATIC_LIMIT) {
            std::cout << "\n" << a.name << " sort skipped: N too large for O(n^2) demo (limit " 
                      << QUADRATIC_LIMIT << ").\n";
            std::cout << "Try a smaller N or choose Merge/Quick.\n";
            return 0;
        }

        auto r = benchmark_sort(base, a.fn);
        std::cout << "\n" << a.name << " sort result:\n";
        std::cout << "  time: " << r.microseconds << " us\n";
        std::cout << "  sorted: " << (r.sorted ? "yes" : "no") << "\n";
        return 0;
    }

    if (choice == 6) {
        std::cout << "\nCompare ALL (seed=" << seed << ", N=" << n << ")\n";
        std::cout << "-------------------------------------------\n";
        for (const auto& a : algos) {
            if (a.quadratic && n > QUADRATIC_LIMIT) {
                std::cout << a.name << ": skipped (O(n^2), limit " << QUADRATIC_LIMIT << ")\n";
                continue;
            }
            auto r = benchmark_sort(base, a.fn);
            std::cout << a.name << ": " << r.microseconds << " us"
                      << ", sorted=" << (r.sorted ? "yes" : "no") << "\n";
        }
        return 0;
    }

    std::cout << "Choice must be 1-6.\n";
    return 0;
}
