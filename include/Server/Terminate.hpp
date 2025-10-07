#ifndef TERMINATE_HPP
#define TERMINATE_HPP

#include <atomic>

namespace HTTP {

  /**
   * @brief Flag to indicate whether the server should terminate.
   * 
   * This flag is used to signal the server to stop accepting new connections
   * and gracefully shut down.
   */
  static inline std::atomic<bool> terminate_server = false;

} // namespace HTTP

#endif