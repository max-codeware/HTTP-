cmake_minimum_required(VERSION 3.26)
project(HTTP++)

set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

enable_testing()

include_directories(PUBLIC ${PROJECT_SOURCE_DIR}/include/ ${PROJECT_SOURCE_DIR}/include/Server)
add_subdirectory(src)
add_subdirectory(test)




