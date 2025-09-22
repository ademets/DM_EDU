// Copyright branedev, Inc. All Rights Reserved.
#pragma once

#include <cmath>
#include <cstdint>

// Math structures for std implementation
struct dm_vec2 {
    float x = 0.0f;
    float y = 0.0f;
    
    dm_vec2() = default;
    dm_vec2(float x_, float y_) : x(x_), y(y_) {}
    
    bool operator==(const dm_vec2& other) const { return x == other.x && y == other.y; }
    bool operator!=(const dm_vec2& other) const { return !(*this == other); }
};

struct dm_vec2i {
    int32_t x = 0;
    int32_t y = 0;
    
    dm_vec2i() = default;
    dm_vec2i(int32_t x_, int32_t y_) : x(x_), y(y_) {}
    
    bool operator==(const dm_vec2i& other) const { return x == other.x && y == other.y; }
    bool operator!=(const dm_vec2i& other) const { return !(*this == other); }
};

struct dm_vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    
    dm_vec3() = default;
    dm_vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    
    bool operator==(const dm_vec3& other) const { return x == other.x && y == other.y && z == other.z; }
    bool operator!=(const dm_vec3& other) const { return !(*this == other); }
    
    // Common operations
    dm_vec3 operator+(const dm_vec3& other) const { return dm_vec3(x + other.x, y + other.y, z + other.z); }
    dm_vec3 operator-(const dm_vec3& other) const { return dm_vec3(x - other.x, y - other.y, z - other.z); }
    dm_vec3 operator*(float scalar) const { return dm_vec3(x * scalar, y * scalar, z * scalar); }
    
    float length() const { return std::sqrt(x*x + y*y + z*z); }
    dm_vec3 normalized() const { 
        float len = length();
        return len > 0.0f ? dm_vec3(x/len, y/len, z/len) : dm_vec3();
    }
};

struct dm_vec3i {
    int32_t x = 0;
    int32_t y = 0;
    int32_t z = 0;
    
    dm_vec3i() = default;
    dm_vec3i(int32_t x_, int32_t y_, int32_t z_) : x(x_), y(y_), z(z_) {}
    
    bool operator==(const dm_vec3i& other) const { return x == other.x && y == other.y && z == other.z; }
    bool operator!=(const dm_vec3i& other) const { return !(*this == other); }
};

struct dm_vec4 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 0.0f;
    
    dm_vec4() = default;
    dm_vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    
    bool operator==(const dm_vec4& other) const { 
        return x == other.x && y == other.y && z == other.z && w == other.w; 
    }
    bool operator!=(const dm_vec4& other) const { return !(*this == other); }
};

struct dm_quat {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;  // Identity quaternion
    
    dm_quat() = default;
    dm_quat(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    
    bool operator==(const dm_quat& other) const { 
        return x == other.x && y == other.y && z == other.z && w == other.w; 
    }
    bool operator!=(const dm_quat& other) const { return !(*this == other); }
    
    // Identity quaternion
    static dm_quat identity() { return dm_quat(0.0f, 0.0f, 0.0f, 1.0f); }
};

struct dm_transform {
    dm_vec3 translation;
    dm_quat rotation;
    dm_vec3 scale = dm_vec3(1.0f, 1.0f, 1.0f);
    
    dm_transform() = default;
    dm_transform(const dm_vec3& t, const dm_quat& r, const dm_vec3& s) 
        : translation(t), rotation(r), scale(s) {}
    
    bool operator==(const dm_transform& other) const {
        return translation == other.translation && 
               rotation == other.rotation && 
               scale == other.scale;
    }
    bool operator!=(const dm_transform& other) const { return !(*this == other); }
    
    // Identity transform
    static dm_transform identity() { 
        return dm_transform(dm_vec3(), dm_quat::identity(), dm_vec3(1.0f, 1.0f, 1.0f)); 
    }
};

struct dm_mat4 {
    float m[4][4];
    
    dm_mat4() {
        // Identity matrix
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                m[i][j] = (i == j) ? 1.0f : 0.0f;
            }
        }
    }
    
    dm_mat4(const dm_vec4& x_, const dm_vec4& y_, const dm_vec4& z_, const dm_vec4& w_) {
        m[0][0] = x_.x; m[0][1] = x_.y; m[0][2] = x_.z; m[0][3] = x_.w;
        m[1][0] = y_.x; m[1][1] = y_.y; m[1][2] = y_.z; m[1][3] = y_.w;
        m[2][0] = z_.x; m[2][1] = z_.y; m[2][2] = z_.z; m[2][3] = z_.w;
        m[3][0] = w_.x; m[3][1] = w_.y; m[3][2] = w_.z; m[3][3] = w_.w;
    }
    
    bool operator==(const dm_mat4& other) const {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (m[i][j] != other.m[i][j]) return false;
            }
        }
        return true;
    }
    bool operator!=(const dm_mat4& other) const { return !(*this == other); }
    
    static dm_mat4 identity() { return dm_mat4(); }
};

struct dm_color {
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
    float a = 1.0f;
    
    dm_color() = default;
    dm_color(float r_, float g_, float b_, float a_ = 1.0f) : r(r_), g(g_), b(b_), a(a_) {}
    
    bool operator==(const dm_color& other) const { 
        return r == other.r && g == other.g && b == other.b && a == other.a; 
    }
    bool operator!=(const dm_color& other) const { return !(*this == other); }
};

// Constants and helper defines
#define dm_mat4_identity dm_mat4::identity()
#define dm_transform_IDENTITY dm_transform::identity()

// Additional math utilities
namespace dm_math {
    constexpr float PI = 3.14159265358979323846f;
    constexpr float TWO_PI = 2.0f * PI;
    constexpr float HALF_PI = 0.5f * PI;
    
    inline float deg_to_rad(float degrees) { return degrees * PI / 180.0f; }
    inline float rad_to_deg(float radians) { return radians * 180.0f / PI; }
    
    inline float dot(const dm_vec3& a, const dm_vec3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
    
    inline dm_vec3 cross(const dm_vec3& a, const dm_vec3& b) {
        return dm_vec3(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        );
    }
}