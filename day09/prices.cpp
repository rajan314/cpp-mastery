#include<iostream>
#include<string>
#include<unordered_map>
#include<map>

int main(){
  // TODO 1: Create an unordered_map with 3 stocks 
  std::map<std::string, double> prices = {
    {"INFY", 1055.50},
    {"TCS",3800.00},
    {"WIPRO",650.25}
  };

  //TODO 2: Print INFY price
  std::cout<< "INFY Price: "<< prices["INFY"] << '\n';

  // TODO 3 : Check whether wipro exist using count()
  if(prices.count("WIPRO")){
    std::cout<< "WIPRO exists\n";
  }else{
    std::cout<<"WIPRO does not exist\n";
  }
  if(prices.count("HDFC")){
    std::cout<< "HDFC exists\n";
  }else{
    std::cout<<"HDFC does not exist\n";
  }

  // TODO 4: Loop over all pairs 
  std::cout << "\n All stock prices: \n";

  for(const auto& [symbol , price]:prices){
    std::cout<< symbol << " : "<< price << '\n';
  }
  return 0;
}

