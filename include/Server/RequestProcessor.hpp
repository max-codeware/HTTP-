#ifndef REQUEST_PROCESSOR_HPP
#define REQUEST_PROCESSOR_HPP

#include "handlers/Handler.hpp"
#include "Server/Socket.hpp"

namespace HTTP {
  class RequestProcessor {
  private:
    Handler_ptr handler = NULL;
    bool wants_close = false;

  public:
    RequestProcessor() = default;
    RequestProcessor(Handler_ptr h) : handler(h), wants_close(false) {}
    
    void process(HTTP::Socket_ptr socket);

    inline void close() {
      wants_close = true;
    }

    inline bool closed() const {
      return wants_close;
    }
  };
}

#endif