#!/bin/bash

echo "Dancing Meshes - Simple Build Script"
echo "===================================="

# Check if compiler is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ not found. Please install a C++ compiler."
    exit 1
fi

# Create build directory
mkdir -p build
cd build

echo "Compiling simple test..."

# Simple compilation without dmcore dependencies
g++ -std=c++23 -O2 \
    -I.. \
    ../main_simple.cpp \
    -o dancing_meshes_simple

if [ $? -eq 0 ]; then
    echo ""
    echo "Simple build successful! Executable: build/dancing_meshes_simple"
    echo "Run with: ./build/dancing_meshes_simple"
    echo ""
    echo "Testing the executable:"
    ./dancing_meshes_simple
else
    echo ""
    echo "Simple build failed. Check the errors above."
    exit 1
fi