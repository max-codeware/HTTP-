#include "Server/Socket.hpp"
#include "common.hpp"
#include <sys/socket.h>
#include <unistd.h>
#include <sstream>
#include <netdb.h>
#include <poll.h>

std::string handle_addrinfo_error(int error, int service) {
  switch (error) {
    case EAI_NONAME: {
      return "No address found";
    }
    case EAI_SOCKTYPE: {
      return "The STREAM socket type protocol TCP is not supported";
    }
    case EAI_SERVICE: {
      int8_t n = 70;
      char out[n];
      snprintf(out, n, "The service %i is not available for the socket type STREAM", service);
      return out;
    }
    default: {
      return gai_strerror(error);
    }
  }
}

void HTTP::Socket::listen(int backlog) const {
  if (::listen(fd, backlog) != 0) {
    throw HTTP::SocketError(errno, port);
  }
}

HTTP::Socket_ptr HTTP::Socket::accept() const {
  if (closed()) return nullptr;
  int new_fd = ::accept(fd, NULL, NULL);
  if (new_fd < 0) {
    throw HTTP::IOException(
      "Error while accepting a connection on the socket with code: " + std::to_string(errno));
  }
  return std::make_shared<HTTP::Socket>(new_fd, host, port);
}

bool HTTP::Socket::poll(int ms) {
  if (closed()) return false;
  pollfd pfd = {
    .fd = fd,
    .events = POLLIN
  };
  auto ret = ::poll(&pfd, 1, ms);
  if (ret < 0) {
    if (errno == EINTR) return false; // Interrupted by a signal, continue listening
    throw HTTP::IOException(
      "Error while polling the socket with code: " + std::to_string(errno));
  }
  return ret > 0 && (pfd.revents & POLLIN);
}

ssize_t HTTP::Socket::write(const char buff[], size_t count) {
  check_open();
  if (count == 0) return 0;

  auto written = ::write(fd, buff, count);
  if (written < 0) {
    throw HTTP::IOException(
      "Error wile writing data to the socket with code: " + std::to_string(errno));
  }
  return static_cast<size_t>(written);
}

ssize_t HTTP::Socket::read(char buff[], size_t count) {
  check_open();
  if (count == 0) return 0;

  auto read_bytes = ::read(fd, buff, count);
  if (read_bytes < 0) {
    throw HTTP::IOException(
      "Error while reading data from the socket with code: " + std::to_string(errno));
  }
  return static_cast<size_t>(read_bytes);
}

ssize_t HTTP::Socket::peek(char buff[], size_t limit) {
  check_open();
  if (limit == 0) return 0;
  if (poll(500))
    return static_cast<ssize_t>(::recv(fd, buff, limit, MSG_PEEK));
  return -1;
}

void HTTP::Socket::close() {
  if (closed()) return;
  if (::close(fd) < 0) {
    throw HTTP::IOException(
      "Error while closing socket with code: " + std::to_string(errno));
  }
  is_closed = true;
  fd = -1; 
}

bool HTTP::Socket::closed() const {
  return is_closed;
}

HTTP::TCPServerSocket::TCPServerSocket(
  const std::string &host, 
  int port) : Socket(-1, host, port)
{
  addrinfo hints, *ptr;
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_protocol = IPPROTO_TCP;
  hints.ai_flags = AI_NUMERICSERV;
  hints.ai_canonname = NULL;
  hints.ai_addr = NULL;
  hints.ai_next = NULL;

  if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &ptr)  != 0) {
    throw IOException(handle_addrinfo_error(errno, port));
  }

  int socket_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (socket_fd < 0) {
    throw IOException("Failed to create a socket with code " + std::to_string(errno));
  }

  if (::bind(socket_fd, ptr->ai_addr, ptr->ai_addrlen) != 0) {
    throw IOException("Could not bind socket with error code " + std::to_string(errno));
  }

  freeaddrinfo(ptr);

  this->fd = socket_fd;
  listen();
}

HTTP::Socket_ptr HTTP::TCPServerSocket::create(const std::string &host, int port) {
  return HTTP::Socket_ptr(new HTTP::TCPServerSocket(host, port));
}