#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <string>
#include "IO/IO.hpp"
#include <limits>
#include <memory>

namespace HTTP {

  typedef std::shared_ptr<class Socket> Socket_ptr;

  class Socket : public ::IO {
  protected:
    int fd;
    bool is_closed;
  public:
    static const int DEFAULT_BACKLOG = 128;
  
    const std::string host;
    const int port;
  
    Socket(int fd, const std::string &host, int port) : fd(fd), host(host), port(port), is_closed(false) {}
    
    ~Socket() { if (!closed()) close(); }
    
    inline int get_fd() const { return fd; }
    
    void listen(int backlog = DEFAULT_BACKLOG) const;
    
    Socket_ptr accept() const;

    bool poll(int ms);
    
    ssize_t write(const char buff[], size_t count) override;
    
    ssize_t read(char buff[], size_t count) override;

    ssize_t peek(char buff[], size_t limit = std::numeric_limits<int>::max()) override;
    
    void close() override;
    
    bool closed() const override;
  
  };
  
  class TCPServerSocket : public Socket {
  protected:
    TCPServerSocket(const std::string &host, int port);

  public:
    static Socket_ptr create(const std::string &host, int port);
  };

}

#endif