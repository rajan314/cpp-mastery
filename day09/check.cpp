#include<iostream>
#include<map>
#include<string>
#include<vector>

int main(){
  std::vector<int> a;
  a.reserve(10);
  std::cout<<"reserve: size" << a.size() <<", capacity "<< a.capacity()<<'\n';

  std::vector<int> b;
  b.resize(10);
  std::cout<<"resize: size"<< b.size() <<", capacity "<< b.capacity()<<'\n';

  std::map<std::string, double> prices = {{"INFY", 1500.0}};
  std::cout << "before: " << prices.size() << " stock(s)\n";
  std::cout << "WIPRO = " << prices["WIPRO"] << '\n';   // just "reading"...
  std::cout << "after:  " << prices.size() << " stock(s)\n";
}