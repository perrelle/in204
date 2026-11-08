
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <ios>

constexpr size_t BUFFER_SIZE = 1024;

void read_file(const std::string filename) {
  std::ifstream file;

  // Set fil to throw exceptions on failures
  file.exceptions(std::ios::failbit | std::ios::badbit);

  // Open to open the file in binary mode
  file.open(filename, std::ios::binary);

  // Read the 4-byte magic number
  uint32_t magic = 0;
  file.read(reinterpret_cast<char*>(&magic), sizeof(uint32_t));

  // Validate the magic number
  if (magic != 0x4947414D) {
    throw std::runtime_error("Invalid file format.");
  }

  // Read the rest of the file payload
  char buffer[BUFFER_SIZE];
  file.exceptions(std::ios::badbit); // Disable 'EOF' exceptions
  while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
    std::cout.write(buffer, file.gcount()); // Print the payload to stdout
  }
}

int main() {
  std::string filename = "data.bin";
  try {
    read_file(filename);
    return 0;
  }
  catch (const std::exception& e) {
    std::cerr
      << "Cannot read file '" << filename << "': "
      << e.what() << std::endl;
    return 1;
  }
}
