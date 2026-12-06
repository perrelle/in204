#include <iostream>
#include <memory>

int main() {
  std::shared_ptr p1 = std::make_shared<int>();
  std::cout << p1.use_count() << std::endl;

  {
    std::shared_ptr p2 = p1;
    std::cout << p1.use_count() << std::endl;
  }

  std::cout << p1.use_count() << std::endl;
}

