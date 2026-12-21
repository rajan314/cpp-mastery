#include <iostream>
#include <utility>    // std::move

class IntBuffer {
public:
    // ── Normal constructor ───────────────────────────────
    IntBuffer(int size) : size_(size), data_(new int[size]{}) {
        std::cout << "Allocate " << size_ << '\n';
    }

    // ── 1. Destructor ────────────────────────────────────
    ~IntBuffer() {
        std::cout << "Free: " << size_ << '\n';
        delete[] data_;                       // safe even if data_ is nullptr
    }

    // ── 2. Copy constructor: NEW object from a named one ─
    IntBuffer(const IntBuffer& other)
        : size_(other.size_), data_(new int[other.size_]) {   // new array
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];                         // copy values
        }
        std::cout << "Copy " << size_ << '\n';
    }

    // ── 3. Copy assignment: EXISTING object = named one ──
    IntBuffer& operator=(const IntBuffer& other) {
        if (this == &other) {                  // 1. self-assignment
            return *this;
        }
        int* new_data = new int[other.size_];  // 2. allocate first
        for (int i = 0; i < other.size_; ++i) {
            new_data[i] = other.data_[i];      // 3. copy values
        }
        delete[] data_;                        // 4. free old array
        data_ = new_data;                      // 5. take the new one
        size_ = other.size_;
        std::cout << "Assign " << size_ << '\n';
        return *this;                          // 6. return myself
    }

    // ── 4. Move constructor: NEW object, steal resource ──
    IntBuffer(IntBuffer&& other) noexcept
        : size_(other.size_), data_(other.data_) {   // take the pointer
        other.size_ = 0;                             // leave other empty
        other.data_ = nullptr;
        std::cout << "Move " << size_ << '\n';
    }

    // ── 5. Move assignment: EXISTING object, steal ───────
    IntBuffer& operator=(IntBuffer&& other) noexcept {
        if (this == &other) {                  // 1. self-move
            return *this;
        }
        delete[] data_;                        // 2. free MY old array
        data_ = other.data_;                   // 3. take other's pointer
        size_ = other.size_;
        other.data_ = nullptr;                 // 4. leave other empty
        other.size_ = 0;
        std::cout << "Move assign " << size_ << '\n';
        return *this;                          // 5. return myself
    }

    // ── Normal member functions ──────────────────────────
    int& at(int i) { return data_[i]; }
    int size() const { return size_; }

private:
    int size_;
    int* data_;
};

int main() {
    IntBuffer a(3);
    a.at(0) = 10;

    IntBuffer b = a;              // copy constructor
    IntBuffer c = std::move(a);   // move constructor

    std::cout << "a size = " << a.size() << '\n';
    std::cout << "c size = " << c.size() << ", c[0] = " << c.at(0) << '\n';

    IntBuffer d(5);
    d = std::move(b);             // move assignment
    std::cout << "b size = " << b.size() << ", d size = " << d.size() << '\n';

    IntBuffer e(2);
    e = c;                        // copy assignment
    std::cout << "e size = " << e.size() << ", e[0] = " << e.at(0) << '\n';
}