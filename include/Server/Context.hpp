#ifndef CONTEXT_HPP
#define CONTEXT_HPP

#include "Response.hpp"
#include "Request.hpp"

namespace HTTP {
  class Context {
  private:
    Server::Response& __response;
    HTTP::Request &__request;
  public:

    Context(HTTP::Request& req, Server::Response &resp) : 
      __request(req),__response(resp) {}

    inline HTTP::Request& request() const{
      return __request;
    }

    inline Server::Response& response() const{
      return __response;
    }
  };
}

#endif // CONTEXT_HPP