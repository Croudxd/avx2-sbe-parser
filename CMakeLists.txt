cmake_minimum_required(VERSION 3.14)
project(low-latency-shadow-trading-system)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)

add_executable(test src/main.cpp)

target_compile_options(test PRIVATE -mavx2 -march=native -O3)

target_include_directories(test PRIVATE include)
