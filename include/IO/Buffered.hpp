#ifndef BUFFERED_HPP
#define BUFFERED_HPP

#include "IO.hpp"

class BufferedIO : public IO {
private:
  size_t buffer_size, in_buff_rem_size;
  char *out_buff, *in_buff, *in_buff_rem;
  bool read_buffering;

  char *out_buffer();
  char *in_buffer();
  void fill_buffer();
protected:
  bool flush_on_new_line;
  size_t out_count;
public:

  BufferedIO(size_t buffer_size = IO::DEFAULT_BUFFER_SIZE) : 
      buffer_size(buffer_size),
      out_buff(nullptr), 
      in_buff(nullptr),
      in_buff_rem(nullptr),
      flush_on_new_line(false), 
      out_count(0),
      in_buff_rem_size(0),
      read_buffering(true)
  {}
  
  virtual ~BufferedIO() {
    if (!!out_buff) delete[] out_buff;
    if (!!in_buff) delete[] in_buff;
  }

  virtual ssize_t unbuffered_read(char buff[], size_t count) = 0;

  virtual ssize_t unbuffered_write(const char buff[], size_t count) = 0;

  virtual void unbuffered_flush() = 0;

  virtual void unbuffered_close() = 0;

  ssize_t write(const char buff[], size_t count) override;

  ssize_t read(char buff[], size_t count) override;

  ssize_t peek(char buff[], size_t limit = std::numeric_limits<int>::max()) override;

  void flush() override;

  void close() override;
};

#endif