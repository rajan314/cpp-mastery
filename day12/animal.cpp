#include<iostream>
#include<string>
#include<memory>
#include<vector>

class Animal {
  public:
    Animal(std::string name): name_(name){}
    virtual ~Animal() = default;     // 1. Virtual Destructor
    void breathe() const {
       std::cout<< name_ << "breathes \n";
    }
    virtual void speak() const{                 // 2. virtual
      std::cout<< name_ << "makes a sound\n";
    }
  protected:
    std::string name_;  
};

class Dog : public Animal {
  public:
    Dog(std::string name) : Animal(name){}   // call the base constructor
    void speak() const override  {            // 3. override 
      std::cout << name_ << "barks \n";    // Dog's own versatile
    }
};

class Cat : public Animal {
    public:
      Cat(std::string name) : Animal(name){}
      void speak() const override {
        std::cout<< name_ << "Meows"<< '\n';
      }
};

int main(){
  Dog d("Rex");
  Animal& a = d;
  a.speak();

  std::vector<std::unique_ptr<Animal>> zoo;
  zoo.push_back(std::make_unique<Dog>("Rex"));
  zoo.push_back(std::make_unique<Cat>("Tom"));
  for ( const auto& animal : zoo ){
    animal->speak();
  }
}
