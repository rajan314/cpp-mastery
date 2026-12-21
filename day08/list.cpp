#include <iostream>
#include <memory>
#include <utility>

struct Node {
  int value;
  std::unique_ptr<Node> next;
  Node(int v):value(v){
    std::cout<<"Create "<< value <<'\n';
  }
  ~Node(){
    std::cout<< "Destroy "<<value << '\n';
  }

};
class LinkedList {
  public:
    void push_front(int value){
      auto new_node = std::make_unique<Node>(value);
      //TODO 1: new_node's next takes ownership of head
      new_node->next = std::move(head_);

      //TODO 2: head takes ownership of new_node
      head_= std::move(new_node);
    }
    void pop_front(){
      if(head_ == nullptr){
        return;
      }
      head_ = std::move(head_->next);
    }

    void print() const{
      Node * cur = head_.get();
      while(cur != nullptr){
        std::cout<<cur->value<<' ';
        cur=cur->next.get();
      }
      std::cout<<'\n';

    }
  private:
     std::unique_ptr<Node> head_;  
};

int main(){
  LinkedList list;
  list.push_front(30);
  list.push_front(20);
  list.push_front(10);

  list.print();
  list.pop_front();
  list.print();
  std::cout<<"End of main()\n";

}