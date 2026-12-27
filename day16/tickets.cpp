#include <iostream>
#include <atomic>
#include <thread>
#include <vector>
#include<mutex>


std::mutex m;

void buy(int attempts)
{
  for (int i = 0; i < attempts; i++)
  {
    std::lock_guard<std::mutex> lock(m);
    if (tickets > 0)
    {
      --tickets;
    }
  }
}

int main()
{
  {
    std::vector<std::jthread> buyers;
    for (int i = 0; i < 4; ++i)
    {
      buyers.emplace_back(buy, 10'000);
    }
    
  }
  std::cout << "tickets left = " << tickets.load() << '\n';
}