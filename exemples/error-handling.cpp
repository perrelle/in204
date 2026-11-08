
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <ios>

constexpr size_t BUFFER_SIZE = 1024;

void read_file(const std::string filename) {
  // Open to open the file in binary mode
  std::ifstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open file.");
  }

  // Read the 4-byte magic number
  uint32_t magic = 0;
  file.read(reinterpret_cast<char*>(&magic), sizeof(uint32_t));
  if (file.gcount() != sizeof(uint32_t)) {
    if (file.eof()) {
      throw std::runtime_error("File is too short.");
    } else {
      throw std::runtime_error("Failed reading the magic number.");
    }
  }

  // Validate the magic number
  if (magic != 0x4947414D) {
    throw std::runtime_error("Invalid file format.");
  }

  // Read the rest of the file payload
  char buffer[BUFFER_SIZE];
  while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
    if (file.bad()) {
      throw std::runtime_error("An error occurred while reading.");
    }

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
