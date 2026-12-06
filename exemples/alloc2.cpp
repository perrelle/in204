#include <chrono>
#include <thread>

using namespace std::chrono_literals;

int main() {
  for (int i = 0; i < 100; i++) {
    int *p = new int [0x40000000];
    std::this_thread::sleep_for(1ms);

    for (size_t j = 0; j < 0x40000000; j ++) {
      p[j] = 0;
    }
  }
}
