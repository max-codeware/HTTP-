#include "Headers.hpp"
#include <gtest/gtest.h>

TEST(HeadersTest, SetAndGetHeader) {
  HTTP::Headers headers;
  headers.set("Content-Type", "text/html");
  EXPECT_EQ(headers["Content-Type"], "text/html");
}

TEST(HeadersTest, AddHeader) {
  HTTP::Headers headers;
  EXPECT_TRUE(headers.add("Accept", "application/json"));
  EXPECT_EQ(headers["Accept"], "application/json");
}

TEST(HeaderTest, GetValue) {
  HTTP::Headers headers;
  headers.set("Content-Length", "1234");
  auto value = headers.get("Content-Length");
  ASSERT_TRUE(value.has_value());
  EXPECT_EQ(value->get(), std::vector<std::string>{"1234"});
}

TEST(HeadersTest, GetNonExistentHeader) {
  HTTP::Headers headers;
  auto value = headers.get("Non-Existent");
  EXPECT_FALSE(value.has_value());
}

TEST(HeadersTest, AddMultipleValues) {
  HTTP::Headers headers;
  headers.add("Set-Cookie", "sessionid=abc123");
  headers.add("Set-Cookie", "userid=42");
  EXPECT_EQ(headers["Set-Cookie"], "sessionid=abc123,userid=42");
}

TEST(HeadersTest, IncludeWordInHeader) {
  HTTP::Headers headers;
  headers.set("Cache-Control", "no-cache, no-store");
  EXPECT_TRUE(headers.include_word("Cache-Control", "no-cache"));
  EXPECT_FALSE(headers.include_word("Cache-Control", "private"));
}

TEST(HeadersTest, InvalidHeaderValue) {
  HTTP::Headers headers;
  EXPECT_FALSE(headers.add("Invalid-Header", "value with \n newline"));
  EXPECT_FALSE(headers.add("Invalid-Header", "value with \r carriage return"));
}

TEST(HeadersTest, ClearHeaders) {
  HTTP::Headers headers;
  headers.set("Content-Type", "text/plain");
  headers.clear();
  EXPECT_EQ(headers["Content-Type"], "");
}

TEST(HeadersTest, ToString) {
  HTTP::Headers headers;
  headers.set("Content-Type", "text/plain");
  headers.set("Cache-Control", "no-cache");
  
  std::ostringstream stream;
  headers.to_string(stream);
  
  EXPECT_EQ(stream.str(), "Cache-Control: no-cache\r\nContent-Type: text/plain\r\n");
}

TEST(HeadersTest, InvalidHeaderContent) {
  HTTP::Headers headers;
  EXPECT_THROW(headers.set("Invalid-Header", "value with \n newline"), std::invalid_argument);
  EXPECT_THROW(headers.set("Invalid-Header", "value with \r carriage return"), std::invalid_argument);
}

