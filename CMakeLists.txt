cmake_minimum_required(VERSION 3.20)
project(bml C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_subdirectory(BML)
add_subdirectory(tools)
add_subdirectory(tests)