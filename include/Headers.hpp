#ifndef HEADERS_HH
#define HEADERS_HH

#include <string>
#include <map>
#include <vector>
#include <sstream>

#define OPTIONAL(T) std::optional<std::reference_wrapper<const T>>

namespace HTTP {
  class Headers {
  private:
    std::unordered_map<std::string, std::vector<std::string>> hash;

    std::string concat(const std::vector<std::string> &list) const;
    bool valid_value(const std::string &value) const;
    char invalid_value_char(const std::string &value) const;
    bool valid_char(unsigned char c) const;
    bool include_word_in_header_value(const std::string &word, const std::string &value) const;
    void check_invalid_header_content(const std::string &value) const;
  
  public:
    
    const std::string operator[](const std::string &key) const;

    void set(const std::string &key, const std::string &value);

    OPTIONAL(std::vector<std::string>) get(const std::string &key) const;

    bool add(const std::string &key, const std::string &value);

    bool has_key(const std::string &key) const;

    bool include_word(const std::string key, const std::string &word) const;

    void to_string(std::ostringstream &stream) const;

    void clear();
  };
}

#endif