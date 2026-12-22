
#include <iostream>
#include <string>
#include <concepts>

// 1. A simple structure
struct Point {
    int x;
    int y;
};

// 2. Our own Number concept
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

// 3. Constrained max_of function
template <std::totally_ordered T>
T max_of(const T& a, const T& b) {
    return a > b ? a : b;
}

// 4. Constrained add function
template <Number T>
T add(T a, T b) {
    return a + b;
}

// 5. Print results
template <typename T>
void print_result(const T& value) {
    std::cout << value << '\n';
}

int main() {
    // max_of tests
    print_result(max_of(10, 20));
    print_result(max_of(10.5, 20.5));

    // add tests
    print_result(add(10, 20));
    print_result(add(10.5, 20.5));

    // Point does not satisfy totally_ordered
    // max_of(Point{1, 2}, Point{3, 4}); // Compilation error

    // String does not satisfy Number
    // add(std::string("Hello"), std::string("World")); // Compilation error

    return 0;
}
