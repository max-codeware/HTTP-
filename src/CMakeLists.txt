add_subdirectory(Server)
add_subdirectory(Logger)
add_subdirectory(ThreadPool)
add_subdirectory(IO)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_executable(http_server main.cpp common.cpp Headers.cpp Request.cpp)

target_link_libraries(http_server PRIVATE Server Logger ThreadPool io)