#include<iostream>

class IntBuffer{
  public:
    IntBuffer( int size ): size_(size) ,data_(new int[size]{}){
      std::cout<< "Allocate "<< size_ << '\n';
    }
    IntBuffer(const IntBuffer& other) : size_(other.size_), data_(new int[other.size_]) {   // a NEW array
      for (int i = 0; i<size_;++i){
        data_[i] =  other.data_[i]; 
      }
    std::cout << "Copy " << size_ << '\n';
}    
    IntBuffer& operator = (const IntBuffer& other ){
      if(this == &other){   // 1. Self-assignment: a = a;
        return *this;
      }
      int* new_data = new int [other.size_];  // 2. allocate the new array first
      for( int i = 0; i < other.size_; ++i){
        new_data[i] = other.data_[i];    // 3. copy the values
      }
      delete[] data_;     // 4. free my old array
      data_ = new_data;      // 5. take the new one 
      size_ = other.size_; 
      std::cout<<"Assign " << size_ << '\n';
      return *this;     // 6. return myself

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

int main(){
  IntBuffer a(3);
  a.at(0) = 10;

  IntBuffer b = a;
  b.at(0) = 33;

  std::cout<< "a[0] = " << a.at(0) << '\n';

  IntBuffer  c(5);
  c = a;
  std::cout << "c size = " << c.size() << ", c[0] = " << c.at(0) <<'\n';

}