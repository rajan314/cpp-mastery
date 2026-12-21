#include<iostream>
#include<string>

struct Tracker {
  std:: string name;
  Tracker(std::string n):name(n){std::cout<< "Create "<<name<< '\n';}
  ~Tracker(){std::cout<< "Destroy "<< name<< '\n';}
};

int main(){
  Tracker s("Stack");
  Tracker* t = new Tracker("Heap");

  std::cout<<"Using Heap: "<< t->name <<'\n';
  
 

}
