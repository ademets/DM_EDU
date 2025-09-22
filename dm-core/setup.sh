#!/bin/bash

echo "Dancing Meshes - Setup Script"
echo "============================="

# Create build directory
echo "Creating build directory..."
mkdir -p build

# Setup external dependencies
echo "Setting up external dependencies..."

# Build Assimp
echo "Building Assimp..."
cd dmcore/external/assimp
if [ -f "compile_assimp.bat" ]; then
    echo "Windows batch file found - you may need to run compile_assimp.bat manually on Windows"
    echo "For Linux/Mac, please install assimp via package manager:"
    echo "  Ubuntu/Debian: sudo apt-get install libassimp-dev"
    echo "  macOS: brew install assimp"
    echo "  Or build from source: https://github.com/assimp/assimp"
fi
cd ../../..

# Build MeowHash
echo "Building MeowHash..."
cd dmcore/external/meow_hash
if [ -f "build.sh" ]; then
    chmod +x build.sh
    ./build.sh
elif [ -f "build.bat" ]; then
    echo "Windows batch file found - you may need to run build.bat manually on Windows"
fi
cd ../../..

# Build fmt library
echo "Building fmt library..."
cd dmcore/external/fmt/src
if command -v g++ &> /dev/null; then
    echo "Compiling fmt library..."
    g++ -c -std=c++11 -fPIC format.cc -I../include -o format.o
    g++ -c -std=c++11 -fPIC os.cc -I../include -o os.o
    ar rcs libfmt.a format.o os.o
    echo "fmt library compiled successfully"
else
    echo "g++ not found - please install a C++ compiler"
fi
cd ../../../..

# Build ozz-animation
echo "Building ozz-animation..."
cd dmcore/external/ozz-animation
if [ -f "CMakeLists.txt" ]; then
    if command -v cmake &> /dev/null; then
        mkdir -p build
        cd build
        cmake .. -DCMAKE_BUILD_TYPE=Release
        make -j$(nproc)
        cd ..
        echo "ozz-animation built successfully"
    else
        echo "CMake not found - please install cmake to build ozz-animation"
        echo "  Ubuntu/Debian: sudo apt-get install cmake"
        echo "  macOS: brew install cmake"
    fi
fi
cd ../../..

echo "Setup completed!"
echo ""
echo "Dependencies status:"
echo "- Assimp: Check package manager installation or manual build"
echo "- MeowHash: Built from source"
echo "- fmt: Built from source"
echo "- ozz-animation: Built with CMake (if available)"
echo "- nlohmann/json: Header-only (included)"
echo "- cgltf: Header-only (included)"
echo "- Remotery: Source included"
echo ""
echo "Next step: Run ./build.sh to compile the project"