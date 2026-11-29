cmake_minimum_required(VERSION 3.20)
project(unicodeplots_smoke LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(unicodeplots REQUIRED)

add_executable(smoke_test main.cpp)
target_link_libraries(smoke_test PRIVATE unicodeplots::unicodeplots_core)