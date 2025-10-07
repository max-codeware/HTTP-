#ifndef HANDLER_HPP
#define HANDLER_HPP

#include <memory>

namespace HTTP {

  class Context;

  typedef std::shared_ptr<class Handler> Handler_ptr;

  class Handler {
  private:
    Handler_ptr next;

    void check_invalid_header_content(const std::string &calue);
  public:
    template <typename T> 
    static Handler_ptr create() {
      static_assert(std::is_base_of<Handler, T>::value, "T must be a subclass of Handler");
      return std::make_shared<T>();
    }

    inline void set_next(Handler_ptr handler) {
      this->next = handler;
    }

    virtual void call(Context& context) = 0;

    void call_next(Context& context);

  };
}

#endif