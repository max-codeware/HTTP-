#ifndef COMMON_HPP
#define COMMON_HPP

#include <stdexcept>
#include <string>
#include "Status.hpp"
#include "IO/IO.hpp"
#include <set>

namespace HTTP {

  const std::set<std::string> SUPPORTED_VERSIONS = {
    "HTTP/1.0",
    "HTTP/1.1"
  };         
    
  const int DEFAULT_BACKLOG = 128;
  const int MAX_HEADERS_SIZE = 16384;
  const int MAX_REQUEST_LINE_SIZE = 8192;
  const size_t N_WORKERS = 4;

  class IOException : public std::runtime_error {
  public:
    IOException(const std::string& message) : std::runtime_error(message) {}
  };

  class SocketError : public std::runtime_error {
  private: 
    std::string code_to_string(int code, int port);

  public:
    SocketError(const std::string &message) : std::runtime_error(message) {}
    SocketError(int code, int port) : std::runtime_error(code_to_string(code, port)) {}
  };

  struct Finally {

    std::function<void(void)> func;
    ~Finally() {
        func(); // called when going out of scope
    }
  };

  typedef enum class BodyType {
    OnDemand, // Body is read on demand
    Prohibited, // Body is not allowed
    Mandatory // Body must be read
  } BodyType;

  typedef struct Header {
    const std::string name;
    const std::string value;
    Header(const std::string &name, const std::string &value) : name(name), value(value) {}
  } Header;

  std::string downcase(std::string &&str);

  inline bool keep_alive(const auto &message) {
    auto conn = downcase(
        static_cast<std::string>(message.headers()["Connection"]));
    if (conn == "Keep_alive") return true;
    if (conn == "close" || conn == "uppgrade") return false;
    if (message.version() == "HTTP/1.0") return false;
    return true;
  }

  Header parse_header(char buff[], size_t count);

}

#endif