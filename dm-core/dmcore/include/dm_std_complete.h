// Copyright branedev, Inc. All Rights Reserved.
// Complete std implementation for dmcore
#pragma once

// Force disable Unreal defines
#ifdef DM_CONFIG_UNREAL_FULL
#undef DM_CONFIG_UNREAL_FULL
#endif

#ifdef DM_RUNTIME_UNREAL
#undef DM_RUNTIME_UNREAL
#endif

// Force enable std
#define DM_RUNTIME_STD 1
#define DM_PLATFORM_LINUX 1

// Standard includes
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <cmath>

// Include our complete std implementations
#include "dm_string_complete.h"
#include "dm_container_complete.h"
#include "dm_math_types_complete.h"

// Type aliases from dm_types.h
using uint8 = unsigned char;
using u8 = unsigned char;
using s8 = signed char;
using uint16 = unsigned short;
using u16 = unsigned short;
using s16 = signed short;
using uint32 = unsigned int;
using u32 = unsigned int;
using s32 = signed int;
using uint64 = unsigned long;
using u64 = unsigned long;
using s64 = signed long;
using f32 = float;
using f64 = double;

using dm_uint8 = unsigned char;
using dm_int8 = signed char;
using dm_u8 = unsigned char;
using dm_s8 = signed char;

using dm_uint16 = unsigned short;
using dm_int16 = signed short;
using dm_u16 = unsigned short;
using dm_s16 = signed short;

using dm_uint32 = unsigned int;
using dm_int32 = int;
using dm_u32 = unsigned int;
using dm_s32 = signed int;

using dm_uint64 = unsigned long;
using dm_int64 = signed long;
using dm_u64 = unsigned long;
using dm_s64 = signed long;

using dm_float = float;
using dm_double = double;
using dm_f32 = float;
using dm_f64 = double;

// Status structure
struct dm_status {
    enum dm_status_code {
        okay,
        fatal,
        file_not_found,
        file_import_failed,
        invalid_nullpointer_arg,
        not_implemented,
        already_initialized,
        io_error,
        unknown
    } state{ okay };
    dm_string error_string{};

    dm_status() = default;
    dm_status(dm_status_code status_code) : state(status_code) {}
    dm_status(dm_status_code status_code, const dm_string& error_str) 
        : state(status_code), error_string(error_str) {}

    bool is_ok() const { return state == dm_status_code::okay; }
    bool success = true;  // For compatibility
    
    // Implicit conversion to bool
    operator bool() const { return is_ok(); }
};

// Common handles (simplified for std implementation)
using dm_mesh_handle = void*;
using dm_camera_handle = void*;
using dm_instance_handle = void*;
using dm_node_handle = void*;
using dm_material_handle = void*;
using dm_texture_handle = void*;
using dm_animation_handle = void*;
using dm_skin_handle = void*;
using dm_scene_handle = void*;

// Forward declarations for scene types
struct dm_scene;
struct dm_node;
struct dm_mesh;
struct dm_camera;
struct dm_material;
struct dm_texture;
struct dm_animation;
struct dm_skin;
struct dm_joint;
struct dm_instance;
struct dm_primitive;

// Simplified node structure for std implementation
struct dm_node {
    dm_string name;
    dm_transform transform;
    dm_node* parent = nullptr;
    dm_array<dm_node*> children;
    
    dm_node() = default;
    dm_node(const dm_string& node_name, const dm_transform& node_transform, dm_node* node_parent = nullptr)
        : name(node_name), transform(node_transform), parent(node_parent) {}
};

// Define dependent structures first
struct dm_joint {
    dm_string name;
    dm_node* node = nullptr;
    dm_mat4 inverse_bind_matrix;
};

struct dm_instance {
    dm_string name;
    dm_node* node = nullptr;
    dm_mesh* mesh = nullptr;
    dm_skin* skin = nullptr;
    dm_material* material = nullptr;
    dm_transform transform;
};

// Complete scene structure matching original dmcore
struct dm_scene {
    dm_array<dm_node*> nodes;
    dm_array<dm_mesh*> meshes;
    dm_array<dm_camera*> cameras;
    dm_array<dm_material*> materials;
    dm_array<dm_texture*> textures;
    dm_array<dm_animation*> animations;
    dm_array<dm_skin*> skins;
    dm_array<dm_joint*> joints;
    dm_array<dm_instance*> instances;
    dm_array<dm_scene*> scenes;  // sub-scenes
    dm_array<void*> cmds;  // command buffer
    
    dm_vec3 _bounding_box = dm_vec3(10.0f, 10.0f, 10.0f);
    dm_string name = "default_scene";
    dm_string version = "1.0";
};

// Simplified scene state
struct dm_scene_state {
    bool is_dirty = false;
    int32_t version = 1;
};

// Bridge interface placeholder
struct dm_bridge_interface {
    dm_string name;
    void* user_data = nullptr;
};

// Platform types
struct dm_platform_params {
    bool is_server = false;
};

struct dm_platform {
    dm_scene* scene = nullptr;
    dm_array<dm_bridge_interface> bridges;
    dm_platform_params platform_params;
};

// Context structure
struct dm_context {
    static constexpr int DM_SCENE_VIEWS_MAX = 5;
    static constexpr int DM_BRIDGE_INTERFACES_MAX = 5;

    dm_scene* model = nullptr;
    int view_count = 0;
    dm_scene* views[DM_SCENE_VIEWS_MAX];
    int bridge_interface_count = 0;
    dm_bridge_interface* interfaces[DM_BRIDGE_INTERFACES_MAX];

    dm_array<dm_scene*> scenes;
    dm_scene_state scene_state;
};

// Initialize params
struct dm_initialize_params {
    uint32_t api_version = 41;  // DM_API_VERSION_LATEST
    uint32_t product_version = 0;
    void* reserved = nullptr;
    void* alloc_memory_func = nullptr;
    void* realloc_memory_func = nullptr;
    void* release_memory_func = nullptr;
};

// Detailed implementations based on real dmcore types

// Primitive structure for mesh geometry
struct dm_primitive {
    enum struct dm_primitive_type {
        points = 0,
        lines = 1,
        line_loop = 2,
        line_strip = 3,
        triangles = 4,
        triangle_strip = 5,
        triangle_fan = 6,
        quat = 7
    };
    
    dm_primitive_type primitive_type = dm_primitive_type::triangles;
    
    dm_array<dm_vec3> vertices;
    dm_array<dm_vec3> normals;
    dm_array<dm_vec3> tangents;
    dm_array<int32_t> indices;
    dm_array<dm_vec2> uvs;
    dm_array<dm_color> vertex_colors;
    
    struct dm_material* material = nullptr;
    
    // Skinning data
    dm_array<dm_node*> joint_ids;
    dm_array<dm_array<dm_node*>> joint_ids2d;
    dm_array<float> weights;
    dm_array<dm_node*> joints;
};

struct dm_texture {
    dm_string name;
    dm_string uri;  // file path or data URI
    dm_array<dm_vec4> data;  // RGBA data
    bool clamp = false;
    float scale = 1.0f;
    float gamma = 2.2f;
    bool has_opacity = false;
};

struct dm_material {
    dm_string name;
    bool double_sided = false;
    
    // Colors
    dm_vec3 color_emissive = dm_vec3(0.0f, 0.0f, 0.0f);
    dm_vec3 color_diffuse = dm_vec3(0.8f, 0.8f, 0.8f);
    dm_vec3 color_specular = dm_vec3(0.0f, 0.0f, 0.0f);
    dm_vec3 color_transmission = dm_vec3(0.0f, 0.0f, 0.0f);
    
    // Material properties
    float roughness = 0.5f;
    float opacity = 1.0f;
    float metalness = 0.0f;
    float specular = 0.0f;
    float emissive = 0.0f;
    
    // Texture maps
    dm_texture* diffuse_map = nullptr;
    dm_texture* normal_map = nullptr;
    dm_texture* material_map = nullptr;
    
    bool fresnel = true;
    bool refract = false;
};

struct dm_mesh {
    dm_string name;
    dm_string uri;  // source file
    dm_array<dm_primitive> primitives;
};

struct dm_camera {
    dm_string name;
    bool ortho = false;
    dm_vec2 imsize = dm_vec2(0.036f, 0.024f);  // film width/height (35mm)
    float focal = 0.050f;       // focal length (50mm)
    float focus = 1000000.0f;   // focal distance (infinite)
    float aperture = 0.0f;      // lens aperture
    float near_plane = 0.01f;   // near plane
    float far_plane = 10000.0f; // far plane
};

struct dm_skin {
    dm_string name;
    dm_array<dm_joint*> joints;
    dm_array<dm_mat4> inverse_bind_matrices;
    dm_node* skeleton_root = nullptr;
};

struct dm_animation_channel {
    dm_string target_node;
    dm_string target_path;  // "translation", "rotation", "scale"
    dm_array<float> input;   // time values
    dm_array<dm_vec3> output_vec3;  // for translation/scale
    dm_array<dm_quat> output_quat;  // for rotation
    dm_string interpolation = "LINEAR";  // "LINEAR", "STEP", "CUBIC_SPLINE"
};

struct dm_animation {
    dm_string name;
    float duration = 0.0f;
    dm_array<dm_animation_channel> channels;
};

