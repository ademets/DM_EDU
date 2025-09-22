#!/bin/bash

echo "Dancing Meshes - Test Build Script"
echo "=================================="

# Check if compiler is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ not found. Please install a C++ compiler."
    exit 1
fi

# Create build directory
mkdir -p build
cd build

echo "Compiling edge case tests..."

# Compile test suite
g++ -std=c++23 -O2 -g \
    -I.. \
    -I../dmcore/include \
    -Wall -Wextra \
    ../test_edge_cases.cpp \
    ../dmcore_test_impl.cpp \
    -o dancing_meshes_test

if [ $? -eq 0 ]; then
    echo ""
    echo "Test build successful! Executable: build/dancing_meshes_test"
    echo "Run with: ./build/dancing_meshes_test"
    echo ""
    echo "Running edge case tests:"
    ./dancing_meshes_test
else
    echo ""
    echo "Test build failed. Check the errors above."
    exit 1
fi