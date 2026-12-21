#include<iostream>
#include<string>

class IntBuffer{
  public:
    IntBuffer( int size ): size_(size) ,data_(new int[size]{}){
      std::cout<< "Allocate "<< size_ << '\n';
    }
    ~IntBuffer(){
      std::cout<<"Free: "<< size_<<'\n';
      delete[] data_;
    }
    int& at(int i) {return data_[i];}
    int size() const {return size_;}


  private:
    int size_;
    int* data_;  

};
 
void work(){
  IntBuffer buf(5);
  buf.at(0) = 42;
}

int main(){
  IntBuffer a(3);
  a.at(0)=10;
  a.at(1)=20;
  a.at(2)=30;

  for(int i=0;i<a.size();++i){
    std::cout<< a.at(i) <<'\n';
  }
  {
    IntBuffer b(5);
  }
  std::cout<<"After block"<<'\n';

}