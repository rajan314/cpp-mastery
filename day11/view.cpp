#include<iostream>
#include<string>
#include<string_view>

// step 1:function to print word inside bracket 

void print_word(std::string_view w){
  std::cout<<"[" << w << "]"<<'\n';
}

int main(){
  //Step 2: create a string view
  std::string_view cmd = "BUY INFY 100";
  
  //Step 3: Find the first space
  auto first = cmd.find(' ');

  // step 3 : extract and print the first word
  auto word1 = cmd.substr(0,first);
  print_word(word1);

  // Step 5: Find the second space
    auto second = cmd.find(' ', first + 1);

  // Step 6: Extract and print the second word
   auto word2 = cmd.substr(first + 1, second - first - 1);
    print_word(word2);

   return 0;
}

