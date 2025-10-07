#ifndef SERVER_HPP
#define SERVER_HPP

#include "handlers/Handler.hpp"
#include "RequestProcessor.hpp"
#include "Socket.hpp"
#include <vector>
#include <string>
#include <thread>
#include "ThreadPool/ThreadPool.hpp"
#include "common.hpp"

namespace HTTP {
  using std::vector;
  using std::string;

  class Server {
  private:
    static inline std::atomic<bool> terminate_server = false;

    RequestProcessor processor;
    bool listening, closed;
    vector<Socket_ptr> server_sockets;
    vector<std::thread> threads;
    Parallel::ThreadPool thread_pool;

    void handle_exception(const IOException &error);

    void dispatch(HTTP::Socket_ptr socket);

    void handle_client(HTTP::Socket_ptr socket);

    static void setup_signal_handling();

    static void signal_handler(int signal);

  public:

    class Response;

    Server() = delete;
    
    Server(Handler_ptr handler);

    Server(vector<Handler_ptr> const &handlers);

    void bind_tcp(const string &host, int port);
    
    void bind(const HTTP::Socket_ptr socket);

    void listen();

    void close();

    ~Server();
  };
}

#endif