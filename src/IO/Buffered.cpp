#include "IO/Buffered.hpp"
#include "common.hpp"

size_t rindex(const char buff[], size_t count, char n) {
  for (auto i = count - 1; i >= 0; i--) {
    if (buff[i] == n)
      return i;
  }
  return -1;
}

char *BufferedIO::out_buffer() {
  if (!!out_buff) return out_buff;
  out_buff = new char[buffer_size];
  return out_buff;
}

char *BufferedIO::in_buffer() {
  if (!!in_buff) return in_buff;
  in_buff = new char[buffer_size];
  return in_buff;
}

void BufferedIO::fill_buffer() {
  auto in_buff = in_buffer();
  in_buff_rem_size = unbuffered_read(in_buff, buffer_size);
  in_buff_rem = in_buff;
}

ssize_t BufferedIO::write(const char buff[], size_t count) {
  check_open();
  if (count == 0) return 0;
  
  size_t written = 0;
  if (flush_on_new_line) {
    auto index = rindex(buff, count, '\n');
    if ( index >= 0 ) {
      flush();
      index++;
      written += unbuffered_write(buff, index);
      buff += index;
      count -= index;
    }
  }

  if (count >= buffer_size) {
    flush();
    return unbuffered_write(buff, count) + written;
  }

  if (count > buffer_size - out_count)
    flush();

  memcpy(out_buffer() + out_count, buff, count);
  out_count += count;
  return written + count;
}

ssize_t BufferedIO::read(char buff[], size_t count) {
  check_open();
  if (count == 0) return 0;

  if (in_buff_rem_size == 0) {
    if (!read_buffering || count >= buffer_size / 2)
      return unbuffered_read(buff, count);
    else {
      fill_buffer();
      if (in_buff_rem_size == 0) return 0;
    }
  }

  auto to_read = std::min(count, in_buff_rem_size);
  memcpy(buff, in_buff_rem, to_read);
  in_buff_rem += to_read;
  in_buff_rem_size -= to_read;
  return to_read;
}

ssize_t BufferedIO::peek(char buff[], size_t limit) {
  check_open();

  if (in_buff_rem_size == 0) {
    fill_buffer();

    if (in_buff_rem_size == 0) return 0;
  }

  auto bytes = std::min(limit, in_buff_rem_size);
  std::memcpy(buff, in_buff_rem, bytes);
  return bytes;
}

void BufferedIO::flush() {
  unbuffered_write(out_buffer(), out_count);
  unbuffered_flush();
  out_count = 0;
}

void BufferedIO::close() {
  HTTP::Finally f{[this] {unbuffered_close();}};
  if(out_count > 0) flush();
}