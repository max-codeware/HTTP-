
add_executable(IO_test
  IO_test.cpp
  Buffered_test.cpp
)
target_link_libraries(IO_test GTest::gtest_main io)
# Include the directory where the IO library is located
target_include_directories(IO_test PRIVATE ${PROJECT_SOURCE_DIR}/include)

gtest_discover_tests(IO_test)