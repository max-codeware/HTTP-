
#include "Server.hpp"
#include "Logger/Logger.hpp"
#include "common.hpp"
#include <csignal>

void HTTP::Server::signal_handler(int signal) {
  if (signal == SIGINT || signal == SIGTERM || signal == SIGABRT || signal == SIGSEGV) {
    terminate_server = true;
  }
}

void HTTP::Server::setup_signal_handling() {
  static bool already_set = [] {
    Logger::log("Setting up signal handling");
    std::signal(SIGTERM, signal_handler);
    std::signal(SIGSEGV, signal_handler);
    std::signal(SIGINT, signal_handler);
    std::signal(SIGABRT, signal_handler);
    Logger::log("Signal handling setup complete");
    return true;
  }();
  (void)already_set; // Prevent unused variable warning
}

HTTP::Server::Server(Handler_ptr handler) : processor(handler), listening(false), closed(false), thread_pool(N_WORKERS) {
  Server::setup_signal_handling();
};

HTTP::Server::Server(vector<Handler_ptr> const &handlers) : listening(false), closed(false), thread_pool(N_WORKERS) {
  Server::setup_signal_handling();

  if (handlers.empty())
    throw std::invalid_argument("At least one handler must be provided");

  for (int i = 0; i < handlers.size() - 2; i++) {
    handlers[i]->set_next(handlers[i + 1]);
  }

  this->processor = RequestProcessor(handlers.front());
}

void HTTP::Server::bind_tcp(const string &host, int port) {
  bind(HTTP::TCPServerSocket::create(host, port));
}

void HTTP::Server::bind(const HTTP::Socket_ptr socket) {
  if (listening)
    throw std::runtime_error("Can't add sockets to running server");
  if (closed)
    throw std::runtime_error("Can't add sockets to closed server");

  Logger::log("Server listening to " + socket->host + ":" + std::to_string(socket->port));
  server_sockets.push_back(socket);
}

void HTTP::Server::listen() {
  listening = true;

  for (const auto socket : server_sockets) {
    threads.emplace_back([socket, this] {
      Logger::log("Listening at " + std::to_string(socket->port));

      while (!terminate_server) {
        try {
          if (!socket->poll(500)) continue;
        } catch (HTTP::IOException &error) {
          handle_exception(error);
          break;
        }

        try {
          auto client_s = socket->accept();
          if (!!client_s) {
            Logger::log("Accepted connection from " + socket->host + ":" + std::to_string(socket->port));
            dispatch(client_s);
          } 
        } catch (HTTP::IOException error) {
          handle_exception(error);
        }
      }
      Logger::log("Stopped listening at " + std::to_string(socket->port));
    });
  }

  for (std::thread& thread : threads) {
    thread.join();
  }
}

void HTTP::Server::handle_exception(const IOException &error) {
  Logger::log(error.what(), Logger::ERROR);
}

void HTTP::Server::dispatch(HTTP::Socket_ptr socket) {
  thread_pool.enqueue_task([this, socket] {
    handle_client(socket);
  });
}

void HTTP::Server::handle_client(HTTP::Socket_ptr socket) {
  Logger::log("Handling client");
  Finally close{[socket] {
     socket->close();
  }};
  processor.process(socket);
}

void HTTP::Server::close() {
  if (closed) throw std::runtime_error("Server is already closed");

  closed = true;
  processor.close();

  for (auto &socket : server_sockets) {
    socket->close();
  }

  listening = false;
  server_sockets.clear();
  Logger::log("Server closed");
}

HTTP::Server::~Server() {
  if (!closed) {
    close();
  }
  Logger::log("Server destroyed");
}