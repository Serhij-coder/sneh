#!/bin/bash

# Download and build raylib if not present
if [ ! -d "external/raylib" ]; then
    echo "Raylib not found. Downloading..."
    mkdir -p external
    cd external
    git clone --depth 1 https://github.com/raysan5/raylib.git
    cd raylib
    mkdir -p build install
    cd build
    cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=../install
    cmake --build . -j$(nproc)
    cmake --install .
    cd ..
    cd ..
    cd ..
    echo "Raylib downloaded and built successfully!"
fi

rm -rf build/
mkdir build
cd build
cmake ..
make -j$(nproc)
cd ..
./build/sneh