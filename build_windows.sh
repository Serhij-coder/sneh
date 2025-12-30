#!/bin/bash

# Build script for cross-compiling to Windows from Linux
# Requires: mingw-w64 (install with: sudo apt install mingw-w64)

# Download raylib if not present
if [ ! -d "external/raylib" ]; then
    echo "Raylib not found. Downloading..."
    mkdir -p external
    cd external
    git clone --depth 1 https://github.com/raysan5/raylib.git
    cd ..
    echo "Raylib downloaded successfully!"
fi

BUILD_DIR="build_windows"
RAYLIB_BUILD_DIR="external/raylib/build_windows"

# Build raylib for Windows first
echo "Building raylib for Windows..."
mkdir -p "$RAYLIB_BUILD_DIR"
cd "$RAYLIB_BUILD_DIR"
cmake .. -DCMAKE_TOOLCHAIN_FILE=../../windows-toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=../install_windows
cmake --build . -j$(nproc)
cmake --install .
cd ../../..

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure with MinGW toolchain
cmake .. -DCMAKE_TOOLCHAIN_FILE=../windows-toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    -Draylib_DIR=../external/raylib/install_windows/lib/cmake/raylib

# Build
cmake --build . -j$(nproc)

echo "Build complete! Windows executable is in $BUILD_DIR/"
