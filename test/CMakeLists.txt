include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(INSTALL_GTEST OFF)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)

add_executable(Headers_test
  ../src/Headers.cpp
  Headers_test.cpp
)
target_link_libraries(Headers_test GTest::gtest_main io)
# Include the directory where the IO library is located
target_include_directories(Headers_test PRIVATE ${PROJECT_SOURCE_DIR}/include)

gtest_discover_tests(Headers_test)

add_subdirectory(IO)