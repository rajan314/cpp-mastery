#include<iostream>
#include<numeric>   // std::gcd

class Fraction {
  public:
    Fraction (int num , int den) : num_(num) , den_(den) {
      int g = std::gcd(num_ , den_); // Greatest common divisor
      num_/=g;
      den_/=g;
    }
    int num () const {return num_;}
    int den () const { return den_;}
  
  private:
    int num_;
    int den_;  

};

Fraction operator+(const Fraction& a , const Fraction& b) {
   int newNum = a.num() * b.den() + b.num() * a.den();
   int newDen = a.den() * b.den();

   return Fraction (newNum , newDen);
}

bool operator == (const Fraction& a, const Fraction& b){
     return a.num() * b.den() == b.num() * a.den();
}

std::ostream& operator << (std::ostream& os , const Fraction& f){
  os << f.num() << "/" << f.den();
  return os;
}

int main() {
    Fraction a(1, 2);
    Fraction b(1, 3);
    std::cout << a << " + " << b << " = " << a + b << '\n';
    std::cout << Fraction(6, 8) << '\n';
}