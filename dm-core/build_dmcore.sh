#!/bin/bash

echo "Dancing Meshes - DMCore Build Script"
echo "===================================="

# Check if compiler is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ not found. Please install a C++ compiler."
    exit 1
fi

# Create build directory
mkdir -p build
cd build

echo "Compiling DMCore integration..."

# Simple compilation with our complete std headers
g++ -std=c++23 -O2 -g \
    -I.. \
    -I../dmcore/include \
    -Wall -Wextra \
    ../main_dmcore.cpp \
    -o dancing_meshes_dmcore

if [ $? -eq 0 ]; then
    echo ""
    echo "DMCore build successful! Executable: build/dancing_meshes_dmcore"
    echo "Run with: ./build/dancing_meshes_dmcore"
    echo ""
    echo "Testing the executable:"
    ./dancing_meshes_dmcore
else
    echo ""
    echo "DMCore build failed. Check the errors above."
    exit 1
fi