cmake_minimum_required(VERSION 3.16)
project(mini-rvcc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(rvcc
    src/codegen.cpp
    src/lexer.cpp
    src/main.cpp
    src/parser.cpp
)

target_compile_options(rvcc PRIVATE -Wall -Wextra -Wpedantic)
