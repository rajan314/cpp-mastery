#include <cstring>
#include <iostream>
#include <vector>

class Symbol {
public:
    Symbol(const char* s) : name_(new char[std::strlen(s) + 1]) {   // Bug 1
        std::strcpy(name_, s);
    }
    Symbol(const Symbol& other)                                     // Bug 3
        : name_(new char[std::strlen(other.name_) + 1]) {
        std::strcpy(name_, other.name_);
    }
    Symbol& operator=(const Symbol& other) {                        // Bug 3
        if (this == &other) return *this;
        char* new_name = new char[std::strlen(other.name_) + 1];
        std::strcpy(new_name, other.name_);
        delete[] name_;
        name_ = new_name;
        return *this;
    }
    ~Symbol() { delete[] name_; }                                   // Bug 2
    const char* name() const { return name_; }                      // Bug 5

private:
    char* name_;
};

int main() {
    std::vector<Symbol> v;
    v.push_back(Symbol("INFY"));
    v.push_back(Symbol("TCS"));
    v.push_back(Symbol("RELIANCE"));
    Symbol& first = v[0];                                           // Bug 4: after growing
    std::cout << first.name() << '\n';
}