
#include <iostream>
#include <string>
#include <variant>

// Printing logic outside main()
void print_variant(const std::variant<int, double, std::string>& v)
{
    std::visit([](const auto& value) {
        std::cout << "Value: " << value << '\n';
    }, v);
}

int main()
{
    std::variant<int, double, std::string> v;

    v = 100;
    print_variant(v);

    v = 225.50;
    print_variant(v);

    v = std::string("INFY");
    print_variant(v);

    std::cout << "Variant index: " << v.index() << '\n';

    return 0;
}
