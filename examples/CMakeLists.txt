cmake_minimum_required(VERSION 3.30.0)
project(hwcpp_examples LANGUAGES CXX)

add_executable(demo demo.cpp)

target_compile_features(demo PRIVATE cxx_std_17)
target_include_directories(demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)

if(MSVC)
  target_compile_options(demo PRIVATE /W4)
else()
  target_compile_options(demo PRIVATE -Wall -Wextra -Wpedantic)
endif()