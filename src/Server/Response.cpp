#include "Response.hpp"
#include <unistd.h>
#include "Logger/Logger.hpp"
#include <sstream>


void HTTP::Server::Response::Output::ensure_headers_written() {
  if (!response->wrote_headers()) {
    // Cookies stuff

    response->write_headers();
  }
}

void HTTP::Server::Response::Output::reset() {
  out_count = 0;
  flush_on_new_line = false;
  chunked = false;
  __closed = false;
}

ssize_t HTTP::Server::Response::Output::unbuffered_write(const char *bytes, size_t count) {
  Logger::log("Called partially implemented function unbuffered_write", Logger::WARNING);

  if (count == 0) return 0;
  // TODO: Chunked stuff!

  ensure_headers_written();

  size_t written;
  if (chunked) {
    // STUFF
  } else {
    written = io->write(bytes, count);
    if ( written < 0) {
      unbuffered_close();
      throw ClientError(
        "Error while writing data to the client with error code" + std::to_string(errno)
      );
    }
  }

  return written;
}

void HTTP::Server::Response::Output::unbuffered_flush() {
  // Nothing to do. Socket is not buffered
}

void HTTP::Server::Response::Output::unbuffered_close() {
  __closed = true;
}

void HTTP::Server::Response::Output::close() {
  if (closed()) return;

  auto status = response->status();
  bool set_content_length = !(status == Status::NOT_MODIFIED || status == Status::NO_CONTENT || is_informational(status));
  if (!response->wrote_headers() && 
                 !response->__headers.has_key("Transfer-Encoding") && 
                 !response->__headers.has_key("Content-Length") && 
                 set_content_length) {
    response->set_content_length(out_count);
  }

  ensure_headers_written();

  BufferedIO::close();
    
  if (chunked) {
    io->write("0\r\n\r\n", 6);
    io->flush();
  }
  
}

void HTTP::Server::Response::check_headers() {
  if (output.closed())
    throw HTTP::IOException("Stream is closed");
  if (wrote_headers()) 
    throw HTTP::IOException("Headers already set");
}

HTTP::Server::Response::Response(IO_ptr socket) :
  __io(socket), 
  __version("HTTP/1.1"),
  __headers(), 
  __status(),
  __wrote_headers(false),
  output(__io)
{
  output.set_response(*this);
}

void HTTP::Server::Response::reset() {
  __headers.clear();
  __status = Status::OK;
  __status_message.clear();
  __wrote_headers = false;
  output.reset();
}

ssize_t HTTP::Server::Response::write(const char *bytes, size_t count) {
  if (count > 0)
    return output.write(bytes, count);
  return 0;
}

void HTTP::Server::Response::flush() {
  output.flush();
}

void HTTP::Server::Response::close() {
  if (closed()) return;
  output.close();
}

void HTTP::Server::Response::respond_with_status(HTTP::Status status) {
  std::string message = to_message(status);
  respond_with_status(status, message);
}

void HTTP::Server::Response::respond_with_status(HTTP::Status status, std::string &message) {
  check_headers();
  reset();
  __status = status;
  __status_message = message;
  set_content_type("text/plain");
  this << status << " " << message << "\n";
  close();
}

void HTTP::Server::Response::respond_with_status(HTTP::Status status, const char message[]) {
  std::string msg(message);
  respond_with_status(status, msg);
}

void HTTP::Server::Response::write_headers() {
  std::ostringstream stream;
  stream << version() << " " << to_int(status()) << " " << status_message() << "\r\n";
  __headers.to_string(stream);
  stream << "\r\n";
  Logger::log("Writing headers: " + stream.str(), Logger::INFO);
  __io->write(stream.str().c_str(), stream.str().size());
  __wrote_headers = true;
}