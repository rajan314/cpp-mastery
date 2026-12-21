#include<iostream>
#include<string>
#include<unordered_map>
#include<optional>

std::optional<double> find_price(
  const std::unordered_map <std::string , double> &prices,
  const std::string& symbol
){
   auto it = prices.find(symbol);
   if(it == prices.end()){
    return std::nullopt;
   }
   return it->second;
}

int main(){
  std::unordered_map <std::string , double> prices ={
  {"AAPL",225.50},{"TSLA", 350.25},{"MSFT", 420.75}

};

  auto result = find_price (prices,"AAPL");
  
  if(result){
    std::cout<<"AAPL Price: " << *result << '\n';
  }
  else {
    std::cout<<"AAPL: not found"<<'\n';
  }

  // Task B : Look up a missing stock
  auto missing = find_price(prices , "GOOG");
  if(missing){
    std::cout<<"GOOG Price" << *missing <<'\n';
  }
  else{
    std::cout<<"GOOG: not found" <<'\n';
  }  
  std::cout<< "GOOG Price with default: "<<missing.value_or(0.0) <<'\n';

  return 0;
}
