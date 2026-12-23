#include<stdexcept>
#include<iostream>
#include<string>

struct Tracker {
  std::string name;
  
  Tracker (std::string n) : name(n) {
    std::cout<< name << " constructed\n";
  }
  ~Tracker(){
    std::cout<< name << " destroyed \n";
  }

};
void risky(){
  Tracker t("Local");
  throw std::runtime_error("failed");
}

double safe_divide (double a , double b){
  if(b == 0){
    throw std::invalid_argument("division by zero");      // raise
  }
  return a / b;
}

int main(){
  try {
    std::cout<< safe_divide(10, 2)<<'\n';
    std::cout<< safe_divide(1 , 0)<< '\n';      // throws -> jump to catch
    std::cout<< "never printed \n";
  }
  catch (const std::invalid_argument& e){ // handle
    std::cout<< "Error: "<< e.what()<< '\n';  
  } 
  try{
    risky();
  }
  catch(const std:: runtime_error& e){
    std::cout<<"Runtime Error "<< e.what() << '\n';
  }
  risky();
}