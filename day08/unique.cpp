#include<iostream>
#include<memory>
#include<string>
#include<utility>

struct Tracker{
    std::string name;
    Tracker(std::string n): name(n){
      std::cout<< "Create "<< name << '\n';
    }
    ~Tracker(){
      std::cout<< "Destroy " << name << '\n';
    }
};

int main(){
// TODO 1: Create unique_ptr a
 std::unique_ptr<Tracker> a = std::make_unique<Tracker>("A");

 //Todo 2: Print a's name 
 std::cout<<a->name<<'\n';

 //Todo 3: Inner block
 {
  std::unique_ptr <Tracker> b = std::make_unique<Tracker>("B");

 }
 //Todo 4 : after the block print "After block"
 std::cout<<"After Block"<<'\n';

 //Todo 5: move a into a new unique_ptr called c
 std::unique_ptr<Tracker> c = std::move(a);

 //Todo 6: print whether a is empty: (a == nullptr)
 std::cout<< "Is a empty? "<< (a == nullptr) << '\n';

 

 return 0;


}