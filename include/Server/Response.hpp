#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "Server.hpp"
#include "Status.hpp"
#include "Headers.hpp"
#include "IO/IO.hpp"
#include "IO/Buffered.hpp"
#include <string>

namespace HTTP {

  class Server::Response : public IO {
  private:
    class Output : public BufferedIO {
    private:
      Response *response;
      bool chunked, __closed;
      std::shared_ptr<IO> io;

      virtual ssize_t unbuffered_read(char buffer[], size_t count) override { 
        throw std::runtime_error("Cannot read from a server response"); 
      }

      void ensure_headers_written();
    public:
      Output(IO_ptr socket) : BufferedIO(), io(socket), chunked(false), __closed(false) {};

      inline void set_response(Response &resp) { response = &resp; }

      inline bool closed() const override { return __closed; };

      void reset();
      ssize_t unbuffered_write(const char bytes[], size_t count) override;
      void unbuffered_flush() override;
      void unbuffered_close() override;
      void close() override;
    };

    std::string __version, __status_message;
    IO_ptr __io;
    Status __status;
    bool __wrote_headers;
    mutable Headers __headers;

    ssize_t read(char *buffer, size_t count) override { throw std::runtime_error("Cannot read from a server response"); }

    void check_headers();
  public:

    Output output;

    class ClientError : public std::runtime_error {
    public:
      ClientError(const std::string &message) : std::runtime_error(message) {}
    };

    inline void version(const std::string &version) {
      check_headers();
      __version = version;
    }
    
    inline const std::string &version() const { return __version; }

    inline void status(Status status) {
      check_headers();
      __status = status;
    }

    inline Status status() const { return __status; }

    inline Headers &headers() const { return __headers; }

    inline void status_message(const std::string &message) {
      check_headers();
      __status_message = message;
    }

    inline const std::string &status_message() { 
      if (__status_message.empty()) {
        __status_message = to_message(__status);
      }
      return __status_message; 
    }

    inline void set_content_type(const std::string &type) {
      check_headers();
      __headers.set("Content-type", type);
    }

    inline void set_content_length(size_t length) {
      check_headers();
      __headers.set("Content-Length", std::to_string(length));
    }

    inline bool wrote_headers() const { return __wrote_headers; }

    Response(IO_ptr socket);

    void reset();

    ssize_t write(const char *bytes, size_t count) override;

    void flush() override;

    void close() override;

    inline bool closed() const override { return output.closed(); }

    void respond_with_status(Status status);

    void respond_with_status(Status status, std::string &message);

    void respond_with_status(Status status, const char message[]);

    void write_headers();

  };
}

#endif