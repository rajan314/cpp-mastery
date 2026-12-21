#include<iostream>
#include<string>
#include<utility>
#include<memory>

struct Tracker{
  std:: string name;
  Tracker(std:: string n): name(n){
    std::cout<<"Create "<<name <<'\n';
  }
  ~Tracker(){
    std::cout<<"Destroy "<<name<<'\n';
  }
};

int main(){
  auto p = std::make_shared<Tracker>("S");
  std::cout<<"count: "<<p.use_count()<<'\n';

  {
    auto q = p;         //copy -> +1
    std::cout<<"count: "<<p.use_count()<<'\n';
    auto r = q;           //copy -> +1
    std::cout<< "count:" << p.use_count()<< '\n';
  }
  std::cout<< "count: "<<p.use_count()<<'\n';

  std::weak_ptr<Tracker> w = p;        // observes, doesn't own
  std::cout<< "count with weak: "<< p.use_count()<< '\n';

}