#include <iostream>
#include <chrono>
#include <vector>

constexpr int N = 4000; // 4000 * 4000 ints  = 64MB

int main()
{
  std::vector<int> grid(N * N, 1); // every element = 1

  // ---- row by row -----
  auto start = std::chrono::steady_clock::now();
  long long sum = 0;
  for (int row = 0; row < N; ++row)
  {
    for (int col = 0; col < N; ++col)
    {
      sum += grid[row * N + col];
    }
  }
  auto end = std::chrono::steady_clock::now();
  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
  std::cout << "row by row: sum = " << sum << ", " << ms << " ms\n";

  // ---- column by column: YOU write this ----
  auto start2 = std::chrono::steady_clock::now();

  long long sum2 = 0;
  for (int col = 0; col < N; ++col)
  {
    for (int row = 0; row < N; ++row)
    {
      sum2 += grid[row * N + col];
    }
  }
  auto end2 = std::chrono::steady_clock::now();

  auto ms2 = std::chrono::duration_cast<
                 std::chrono::milliseconds>(end2 - start2)
                 .count();

  std::cout << "column by column: sum = " << sum2
            << ", " << ms2 << " ms\n";
}
