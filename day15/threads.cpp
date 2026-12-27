#include <iostream>
#include <thread>

void count_to(int id, int n)
{
  for (int i = 1; i <= n; ++i)
  {
    std::cout << "Thread " << id << ": " << i << '\n';
  }
}

int main()
{
  std::jthread t1(count_to, 1, 3);
  std::jthread t2(count_to, 2, 3);
  std::jthread t3(count_to, 3, 3);

  
}