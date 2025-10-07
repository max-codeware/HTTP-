#include <iostream>
#include <fstream>
#include "Logger/Logger.hpp"

void Logger::log(const std::string& message, Logger::Level level) {
  switch (level) {
      case Logger::INFO:    std::cout << "[INFO] "    << message << std::endl; break;
      case Logger::WARNING: std::cout << "[WARNING] " << message << std::endl; break;
      case Logger::ERROR:   std::cerr << "[ERROR] "   << message << std::endl; break;
      case Logger::DEBUG:   std::cerr << "[DEBUG] "   << message << std::endl; break;
  }
}