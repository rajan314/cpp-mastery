#include<iostream>
#include<thread>
#include<atomic>

std::atomic<int> count {0};

void increment (int times) {
  for(int i = 0 ; i < times ; ++i){
    ++count;
  }
}

int main(){
  {
    std::jthread t1( increment, 1'000'000);
    std::jthread t2( increment, 1'000'000);
 }    // both threads joined here 
  std::cout<<"Count = "<< count.load() << '\n';
}