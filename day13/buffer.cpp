
#include <cstddef>
#include <iostream>
#include <string>

// Class template
template <typename T>
class Buffer {
public:
    // Constructor
    explicit Buffer(std::size_t size)
        : size_(size), data_(new T[size]{}) {}

    // Destructor
    ~Buffer() {
        delete[] data_;
    }

    // Disable copying
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    // Write access
    T& operator[](std::size_t i) {
        return data_[i];
    }

    // Read-only access
    const T& operator[](std::size_t i) const {
        return data_[i];
    }

    // Return buffer size
    std::size_t size() const {
        return size_;
    }

private:
    std::size_t size_;
    T* data_;
};

// Function template to print any Buffer
template <typename T>
void print_buffer(const Buffer<T>& b) {
    for (std::size_t i = 0; i < b.size(); i++) {
        std::cout << b[i] << ' ';
    }
    std::cout << '\n';
}

int main() {

    // 1. Integer Buffer
    Buffer<int> a(3);

    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    std::cout << "Integer Buffer: ";
    print_buffer(a);

    // 2. String Buffer
    Buffer<std::string> b(2);

    b[0] = "INFY";
    b[1] = "TCS";

    std::cout << "String Buffer: ";
    print_buffer(b);

    // 3. Check buffer sizes
    std::cout << "Integer Buffer size: " << a.size() << '\n';
    std::cout << "String Buffer size: " << b.size() << '\n';

    // 4. Break-it: Uncomment to test the compile error
    // Buffer<int> c = a;

    return 0;
}
