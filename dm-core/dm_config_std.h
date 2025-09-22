// Configuration for standard C++ build (non-Unreal)
#pragma once

// Undefine Unreal config if defined
#ifdef DM_CONFIG_UNREAL_FULL
#undef DM_CONFIG_UNREAL_FULL
#endif

// Runtime configuration
#define DM_RUNTIME_STD 1

// Platform configuration  
#define DM_PLATFORM_LINUX 1

// Build features (selective)
#define DM_BUILD_WITH_CGLTF 1

// Disable Unreal-specific features
#ifdef DM_RUNTIME_UNREAL
#undef DM_RUNTIME_UNREAL
#endif