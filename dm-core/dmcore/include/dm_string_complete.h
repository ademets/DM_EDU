// Copyright branedev, Inc. All Rights Reserved.
#pragma once

#include <string>
#include <iostream>
#include <cstdint>

// Force std implementation
using dm_string = std::string;

// String utility functions for std::string
inline int32_t       dm_string_length(const dm_string& str) { return static_cast<int32_t>(str.length()); }
inline bool          dm_string_contains(const dm_string& str, const dm_string& sub_str) { return str.find(sub_str) != std::string::npos; }
inline dm_string     dm_string_substring(const dm_string& str, int32_t start_at) { return str.substr(start_at); }
inline void          dm_string_reserve(dm_string& str, uint32_t length) { str.reserve(length); }
inline std::string   dm_string_to_cstr(const dm_string& str) { return str; }
inline std::string   dm_string_to_std(const dm_string& str) { return str; }
inline dm_string     dm_string_from_std(const std::string& str) { return str; }
inline void          dm_string_append_char(dm_string& str, char c) { str += c; }
inline bool          dm_string_is_empty(const dm_string& str) { return str.empty(); }
inline dm_string     dm_string_from_bool(const bool b) { return (b ? "true" : "false"); }
inline dm_string     dm_string_from_bool_numeric(const bool b) { return (b ? "1" : "0"); }
inline const char*   dm_string_c_str(const dm_string& str) { return str.c_str(); }

// Additional string utilities that might be needed
inline dm_string     dm_string_from_int(int value) { return std::to_string(value); }
inline dm_string     dm_string_from_float(float value) { return std::to_string(value); }
inline dm_string     dm_string_from_double(double value) { return std::to_string(value); }

// String operations
inline dm_string     dm_string_append(const dm_string& a, const dm_string& b) { return a + b; }
inline dm_string     dm_string_trim(const dm_string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

// dm_string extensions for Unreal-like interface
namespace dm_string_ext {
    inline dm_string FromInt(int32_t value) { return std::to_string(value); }
    inline dm_string FromFloat(float value) { return std::to_string(value); }
    inline dm_string FromBool(bool value) { return value ? "true" : "false"; }
}

#define dm_text(x) x