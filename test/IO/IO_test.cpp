#include <gtest/gtest.h>
#include "IO/IO.hpp"
#include <sstream>
#include <iostream>

static bool g_flush = false;

class IOTest : public IO {
  bool __closed = false;
  ssize_t size = -1;
  std::stringstream __io;
public:
    ssize_t write(const char* obj, size_t count) override {
        __io.write(obj, count);
        size = size == -1 ? count : size + count;
        return count; // Simulate writing by returning the count
    }

    ssize_t read(char* obj, size_t count) override {
        if (size == -1) return -1;
        if (size == 0) return 0;
        auto bytes = std::min(count, __io.str().size());
        __io.read(obj, bytes);
        size -= bytes;
        return bytes; 
    }

    void flush() override {
        // Simulate flushing
        g_flush = true;
    }

    void close() override {
        // Simulate closing the stream
        __closed = true;
    }

    bool closed() const override {
        return __closed; // Simulate an open stream
    }
};

TEST(IOTest, Write) {
    IOTest io;
    const char* data = "Hello, World!";
    size_t count = io.write(data, 13);
    EXPECT_EQ(count, 13); // Expect to write all bytes
}

TEST(IOTest, Read) {
    IOTest io;
    char buffer[20];
    auto str = "Hello fantastic world! \r\n This is a welcome";
    io.write(str, std::strlen(str));

    size_t count = io.read(buffer, 13);
    EXPECT_EQ(count, 13); // Expect to read all bytes
    EXPECT_TRUE(std::memcmp(buffer, "Hello fantastic wor", count) == 0);
}

TEST(IOTest, ReadLine) {
    IOTest io;
    char buffer[50];
    auto str = "Hello fantastic world! \r\n This is a welcome";
    io.write(str, std::strlen(str));

    size_t count = io.readline(buffer, 50);
    EXPECT_EQ(count, std::strlen("Hello fantastic world! \r\n"));
    EXPECT_TRUE(std::memcmp(buffer, "Hello fantastic world! \r\n", count) == 0);

    count = io.readline(buffer, 50);
    EXPECT_EQ(count, std::strlen(" This is a welcome"));
    EXPECT_TRUE(std::memcmp(buffer, " This is a welcome", count) == 0);

    io.write(str, std::strlen(str));
    count = io.readline(buffer, 50, true);
    EXPECT_EQ(count, std::strlen("Hello fantastic world! "));
    EXPECT_TRUE(std::memcmp(buffer, "Hello fantastic world! ", count) == 0);
}

TEST(IOTest, Peek) {
    IOTest io;
    char buffer[20];
    auto count = io.peek(buffer, 20);
    EXPECT_EQ(count, static_cast<ssize_t>(-1)); // Expect peek to return -1 as not implemented
}

TEST(IOTest, Flush) {
    IOTest io;
    g_flush = false; // Reset the flush flag
    EXPECT_NO_THROW(io.flush()); // Expect no exception on flush
    EXPECT_TRUE(g_flush); // Expect the flush flag to be set
}

TEST(IOTest, Close) {
    IOTest io;
    EXPECT_NO_THROW(io.close()); // Expect no exception on close
    EXPECT_TRUE(io.closed()); // Expect the stream to be closed
}

TEST(IOTest, Closed) {
    IOTest io;
    EXPECT_FALSE(io.closed()); // Expect the stream to be open initially
    io.close();
    EXPECT_TRUE(io.closed()); // Expect the stream to be closed after calling close
}