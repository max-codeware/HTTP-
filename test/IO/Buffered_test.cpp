#include <gtest/gtest.h>
#include "IO/Buffered.hpp"
#include <sstream>
#include <iostream>

static bool g_unbuffered_flush_called = false;
static bool g_unbuffered_close_called = false;

class BufferedIOTest : public BufferedIO {
  std::stringstream &__io;
public:
  BufferedIOTest(std::stringstream &io, size_t buffer_size = IO::DEFAULT_BUFFER_SIZE) : __io(io), BufferedIO(buffer_size) {}

  ssize_t unbuffered_read(char buff[], size_t count) override {
    // Simulate reading by returning the count
    auto bytes = std::min(count, __io.str().size());
    __io.read(buff, bytes);
    return bytes;
  }

  ssize_t unbuffered_write(const char buff[], size_t count) override {
    __io.write(buff, count);
    return count; // Return the number of bytes written
  }

  void unbuffered_flush() override {
    // Simulate flushing
    g_unbuffered_flush_called = true;
  }

  void unbuffered_close() override {
    // Simulate closing
    g_unbuffered_close_called = true;
  }
};

TEST(BufferedIOTest, Write) {
  std::stringstream io;
  BufferedIOTest buffered_io(io);
  const char* data = "Hello, Buffered World!";
  size_t count = buffered_io.write(data, 22);
  EXPECT_EQ(count, 22); // Expect to write all bytes
  EXPECT_EQ(io.str(), ""); // Should not be written yet, as buffer is not flushed
  buffered_io.flush(); // Flush the buffer
  EXPECT_EQ(io.str(), "Hello, Buffered World!"); // Now it should be written
  g_unbuffered_flush_called = false; // Reset the flush flag
}

TEST(BufferedIOTest, Read) {
  std::stringstream io;
  BufferedIOTest buffered_io(io);
  const char* data = "Hello, Buffered World!";
  auto size = std::strlen(data);

  buffered_io.write(data, size);
  buffered_io.flush();

  auto buff_size = 100;
  char buffer[buff_size];

  size_t count = buffered_io.read(buffer, buff_size);
  EXPECT_EQ(count, std::strlen(data));
  EXPECT_EQ(std::string(buffer, count), "Hello, Buffered World!");
}

TEST(BufferedIOTest, ReadLine) {
  // This differs from IOTest because it uses the peek function
  std::stringstream io;
  BufferedIOTest buffered_io(io);
  char buffer[50];
  auto str = "Hello fantastic world! \r\n This is a welcome";
  io.write(str, std::strlen(str));

  size_t count = buffered_io.readline(buffer, 50);
  EXPECT_EQ(count, std::strlen("Hello fantastic world! \r\n"));
  EXPECT_TRUE(std::memcmp(buffer, "Hello fantastic world! \r\n", count) == 0);

  count = buffered_io.readline(buffer, 50);
  EXPECT_EQ(count, std::strlen(" This is a welcome"));
  EXPECT_TRUE(std::memcmp(buffer, " This is a welcome", count) == 0);

  io.write(str, std::strlen(str));
  count = buffered_io.readline(buffer, 50, true);
  EXPECT_EQ(count, std::strlen("Hello fantastic world! "));
  EXPECT_TRUE(std::memcmp(buffer, "Hello fantastic world! ", count) == 0);
}

TEST(BufferedIOTest, Peek) {
  std::stringstream io;
  BufferedIOTest buffered_io(io);
  const char* data = "Hello, Buffered World!";
  buffered_io.write(data, std::strlen(data));
  buffered_io.flush();

  char buffer[50];
  size_t count = buffered_io.peek(buffer, 50);
  EXPECT_EQ(count, std::strlen(data));
  EXPECT_TRUE(std::memcmp(buffer, data, count) == 0);
  EXPECT_TRUE(io.str() == data);
}

TEST(BufferedIOTest, Flush) {
  std::stringstream io;
  BufferedIOTest buffered_io(io);
  const char* data = "Hello, Buffered World!";
  buffered_io.write(data, 22);
  EXPECT_EQ(io.str(), ""); // Should not be written yet
  buffered_io.flush(); // Flush the buffer
  EXPECT_EQ(io.str(), "Hello, Buffered World!"); // Now it should be written
  EXPECT_TRUE(g_unbuffered_flush_called); // Check if unbuffered_flush was called
  g_unbuffered_flush_called = false; // Reset the flush flag
}

TEST(BufferedIOTest, Close) {
  std::stringstream io;
  BufferedIOTest buffered_io(io);
  const char* data = "Hello, Buffered World!";
  buffered_io.write(data, 22);
  EXPECT_EQ(io.str(), ""); // Should not be written yet
  buffered_io.close(); // Close the buffered IO
  EXPECT_EQ(io.str(), "Hello, Buffered World!"); // Should be written on close
  EXPECT_TRUE(g_unbuffered_close_called); // Check if unbuffered_close was called
  g_unbuffered_close_called = false; // Reset the close flag
  EXPECT_TRUE(g_unbuffered_flush_called);
  g_unbuffered_flush_called = false; // Reset the flush flag
}

