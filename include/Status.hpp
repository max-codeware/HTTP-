#ifndef STATUS_HPP
#define STATUS_HPP

#include <string>

namespace HTTP {
  enum class Status {
    OK                              = 200,
    NO_CONTENT                      = 204,
    PARTIAL_CONTENT                 = 206,
    NOT_MODIFIED                    = 304,
    BAD_REQUEST                     = 400,
    NOT_FOUND                       = 404,
    METHOD_NOT_ALLOWED              = 405,
    URI_TOO_LONG                    = 414,
    RANGE_NOT_SATISFIABLE           = 416,
    REQUEST_HEADER_FIELDS_TOO_LARGE = 431,
    INTERNAL_SERVER_ERROR           = 500,
    NOT_IMPLEMENTED                 = 501
  };

  inline std::string to_message(Status status) {
    return "";
  }

  inline auto to_int(Status status) {
    return static_cast<std::underlying_type<Status>::type>(status);
  }

  inline bool is_informational(Status status) {
    auto value = to_int(status);
    return 100 <= value && value <= 199;
  }
}

#endif