#include "IO/IO.hpp"
#include "common.hpp"
#include <memory>
#include <iostream>


void IO::check_open() const { 
  if (closed())
    throw HTTP::IOException("Stream is closed");
}

ssize_t IO::readline(char buff[], size_t limit, bool chomp) {
  check_open();

  char tmp[limit];
  auto count = peek(tmp, limit);
  if (count >= 0) {
    if (count == 0) return 0; // EOF
    auto writable = count;
    auto skippable = writable;

    auto delimiter = std::find(tmp, tmp + count, '\n');
    if (delimiter != tmp + count) {
      skippable = writable = delimiter - tmp + 1;

      if (chomp && writable > 0 && tmp[writable - 1] == '\n') {
        writable--;

        if (writable > 0 && tmp[writable - 1] == '\r') {
          writable--;
        }
      }
    }
    memcpy(buff, tmp, writable);
    skip(skippable);
    return writable;
  }

  // If not peekable IO, then read slowly
  auto chr = buff;
  ssize_t res;
  *chr = '\0'; // So we can check if nothing could be read

  while (chr - buff < limit && (res = read(chr, 1)) > 0) {
    if (*chr == '\n') break;
    chr++;
  }

  if (chomp && *chr == '\n') {
    chr--;
    if (chr > buff && *chr == '\r') chr--;
  } else if (*chr != '\n') {
    chr--; // When there is no line break, we end up having chr pointing one char ahead
  }

  if (res == -1) return -1;
  if (*chr == '\0') return 0;
  return chr - buff + 1;
};

void IO::skip(size_t bytes_count) {
  char buffer[DEFAULT_BUFFER_SIZE];
  while (bytes_count > 0) {
    auto read_count = read(buffer, 
         std::min(bytes_count, sizeof(buffer)));
    if (read_count == 0) throw EOFError();
    bytes_count -= read_count;
  }
}

ssize_t IO::peek(char buff[], size_t limit) {
  return -1;
}