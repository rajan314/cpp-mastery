#include<iostream>
#include<string>
#include<vector>

template <typename T>
T max_of(const T& a, const T& b){
  return a > b ? a : b;
}

template <typename T>
void print_all (const std::vector<T>& v){
  for(const T& x : v){
    std::cout<< x << ' ';
  }
  std::cout<< '\n';
}




int main(){
  std::cout<< max_of(3,7) <<'\n';
  std::cout<< max_of(3.5,1.5)<<'\n';
  std::cout<< max_of(std::string("INFY"), std::string("TCS"))<<'\n';

  std::vector<int> numbers = {10, 20, 30, 40};
  print_all(numbers);

  std::vector<std::string> names = {"Rajan", "Amit", "Rahul"};
  print_all(names);


}