#include<iostream>
#include<memory>
#include<string>
#include<vector>

class Shape{
  public:
    virtual ~Shape() = default;
    virtual double area() const= 0;
    virtual std:: string name() const = 0 ;
};

class Circle : public Shape {
  public:
    Circle(double r) : r_(r){}
    double area() const override { 
      return 3.14159  * r_ * r_;
    }
    std::string name() const  override{
      return "Circle";
    }

  private:
    double r_;    
};
class Rectangle : public Shape {
  public:
   Rectangle (double width, double height): width_(width), height_(height){}
   double area() const override {
          return height_*width_;
   }
   std::string name() const  override{
      return "Rectangle";
    }  
  
  private:
    double width_;
    double height_; 
};
class Square : public Shape {
  public:
   Square (double side): side_(side){}
   double area() const override {
          return side_*side_;
   }
   std::string name() const  override{
      return "Square";
    }  
  
  private:
    double side_;
     
};
double total_area(const std::vector<std::unique_ptr<Shape>>& shapes) {
    double total = 0;
    for ( const auto& shape : shapes){
      total += shape->area();
    }
    

    return total;
}

int main(){
  std::vector<std::unique_ptr<Shape>> shapes;
  shapes.push_back(std::make_unique<Circle>(1));
  shapes.push_back(std::make_unique<Rectangle>(2,3));
  shapes.push_back(std::make_unique<Square>(2));


  for(const auto& s  : shapes) {
    std::cout<< s->name() <<": "<< s->area() << '\n';
  }
  std::cout<<"Total: "<<total_area(shapes) << '\n';
}
