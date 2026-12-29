cmake_minimum_required(VERSION 3.16)
project(hwcpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

# Library
add_library(hwcpp src/mpu6050.cpp)
target_include_directories(hwcpp PUBLIC include)

# Demo program
add_executable(hwcpp-demo examples/demo.cpp)
target_link_libraries(hwcpp-demo PRIVATE hwcpp)

# Unit tests (can be switched off for cross-compiling)
option(HWCPP_BUILD_TESTS "Build unit tests" ON)
if(HWCPP_BUILD_TESTS)
  enable_testing()
  find_package(GTest REQUIRED)
  add_executable(hwcpp-tests
    tests/test_file_descriptor.cpp
    tests/test_i2c_bus.cpp
    tests/test_mpu6050.cpp)
  target_link_libraries(hwcpp-tests PRIVATE hwcpp GTest::gtest_main)
  add_test(NAME hwcpp-tests COMMAND hwcpp-tests)
endif()