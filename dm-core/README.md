# Dancing Meshes

A C++ library for 3D mesh and animation processing, built around the dmcore framework.

## Overview

Dancing Meshes provides a comprehensive system for handling 3D scenes, meshes, animations, and transformations. The core system is built around:

- **Scene Management**: Central `dm_scene` structure for organizing 3D content
- **Node System**: Hierarchical scene graph with transforms and parenting
- **Animation**: Integration with Ozz-Animation library
- **Import/Export**: Support for GLTF, Assimp formats, and JSON serialization

## Quick Start

### Prerequisites

- C++17 compatible compiler (g++, clang++, MSVC)
- CMake (for ozz-animation)
- Git

### Building

1. **Setup dependencies:**
   ```bash
   ./setup.sh
   ```

2. **Simple build (recommended for testing):**
   ```bash
   ./build_simple.sh
   ```

3. **Full build (requires additional configuration):**
   ```bash
   ./build.sh
   ```

### Running

```bash
# Run simple test
./build/dancing_meshes_simple

# Run full application (if built successfully)
./build/dancing_meshes
```

## Project Structure

```
dancing_meshes/
├── dmcore/                 # Core library
│   ├── include/           # Header files
│   ├── src/              # Source files
│   ├── external/         # Third-party libraries
│   └── test/             # Unit tests
├── main.cpp              # Full application entry
├── main_simple.cpp       # Simplified test application
├── build.sh              # Full build script
├── build_simple.sh       # Simple build script
├── setup.sh              # Dependency setup
└── CLAUDE.md            # Development guidance
```

## External Dependencies

- **Ozz-Animation**: Skeletal animation and blending
- **Assimp**: 3D model import/export
- **cgltf**: GLTF format support
- **nlohmann/json**: JSON parsing
- **fmt**: String formatting
- **Remotery**: Profiling (optional)
- **pybind11**: Python bindings (optional)

## Development Notes

- The library supports both Unreal Engine integration and standalone C++ usage
- Current simple build demonstrates basic functionality
- Full build requires additional configuration for Unreal Engine compatibility
- See `CLAUDE.md` for detailed development guidance

## License

Copyright branedev, Inc. All Rights Reserved.