#include <iostream>

// void: this function changes values but returns nothing
void swap_ptr(int* x, int* y) {
    int temp = *x;   // save the value x points to
    *x = *y;         // copy y's value into x's target
    *y = temp;       // put the saved value into y's target
}

int main() {
    int a = 5;
    int b = 99;
    int* p = &a;                 // p points to a

    std::cout << "a = " << a << '\n';
    std::cout << "&a = " << &a << '\n';
    std::cout << "p = " << p << '\n';    // same address as &a
    std::cout << "*p = " << *p << '\n';  // same value as a

    *p = 20;                     // changes a through p
    std::cout << "a after *p = 20: " << a << '\n';

    p = &b;                      // p now points to b; a is unchanged
    std::cout << "&b = " << &b << '\n';
    std::cout << "p = " << p << '\n';    // same address as &b
    std::cout << "*p = " << *p << '\n';  // b's value
    std::cout << "a = " << a << '\n';    // a is still 20

    int x = 3, y = 7;
    swap_ptr(&x, &y);            // pass the addresses
    std::cout << "x = " << x << ", y = " << y << '\n';
}