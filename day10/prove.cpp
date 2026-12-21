#include<algorithm>
#include<iostream>
#include<vector>

int main(){
  std::vector<int> v=  {5,8,5,3,5};
  std::cout<<"size before: " << v.size() << '\n';

  auto it = std::find_if(v.begin(),v.end(), [](int x){return x == 99;});
  std::cout<< "found 99? " << (it != v.end()) <<'\n';
  std::cout<< "size after find_if: "<< v.size() << '\n';

  auto n = std::count_if(v.begin(), v.end(), [](int x) { return x == 5; });
    std::cout << "how many 5s: " << n << '\n';
}