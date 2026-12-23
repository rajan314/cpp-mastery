#include<iostream>

#include "calc.h"

int main() {
   std::cout<<"Total: "<< calc::add(10,4) <<'\n';
   std::cout<<"Difference: " <<calc::subtract(10,4) <<'\n';
   std::cout<<"Product: "<<calc:: multiply(10,4) <<'\n';
}