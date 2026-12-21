#include<iostream>
#include<vector>

int main(){
  std::vector<int> v;
  v.reserve(10);
  for(int i = 0; i< 11 ;++i){
    v.push_back(i);
    std::cout<< "size "<< v.size()
             << ", capacity "<<v.capacity()
             <<", address of v[0] "<< &v[0]<< '\n'; 
  }
  
}