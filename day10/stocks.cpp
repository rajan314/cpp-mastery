#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

struct Stock
{
  std::string symbol;
  double price;
};

void print(const std::vector<Stock> &stocks)
{
  for (const Stock &stock : stocks)
  {
    std::cout << stock.symbol << " : " << stock.price << '\n';
  }
  std::cout << " ----------------------- \n";
}

int main()
{
  std::vector<Stock> stocks = {
      {"TCS", 3000.0}, {"INFOSYS", 1500.0}, {"HCL", 990.0}, {"APPL", 500.0}, {"ADNIPRT", 140.0}};

  std::cout << "Original stocks: \n";
  print(stocks);

  // Sort by price (cheapest first)
  std::sort(stocks.begin(), stocks.end(), [](const Stock &a, const Stock &b)
            { return a.price < b.price; });

  std::cout << "Sorted by price: \n";
  print(stocks);

  // sort by symbol alphabetically

  std::sort(stocks.begin(), stocks.end(), [](const Stock &a, const Stock &b)
            { return a.symbol < b.symbol; });
  std::cout << "Sorted by symbol:\n";
  print(stocks);

  // find_if : FInd Existing stocks

  auto found = std::find_if(
      stocks.begin(), stocks.end(),
      [](const Stock &s)
      {
        return s.symbol == "TCS";
      });

  if (found != stocks.end())
  {
    std::cout << "Found: " << found->symbol
              << " at " << found->price << '\n';
  }

  // Find a stock that doesnt exist
  auto missing = std::find_if(
      stocks.begin(), stocks.end(),
      [](const Stock &s)
      {
        return s.symbol == "APPLE";
      });

  if (missing == stocks.end())
  {
    std::cout << "APPLE not found\n";
  }
  // 5. count_if: Count stocks below a limit
  double limit = 1000;

  int count = std::count_if(
      stocks.begin(), stocks.end(),
      [limit](const Stock &s)
      {
        return s.price < limit;
      });

  std::cout << "Stocks below " << limit
            << ": " << count << '\n';

  // 6. max_element: Most expensive stock
  auto expensive = std::max_element(
      stocks.begin(), stocks.end(),
      [](const Stock &a, const Stock &b)
      {
        return a.price < b.price;
      });

  if (expensive != stocks.end())
  {
    std::cout << "Most expensive: "
              << expensive->symbol
              << " at " << expensive->price << '\n';
  }

  return 0;
}
