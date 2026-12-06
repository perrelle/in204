#include <chrono>
#include <thread>

using namespace std::chrono_literals;

int main() {
  for (int i = 0; i < 1000000; i++) {
    int *p = new int [0x100000000];
    std::this_thread::sleep_for(1ms);
  }
}
