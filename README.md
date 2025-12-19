# Sort Benchmark (C++)

Console program to practice classic sorting algorithms and compare runtime.

Implemented:
- Bubble sort
- Selection sort
- Insertion sort
- Merge sort
- Quick sort

Includes a simple CLI to benchmark a chosen algorithm or compare all.

## Build (g++)
From the project root:

g++ -std=c++17 -O2 -Wall -Wextra -pedantic -I./src src/*.cpp -o sortbench

## Run

./sortbench

Then input:
1) Array size N
2) Algorithm choice (1-6)

Note:
- Bubble/Selection/Insertion are O(n^2). For very large N, the program may skip them in compare-all mode.

## Example

Enter array size N (e.g., 10000): 10000

Choose algorithm:
  1) Bubble sort
  2) Selection sort
  3) Insertion sort
  4) Merge sort
  5) Quick sort
  6) Compare ALL
Select (1-6): 6

Compare ALL (seed=42, N=10000)
-------------------------------------------
Bubble: 123456 us, sorted=yes
Selection: 234567 us, sorted=yes
Insertion: 111111 us, sorted=yes
Merge: 3456 us, sorted=yes
Quick: 2890 us, sorted=yes
