
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

template <typename T>
class MyVector {
public:
    // Default constructor
    MyVector() = default;

    // 1. Destructor
    ~MyVector() {
        delete[] data_;
    }

    // 2. Copy constructor (deep copy)
    MyVector(const MyVector& other)
        : data_(new T[other.capacity_]),
          size_(other.size_),
          capacity_(other.capacity_) {

        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    // 3. Copy assignment operator (deep copy)
    MyVector& operator=(const MyVector& other) {
        if (this == &other) {
            return *this;
        }

        T* new_data = new T[other.capacity_];

        for (std::size_t i = 0; i < other.size_; ++i) {
            new_data[i] = other.data_[i];
        }

        delete[] data_;

        data_ = new_data;
        size_ = other.size_;
        capacity_ = other.capacity_;

        return *this;
    }

    // 4. Move constructor
    MyVector(MyVector&& other) noexcept
        : data_(other.data_),
          size_(other.size_),
          capacity_(other.capacity_) {

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // 5. Move assignment operator
    MyVector& operator=(MyVector&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        delete[] data_;

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;

        return *this;
    }

    // Add an element
    void push_back(const T& value) {
        if (size_ == capacity_) {
            grow();
        }

        data_[size_] = value;
        ++size_;
    }

    // Non-const indexing
    T& operator[](std::size_t i) {
        return data_[i];
    }

    // Const indexing
    const T& operator[](std::size_t i) const {
        return data_[i];
    }

    // Get size
    std::size_t size() const {
        return size_;
    }

    // Get capacity
    std::size_t capacity() const {
        return capacity_;
    }

private:
    // Increase capacity
    void grow() {
        std::size_t new_cap =
            (capacity_ == 0) ? 1 : capacity_ * 2;

        T* new_data = new T[new_cap];

        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }

        delete[] data_;

        data_ = new_data;
        capacity_ = new_cap;
    }

    // Data members (declaration order matters)
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};

int main() {
    // Test 1: Integer vector and capacity growth
    MyVector<int> v;

    for (int i = 0; i < 10; ++i) {
        v.push_back(i * 10);

        std::cout << "size " << v.size()
                  << ", capacity " << v.capacity() << '\n';
    }

    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << ' ';
    }
    std::cout << '\n';

    // Test 2: String vector
    MyVector<std::string> names;

    names.push_back("INFY");
    names.push_back("TCS");
    names.push_back("WIPRO");

    for (std::size_t i = 0; i < names.size(); ++i) {
        std::cout << names[i] << ' ';
    }
    std::cout << '\n';

    // Test 3: Copy constructor
    MyVector<std::string> copy = names;

    copy[0] = "HDFC";

    std::cout << "names[0] = " << names[0]
              << ", copy[0] = " << copy[0] << '\n';

    // Test 4: Move constructor
    MyVector<std::string> moved = std::move(names);

    std::cout << "moved size = " << moved.size()
              << ", names size = " << names.size() << '\n';

    // Test 5: Copy assignment
    MyVector<std::string> other;

    other.push_back("X");
    other = copy;

    std::cout << "other[0] = " << other[0]
              << ", size = " << other.size() << '\n';

    // Test 6: Move assignment
    other = std::move(moved);

    std::cout << "other[0] = " << other[0]
              << ", moved size = " << moved.size() << '\n';

    return 0;
}
