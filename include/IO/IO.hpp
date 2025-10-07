#ifndef IO_HPP
#define IO_HPP

#include <stdlib.h>
#include <string>
#include "Status.hpp"

class IO {
protected:
  virtual void check_open() const;
public:

  class EOFError : public std::runtime_error {
  public:
    EOFError() : std::runtime_error("") {}
  };

  static const int DEFAULT_BUFFER_SIZE = 32768; // 32 KB

  virtual ssize_t write(const char buff[], size_t count) = 0;

  virtual ssize_t read(char buff[], size_t count) = 0;

  virtual ssize_t readline(char buff[], size_t limit = std::numeric_limits<int>::max(), bool chomp = false);

  virtual void skip(size_t bytes_count);

  virtual ssize_t peek(char buff[], size_t limit = std::numeric_limits<int>::max());

  virtual void flush() {}

  virtual void close() {}

  virtual inline bool closed() const { return false; }
};

typedef std::shared_ptr<IO> IO_ptr;

inline IO& operator<<(IO& io, const std::string &str) {
  io.write(str.c_str(), str.size());
  return io;
}

inline IO& operator<<(IO* const io, const std::string &str) {
  return (*io) << str;
}

inline IO& operator<<(IO& io, const char* str) {
  io.write(str, strlen(str));
  return io;
}

template<typename T>
inline IO& operator<<(IO& io, const T obj) {
  return io << std::to_string(obj);
}

template<typename T>
inline IO& operator<<(IO* const io, const T obj) {
  return io << std::to_string(obj);
}

template<>
inline IO& operator<<(IO& io, HTTP::Status status) {
  return io << to_int(status);
}

template<>
inline IO& operator<<(IO* const io, HTTP::Status status) {
  return *io << to_int(status);
}

#endif