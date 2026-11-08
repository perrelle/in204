#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int read_file(char const *filename) {
  char const* error;

  // Open to open the file in binary mode
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    error = strerror(errno);
    goto error_handling;
  }

  // Read the 4-byte magic number
  uint32_t magic = 0;
  if (fread(&magic, sizeof(uint32_t), 1, file) != 1) {
    if (feof(file))
      error = "File is too short";
    else
      error = "Failed reading the magic number";
    goto error_handling;
  }

  // Validate the magic number
  if (magic != 0x4947414D) {
    error = "Invalid file format";
    goto error_handling;
  }

  // Read the rest of the file payload
  char buffer[BUFFER_SIZE];
  size_t bytesRead = 0;
  while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
    if (ferror(file)) {
      error = "An error occurred while reading";
      goto error_handling;
    }

    fwrite(buffer, 1, bytesRead, stdout); // Print the payload to stdout
  }

  fclose(file);
  return 0;

error_handling:
  fprintf(stderr, "Cannot read file '%s': %s.\n", filename, error);
  if (file != NULL)
    fclose(file);
  return 1;
}

int main() {
  char const *filename = "data.bin";
  return read_file(filename);
}
