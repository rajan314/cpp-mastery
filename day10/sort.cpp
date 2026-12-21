#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
  std::vector<int> v = {50, 20, 40, 10, 30};
  for (auto it = v.begin(); it != v.end(); ++it)
  {
    std::cout << *it << " ";
  }
  std::cout << '\n';
  std::sort(v.begin(), v.end());
  for (auto it = v.begin(); it != v.end(); ++it)
  {
    std::cout << *it << " ";
  }
  std::cout << '\n';

  std::sort(v.begin(), v.end(), [](int a, int b)
            { return a > b; });
  for (auto it = v.begin(); it != v.end(); ++it)
  {
    std::cout << *it << " ";
  }
  std::cout << '\n';
}