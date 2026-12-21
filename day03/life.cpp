#include<iostream>
#include<string>

struct Tracker {
  std::string name;
  Tracker(std::string n) : name(n) { std::cout<<"Create " << name<< '\n';}
  ~Tracker(){
    std::cout<< "Destroy "<< name << '\n';
  }
};

int main(){
  Tracker a("A");
  {
    Tracker b("B");
  }

  std::cout<< "After block \n";

  Tracker c("C");

}