#ifndef REQUEST_HPP
#define REQUEST_HPP

#include "IO/IO.hpp"
#include <string>
#include "Headers.hpp"
#include "common.hpp"
#include <unordered_set>
#include "Server/Socket.hpp"

namespace HTTP {
  class Request {
  private:

    typedef struct RequestLine {
      const std::string method;
      const std::string resource;
      const std::string version;

      RequestLine(const std::string &m, const std::string &r, const std::string &v)
        : method(m), resource(r), version(v) {}

      RequestLine() = delete;
    } RequestLine;

    class HeaderLine;

    // inline ssize_t write(const char* obj, size_t count) override {
    //   throw HTTP::IOException("Cannot write to a request");
    // }

    static std::optional<RequestLine> 
    parse_request_line(HTTP::Socket_ptr socket, int max_request_line_size);
    
    static RequestLine parse_request_line(char buffer[], int count);
    
    static std::optional<Request> parse_headers_and_body(
      Socket_ptr io,
      std::function<Request(HTTP::Headers&, std::string&)> callback,
      HTTP::BodyType body_type = BodyType::OnDemand,
      bool decompress = true,
      int max_header_size = MAX_HEADERS_SIZE
    );

    Headers __headers;
    const std::string __method;
    const std::string __resource;
    const std::string __version;

    static std::optional<HeaderLine> 
    read_header_line(Socket_ptr io, size_t max_size);

  public:

    Request(std::string method, std::string resource, std::string version, Headers headers)
      : __method(std::move(method)), __resource(std::move(resource)), 
        __version(std::move(version)), __headers(std::move(headers)) {}

    const Headers &headers() const { return __headers; }

    auto &method() const { return __method; }
    
    auto &resource() const { return __resource; }

    auto &version() const { return __version; }

    static std::optional<Request> from_io(HTTP::Socket_ptr socket, int max_request__line_size, int max_header_size);
    static std::optional<size_t> content_length(const Headers &headers);

    // ssize_t read(char* obj, size_t count) override;

    bool keep_alive() const;

    const std::string &path() const;

    class StatusCarrierException : public std::exception {
    private:
      Status status;
    public:
      StatusCarrierException(Status status) : status(status) {}

      inline Status get_status() const { return status; }

      const char* what() const noexcept override {
        return "Request processing failed with a status";
      }
    };
  };
}

#endif // REQUEST_HPP