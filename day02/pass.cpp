#include<iostream>
#include<string>

// 1. Large type, read only → const reference (no copy, no changes)
void print_message(const std::string& msg){
  std::cout<< msg <<'\n';
  //msg = "changed";   // ← uncomment for the "break it" task
  
}
// 2. Must change the caller's variable → reference
void double_value(int& x){
  x = x * 2;
}

// 3. Small type, read only → by value, and return the result
int cube(int x){
  return x * x * x;
}
// 4. May be "nothing" → pointer. const int*: can read, can't change the value
void print_if_valid(const int* p){
  if(p == nullptr){
    std::cout<< "No value\n";
    return;
  }
  std::cout<< "Value: "<< *p <<'\n';
}
int main(){
  std::string greeting = "Hello, Rajan!";
  print_message(greeting);

  int n = 5;
  double_value(n);
  std::cout<<"After double: "<< n << '\n';
  std::cout << "Cube of 3: " << cube(3) << '\n';
  std::cout<<"n is still: "<< n << '\n';
  
  print_if_valid(&n);
  print_if_valid(nullptr);

}


