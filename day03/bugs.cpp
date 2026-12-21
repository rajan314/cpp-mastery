#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./bugs 1-5\n";
        return 1;
    }
    std::string choice = argv[1];

    if (choice == "1") {               // memory leak
        int* p = new int(10);
        std::cout << *p << '\n';
    } else if (choice == "2") {        // use after free
        int* p = new int(20);
        delete p;
        std::cout << *p << '\n';
    } else if (choice == "3") {        // double free
        int* p = new int(30);
        delete p;
        delete p;
    } else if (choice == "4") {        // out of bounds
        int* arr = new int[3]{1, 2, 3};
        std::cout << arr[3] << '\n';
        delete[] arr;
    } else if (choice == "5") {        // mismatched delete
        int* arr = new int[3];
        delete arr;
    }
}