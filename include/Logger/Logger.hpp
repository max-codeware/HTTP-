#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>

class Logger {
public:
    typedef enum { INFO, WARNING, ERROR, DEBUG } Level;

    static void log(const std::string& message, Level level = INFO);
};
#endif