#include<iostream>

void add_one_copy(int x){
   x = 1 + x;
}

void add_one_ref(int& x){
  x = x + 1;
}

void swap_values(int& x , int& y){
   int temp = x;
   x=y;
   y=temp;

}
int main(){
  int a=5;

  add_one_copy(a);
  std::cout<< "After copy: "<< a << '\n';

  add_one_ref(a);
  std::cout<<"After ref: "<< a << '\n';

  int x=3,y=7;
  swap_values( x , y );

  std::cout<<"After swap: x = "<< x << ", y = " << y << '\n';
}