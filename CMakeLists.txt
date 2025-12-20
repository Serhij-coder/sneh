cmake_minimum_required(VERSION 3.11)
project(sneh)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find raylib
find_package(raylib REQUIRED)

# Add executable
add_executable(sneh main.cpp)

# Link raylib
target_link_libraries(sneh raylib)