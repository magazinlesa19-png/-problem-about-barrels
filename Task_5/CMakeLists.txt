cmake_minimum_required(VERSION 3.10)
project(barrels CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Для Windows/MSVC
if(MSVC)
    add_compile_options(/W4)
    add_compile_options(/wd4996)
endif()

add_executable(barrels main.cpp barrels.cpp)