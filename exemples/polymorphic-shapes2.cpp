#include <vector>
#include <iostream>

struct Point {
  double x, y;
};

class Shape {
  Point center;

public:
  Shape(Point center) : center(center) {}

  virtual double area() const = 0;
};

class Square : public Shape {
  double side;

public:
  Square(Point center, double side) : Shape(center), side(side) {}

  double area() const override {
    return side * side;
  }
};

class Circle : public Shape {
  double radius;

public:
  Circle(Point center, double radius) : Shape(center), radius(radius) {}

  double area() const override {
    const float pi = 3.14159265f;
    return pi * radius * radius;
  }
};

int main() {
  // Build an heterogeneous vector of shapes 
  std::vector<Shape*> shapes{
    new Square({1,1}, 2),
    new Circle({3,3}, 1),
    new Square({3,1}, 1)
  };

  // Compute the total area of the set of shapes
  double total_area = 0.0;
  for (Shape* s : shapes) {
    total_area += s->area();
  }

  // Print the result
  std::cout
    << "The total area is "
    << total_area
    << std::endl;

  return 0;
}
