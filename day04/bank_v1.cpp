#include <iostream>
#include <string>                       // FIX 1: needed for std::string

class BankAccount {
public:
    BankAccount(std::string owner, double opening)
        : owner_(owner), balance_(opening > 0 ? opening : 0) {}   // FIX 2: added ?

    const std::string& owner() const { return owner_; }          // FIX 3: removed extra {

    void deposit(double amount) {
        if (amount > 0) {
            balance_ += amount;
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance_) {
            balance_ -= amount;
            return true;
        }
        return false;
    }

    double balance() const {
        return balance_;
    }
                                        // FIX 4: removed extra }
private:
    std::string owner_;                 // FIX 6: declared first, matching the initializer list
    double balance_ = 0;
};

int main() {                            // FIX 5: test both accounts
    BankAccount a("Rajan", 100);
    BankAccount b("Amit", -50);

    std::cout << a.owner() << ": " << a.balance() << '\n';
    std::cout << b.owner() << ": " << b.balance() << '\n';

    // BankAccount c;                   // ← uncomment for the break-it test
}