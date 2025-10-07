#include "Server.hpp"
#include "common.hpp"
#include "handlers/Handler.hpp"
#include <iostream>
#include "Context.hpp"
#include "Logger/Logger.hpp"

class MyHandler : public HTTP::Handler {
public:
  MyHandler() : HTTP::Handler() {}

  void call(HTTP::Context &context) {
    Logger::log("Custom handler called");
    context.response().respond_with_status(HTTP::Status::NOT_FOUND, "This is a custom handler response");
  }
};

int main() {
  HTTP::Handler_ptr handler = HTTP::Handler::create<MyHandler>();
  HTTP::Server server(handler);
  try {
    server.bind_tcp("127.0.0.1", 8080);
  } catch (const HTTP::IOException &e) {
    std::cout << e.what() << std::endl;
  }
  server.listen();
}