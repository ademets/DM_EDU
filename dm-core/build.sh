#!/bin/bash

echo "Dancing Meshes - Build Script"
echo "============================"

# Check if compiler is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ not found. Please install a C++ compiler."
    echo "  Ubuntu/Debian: sudo apt-get install build-essential"
    echo "  macOS: Install Xcode command line tools"
    exit 1
fi

# Create build directory
mkdir -p build
cd build

echo "Compiling Dancing Meshes..."

# Collect source files
DMCORE_SOURCES="../dmcore/src/dm_core.cpp \
    ../dmcore/src/dm_scene.cpp \
    ../dmcore/src/dm_scene_io.cpp \
    ../dmcore/src/dm_utilities.cpp \
    ../dmcore/src/dm_file.cpp \
    ../dmcore/src/dm_base64.cpp \
    ../dmcore/src/dm_bridge_generic.cpp"

# Optional sources (only include if dependencies are available)
OPTIONAL_SOURCES=""

# Check for Assimp
if pkg-config --exists assimp; then
    echo "Found Assimp via pkg-config"
    OPTIONAL_SOURCES="$OPTIONAL_SOURCES ../dmcore/src/dm_assimp.cpp"
    ASSIMP_FLAGS=$(pkg-config --cflags --libs assimp)
    DEFINES="$DEFINES -DDM_BUILD_WITH_ASSIMP"
else
    echo "Assimp not found - skipping Assimp integration"
    ASSIMP_FLAGS=""
fi

# Check for fmt library
if [ -f "../dmcore/external/fmt/src/libfmt.a" ]; then
    echo "Found fmt library"
    FMT_FLAGS="-I../dmcore/external/fmt/include -L../dmcore/external/fmt/src -lfmt"
else
    echo "fmt library not found - using header-only mode"
    FMT_FLAGS="-I../dmcore/external/fmt/include -DFMT_HEADER_ONLY"
fi

# Check for ozz-animation
if [ -d "../dmcore/external/ozz-animation/build" ]; then
    echo "Found ozz-animation"
    OZZ_FLAGS="-I../dmcore/external/ozz-animation/include"
    OPTIONAL_SOURCES="$OPTIONAL_SOURCES ../dmcore/src/dm_ozz.cpp"
    DEFINES="$DEFINES -DDM_BUILD_WITH_OZZ"
else
    echo "ozz-animation not found - skipping animation support"
    OZZ_FLAGS=""
fi

# Include external source files
EXTERNAL_SOURCES="../dmcore/external/pystring/pystring.cpp"

# Check for cgltf
if [ -f "../dmcore/external/cgltf/cgltf.h" ]; then
    echo "Found cgltf"
    OPTIONAL_SOURCES="$OPTIONAL_SOURCES ../dmcore/src/dm_gltf.cpp"
    CGLTF_FLAGS="-I../dmcore/external/cgltf"
    DEFINES="$DEFINES -DDM_BUILD_WITH_CGLTF"
else
    echo "cgltf not found"
    CGLTF_FLAGS=""
fi

# Compile command
echo "Building with sources: $DMCORE_SOURCES $OPTIONAL_SOURCES $EXTERNAL_SOURCES"

g++ -std=c++23 -O2 \
    -include ../dm_config_std.h \
    -I../dmcore/include \
    -I../dmcore/external/nlohmann \
    -I../dmcore/external/Remotery/lib \
    $FMT_FLAGS \
    $OZZ_FLAGS \
    $CGLTF_FLAGS \
    $DEFINES \
    ../main.cpp \
    $DMCORE_SOURCES \
    $OPTIONAL_SOURCES \
    $EXTERNAL_SOURCES \
    $ASSIMP_FLAGS \
    -pthread \
    -o dancing_meshes

if [ $? -eq 0 ]; then
    echo ""
    echo "Build successful! Executable: build/dancing_meshes"
    echo "Run with: ./build/dancing_meshes"
else
    echo ""
    echo "Build failed. Check the errors above."
    exit 1
fi