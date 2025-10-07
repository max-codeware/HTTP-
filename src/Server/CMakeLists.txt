add_subdirectory(Handler)

add_library(Server
  Server.cpp
  RequestProcessor.cpp
  Response.cpp
  Socket.cpp
)

target_link_libraries(Server Handlers)

