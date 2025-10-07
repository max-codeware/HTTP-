#include "handlers/Handler.hpp"

void HTTP::Handler::call_next(HTTP::Context &context) {
  if (!!next)
    next->call(context);
}