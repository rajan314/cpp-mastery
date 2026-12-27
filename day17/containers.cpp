#include <algorithm>
#include <chrono>
#include <iostream>
#include <list>
#include <random>
#include <vector>

template <typename F>
long long time_it(F work) {
    auto start = std::chrono::steady_clock::now();
    work();
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

constexpr int N = 5'000'000;

int main() {
    std::mt19937 rng(42);                               // random generator, fixed seed
    std::uniform_int_distribution<int> dist(0, 1000);   // numbers 0..1000

    std::vector<int> v;
    std::list<int> lst;
    for (int i = 0; i < N; ++i) {
        int x = dist(rng);
        v.push_back(x);
        lst.push_back(x);                               // same values in both
    }

    // 1. sum the vector
    long long vector_sum = 0;
    auto vector_time = time_it([&] {
        for (int x : v) vector_sum += x;
    });
    std::cout << "Vector sum before sort: " << vector_sum
              << " | Time: " << vector_time << " us\n";        // fixed: vector_time

    // 2. sum the list
    long long list_sum = 0;
    auto list_time = time_it([&] {
        for (int x : lst) list_sum += x;
    });
    std::cout << "List sum before sort:   " << list_sum
              << " | Time: " << list_time << " us\n";

    // 3. sort both
    auto vector_sort_time = time_it([&] { std::sort(v.begin(), v.end()); });
    auto list_sort_time   = time_it([&] { lst.sort(); });
    std::cout << "\nVector sort: " << vector_sort_time << " us\n";   // now printed
    std::cout << "List sort:   " << list_sort_time << " us\n";

    // 4. sum both again
    long long vector_sum_after = 0;
    auto vector_after_time = time_it([&] {
        for (int x : v) vector_sum_after += x;
    });
    long long list_sum_after = 0;
    auto list_after_time = time_it([&] {
        for (int x : lst) list_sum_after += x;
    });
    std::cout << "\nVector sum after sort: " << vector_sum_after
              << " | Time: " << vector_after_time << " us\n";
    std::cout << "List sum after sort:   " << list_sum_after
              << " | Time: " << list_after_time << " us\n";
}