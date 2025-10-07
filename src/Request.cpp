#include "Request.hpp"
#include "common.hpp"
#include <unistd.h>
#include <algorithm>
#include "Logger/Logger.hpp"

inline int strfind(const char *buffer, int count, char c, int from = 0) {
  for (int i = from; i < count; i++) {
    if (buffer[i] == c) return i;
  }
  return -1;
}

class HTTP::Request::HeaderLine {
private:
  bool eor;
public:
  const size_t bytesize;
  const std::string name;
  const std::string value;
  
  HeaderLine() : eor(true), bytesize(0), name(""), value("") {}
  HeaderLine(size_t bsize, const std::string n, const std::string v) :
    eor(false), bytesize(bsize), name(std::move(n)), value(std::move(v)) {}

  bool is_end_of_request() const {
    return eor;
  }
};

std::optional<HTTP::Request> HTTP::Request::from_io(
  HTTP::Socket_ptr socket, 
  int max_request_line_size = HTTP::MAX_REQUEST_LINE_SIZE, 
  int max_header_size = HTTP::MAX_HEADERS_SIZE) 
{
  auto line = parse_request_line(socket, max_request_line_size); 
  if (!line) return std::nullopt; // Failed to parse request line

  return parse_headers_and_body(
    socket,
    [&line](HTTP::Headers &headers, std::string &body) {
      return HTTP::Request(line->method, line->resource, line->version, headers);
    }
  );
  throw StatusCarrierException(Status::BAD_REQUEST);
}

std::optional<HTTP::Request::RequestLine> 
HTTP::Request::parse_request_line(HTTP::Socket_ptr socket, int max_request_line_size) {
  char buffer[max_request_line_size];
  auto b_read = socket->readline(buffer, max_request_line_size, /*chomp*/ true);
  if (b_read <= 0) return std::nullopt; // No data read or error

  return parse_request_line(buffer, b_read);
}

HTTP::Request::RequestLine 
HTTP::Request::parse_request_line(char buffer[], int count) {
  // Parse method
  auto space_index = strfind(buffer, count, ' ');
  if (space_index < 0) throw StatusCarrierException(Status::BAD_REQUEST);
  
  const std::string method(buffer, space_index);
  
  // Skip spaces
  while (space_index < count && buffer[space_index] == ' ') space_index++;
  if (space_index >= count) throw StatusCarrierException(Status::BAD_REQUEST);

  // Parse resource
  auto next_space_index = strfind(buffer, count, ' ', space_index);
  if (next_space_index < 0) throw StatusCarrierException(Status::BAD_REQUEST);

  const std::string resource(buffer + space_index, next_space_index - space_index);

  space_index = next_space_index;
  // Skip spaces
  while (space_index < count && buffer[space_index] == ' ') space_index++;

  // Parse HTTP version
  next_space_index = strfind(buffer, count, ' ', space_index);
  if (next_space_index < 0) next_space_index = count;
  
  auto http_version = std::find_if(
    HTTP::SUPPORTED_VERSIONS.begin(), 
    HTTP::SUPPORTED_VERSIONS.end(), 
    [buffer, space_index, next_space_index](const auto &str){
      return std::equal(str.begin(), str.end(), buffer + space_index, buffer + next_space_index);
    });
  
  if (http_version == HTTP::SUPPORTED_VERSIONS.end()) throw StatusCarrierException(Status::BAD_REQUEST);
  auto http_version_str = *http_version;

  space_index = next_space_index + 1;

  while (space_index < count) {
    if (buffer[space_index] != ' ') throw StatusCarrierException(Status::BAD_REQUEST);
    space_index++;
  }

  return RequestLine(
    const_cast<std::string&>(method), 
    const_cast<std::string&>(resource), 
    const_cast<std::string&>(http_version_str)
  );
}

std::optional<HTTP::Request> HTTP::Request::parse_headers_and_body(
  Socket_ptr io,
  std::function<Request(HTTP::Headers&, std::string&)> callback,
  HTTP::BodyType body_type,
  bool decompress,
  int max_header_size) 
{
  HTTP::Headers headers;

  auto max_size = max_header_size;

  while (auto h_line = read_header_line(io, max_size)) {
    if (h_line->is_end_of_request()) {
      
      if (body_type == BodyType::Mandatory) {
        // body = null;
      }
      else if (auto content_length = HTTP::Request::content_length(headers)) {

      }
      
      std::string tmp;
      return callback(headers, tmp);
    } else {
      max_size -= h_line->bytesize;
      if (max_size < 0)
        throw HTTP::Request::StatusCarrierException(HTTP::Status::REQUEST_HEADER_FIELDS_TOO_LARGE);
      
      if (!headers.add(h_line->name, h_line->value))
        throw HTTP::Request::StatusCarrierException(HTTP::Status::BAD_REQUEST);
    }
  }
  return std::nullopt;
}

std::optional<HTTP::Request::HeaderLine> 
HTTP::Request::read_header_line(Socket_ptr io, size_t max_size) {
  char buffer[max_size];
  auto count = io->peek(buffer, max_size);
  if (count == 0) {
    return std::nullopt;
  } else if (count > 0) {
    auto index = std::find_if(buffer, buffer + count, [](char c) { return c == '\n';});
    if ((index != buffer + count)) {
      auto end_index = index;

      if (index > buffer && *(index  - 1) == '\r') end_index--;

      auto n_index = index - buffer;

      if (end_index == buffer) {
        io->skip(n_index + 1);
        return HeaderLine();
      }

      if (n_index > max_size) return HeaderLine(n_index + 1, "", ""); // ??? If line > max_size?

      auto header = HTTP::parse_header(buffer, end_index - buffer + 1);
      io->skip(n_index + 1);
      return HeaderLine(
        n_index + 1, 
        header.name, 
        header.value
      );
    }
  }

  count = io->readline(buffer, max_size + 1);
  if (count < 0) return std::nullopt;
  if (count == 0) return HeaderLine();
  if (count > max_size) return HeaderLine(max_size, "", "");

  auto header = HTTP::parse_header(buffer, count);
  return HeaderLine(count, header.name, header.value); 
}

// ssize_t HTTP::Request::read(char *obj, size_t count) {
// 
// }

bool HTTP::Request::keep_alive() const {
  return HTTP::keep_alive(*this);
}

const std::string &HTTP::Request::path() const {

}

std::optional<size_t> HTTP::Request::content_length(const Headers &headers) {
  if (auto cl = headers.get("Content-Length")) {
    auto length_headers = cl->get();
    auto first_header = length_headers.front();
    if (length_headers.size() > 1 && 1) {
      throw std::invalid_argument("Multiple Content-Length headers received did not match \"" + first_header + "\"");
    }
    return std::stoul(first_header);
  }
  return std::nullopt;
}