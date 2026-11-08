#include <iostream>
#include <new>

int main() {
  try {
    unsigned long long size = 10000000000ULL; 
    int* array = new int[size];

    std::cout << "Allocation successful" << std::endl;

    delete [] array;
  } catch (std::bad_alloc const& e) {
    std::cerr << "Allocation failed: " << e.what() << std::endl;
  }
}
