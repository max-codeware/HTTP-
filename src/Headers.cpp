#include "Headers.hpp"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cwctype>

auto lowercase(const std::string &s) {
  std::string result(s.size(), '\0');
  std::transform(s.begin(), s.end(), result.begin(), [](unsigned char c) { return std::tolower(c); });
  return std::move(result);
}

std::string HTTP::Headers::concat(const std::vector<std::string> &list) const {
  switch (list.size()) {
  case 0: return "";
  case 1: return list.front();
  default:
    std::ostringstream stream;
    for (auto i = 0; i < list.size(); i++) {
      stream << list[i];
      if (i + 1 < list.size())
        stream << ",";
    }
    return stream.str();
  }
}

const std::string HTTP::Headers::operator[](const std::string &key) const {
  auto values = hash.find(key);
  if (values != hash.end()) {
    return concat(values->second);
  }
  return "";
}

void HTTP::Headers::set(const std::__1::string &key, const std::string &value) {
  check_invalid_header_content(value);
  hash[key].push_back(value);
}

bool HTTP::Headers::add(const std::string &key, const std::string &value) {
  if (!valid_value(value)) return false;

  hash[key].push_back(value);
  return true;
}

OPTIONAL(std::vector<std::string>) HTTP::Headers::get(const std::string &key) const {
  if (has_key(key)) {
    return hash.at(key);
  }
  return {};
}

bool HTTP::Headers::has_key(const std::__1::string &key) const {
  return hash.find(key) != hash.end();
}

bool HTTP::Headers::include_word(const std::string key, const std::string &word) const {
  if (word.empty()) return false;
  auto entry = hash.find(key);
  if (entry != hash.end()) {
    const auto &values = entry->second;
    auto tmp = lowercase(word);
    auto val = std::find_if(values.begin(), values.end(), [this, &tmp](const std::string &value) {
      return include_word_in_header_value(tmp, lowercase(value));
    });
    return val != values.end();
  }
  return false;
}

void HTTP::Headers::to_string(std::ostringstream &stream) const {
  for (const auto &pair : hash) {
    stream << pair.first << ": " << concat(pair.second)
           << "\r\n";
  }
}

void HTTP::Headers::clear() {
  hash.clear();
}

bool HTTP::Headers::valid_value(const std::string &value) const {
  return invalid_value_char(value) == '\0';
}

char HTTP::Headers::invalid_value_char(const std::string &value) const {
  for (const unsigned char &c : value) {
    if (!valid_char(c)) return c;
  }
  return '\0';
}

bool HTTP::Headers::valid_char(unsigned char c) const {
  return (c == '\t') || (c >= ' ' && c <= 0xff && c != '\u007f');
}

bool HTTP::Headers::include_word_in_header_value(const std::string &word, const std::string &value) const {
  auto offset = 0;
  while (true) {
    auto start = value.find(word, offset);
    if (start == std::string::npos) return false;
    offset = start + word.size();

    // Is match surrounded by alphanumeric characters?
    if (start > 0 && std::isalnum(value[start - 1])) continue;
    if (start + word.size() < value.size() && std::isalnum(value[start + word.size()])) continue;
    return true;
  }
  return false;
}

void HTTP::Headers::check_invalid_header_content(const std::string &value) const {
  auto invalid_char = invalid_value_char(value);
  if (invalid_char != '\0') {
    throw std::invalid_argument("Invalid character '" + std::string(1, invalid_char) + "' in header value: " + value);
  }
}