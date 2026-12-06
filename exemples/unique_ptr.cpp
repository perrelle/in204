#include <iostream>
#include <memory>

class C {
public:
  int x;

  C() {
    std::cout << "C::C()" << std::endl;
  }

  ~C() {
    std::cout << "C::~C()" << std::endl;
  }
};

int main() {
  std::cout << "start of the program" << std::endl;
  
  {
    std::cout << "start of the block" << std::endl;
    std::unique_ptr p = std::make_unique<C>();
    p->x = 0;
    std::cout << "end of the block" << std::endl;
  }

  std::cout << "end of the program" << std::endl;
}

