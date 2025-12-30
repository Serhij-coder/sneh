cmake_minimum_required(VERSION 3.11)
project(sneh)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Use prebuilt raylib
if(WIN32 AND CMAKE_CROSSCOMPILING)
    set(raylib_DIR "${CMAKE_SOURCE_DIR}/external/raylib/install_windows/lib/cmake/raylib")
else()
    set(raylib_DIR "${CMAKE_SOURCE_DIR}/external/raylib/install/lib/cmake/raylib")
endif()

find_package(raylib QUIET)

if (NOT raylib_FOUND)
    message(STATUS "Prebuilt raylib not found, building from source...")
    add_subdirectory(external/raylib)
else()
    message(STATUS "Using prebuilt raylib")
endif()

# Add all source files
add_executable(sneh 
    main.cpp
)

# Link raylib
target_link_libraries(sneh raylib)

# Add Windows-specific libraries when cross-compiling
if(WIN32)
    target_link_libraries(sneh winmm)
endif()