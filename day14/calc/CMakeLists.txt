# Oldest CMake version this file works with
cmake_minimum_required(VERSION 3.20)

# Project name; CXX means C++
project(Calculator CXX)

# Use C++20, and fail if the compiler doesn't support it
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Flags for compiling every file:
#   -Wall -Wextra : warnings
#   -g            : debug info for gdb
#   -fsanitize    : AddressSanitizer + UndefinedBehaviorSanitizer
add_compile_options(-Wall -Wextra -g -fsanitize=address,undefined)

# Sanitizers must ALSO be given to the linker
add_link_options(-fsanitize=address,undefined)

# Build a program called "app" from these source files
# (headers are NOT listed: the .cpp files include them)
add_executable(app main.cpp calc.cpp)