#include "RequestProcessor.hpp"
#include "common.hpp"
#include "Response.hpp"
#include "Context.hpp"
#include "Server.hpp"
#include "Logger/Logger.hpp"
#include "Request.hpp"

void HTTP::RequestProcessor::process(HTTP::Socket_ptr socket) {
  try {
    HTTP::Server::Response response(socket);

    while (!wants_close) {
      try {
        Logger::log("parsing request");
        auto tmp = HTTP::Request::from_io(socket, HTTP::MAX_REQUEST_LINE_SIZE, HTTP::MAX_HEADERS_SIZE);
        if (!tmp) break;

        Logger::log("Got a request");

        auto request = tmp.value();

        response.reset();

        response.version(request.version());
        if (request.keep_alive()) response.headers().set("Connection", "keep-alive");

        HTTP::Context context(request, response);
        if (!!handler) {
          try {
            handler->call(context);
          } catch (HTTP::Server::Response::ClientError &e) {
            Logger::log("Client error: " + std::string(e.what()), Logger::ERROR);
          } catch (std::runtime_error &e) {
            if (!response.closed() && !response.wrote_headers()) 
              response.respond_with_status(HTTP::Status::INTERNAL_SERVER_ERROR, e.what());
          }
          HTTP::Finally f{[&response] { response.output.close(); }};
        } else {
          response.respond_with_status(HTTP::Status::NOT_IMPLEMENTED, "No handler set");
        }
  
        socket->flush(); // Does nothing right now

        if (!request.keep_alive() || HTTP::keep_alive(response)) break;

      } catch (HTTP::Request::StatusCarrierException &e) {
        response.respond_with_status(e.get_status());
      }
    }
  } catch (HTTP::IOException e) {
    // Ignore
  }
}