#include <common.hpp>
#include "Request.hpp"

std::string HTTP::SocketError::code_to_string(int code, int port) {
  std::string message;
  switch (code) {
    case EADDRINUSE: {
      char buff[30];
      snprintf(buff, 30, "Port %i already in use", port);
      message = buff;
      break;
    }
    case EBADF: {
      message = "Bad file descriptor";
      break;
    }
    case ENOTSOCK: {
      message = "Socket operation on non-socket";
      break;
    }
    case EOPNOTSUPP: {
      message = "Operation not supported on socket";
      break;
    }
  }
  return message;
}

std::string HTTP::downcase(std::string &&str) {
  std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
  return str;
}

HTTP::Header HTTP::parse_header(char *buff, size_t count) {
  auto index = std::find(buff, buff + count, ':');
  auto n_index = index == buff + count ? 0 : index - buff;
  auto name = std::string(buff, n_index);

  index++;
  while (index - buff < count && *index == ' ') index++;
  
  auto end_index = buff + count - 1;
  if (index != buff + count) {
    while ( end_index > index && (*end_index == '\r' || *end_index == '\n')) end_index--;
  }

  auto value = std::string(index, end_index - index);
  return Header(name, value);
}