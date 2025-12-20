#!/bin/bash

rm -fr build/
mkdir build
cd build
cmake ../
make -j8
cd ../
./build/sneh