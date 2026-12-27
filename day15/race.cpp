#include<iostream>
#include<thread>
#include<mutex>

int count = 0;
std::mutex m;

void increment (int times) {
  for(int i = 0 ; i < times ; ++i){
    std::lock_guard<std::mutex> lock(m);
    ++count;
  }
}

int main(){
  {
    std::jthread t1( increment, 1'000'000);
    std::jthread t2( increment, 1'000'000);
 }    // both threads joined here 
  std::cout<<"count = "<< count << '\n';
}