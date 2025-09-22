// Copyright branedev, Inc. All Rights Reserved.
#pragma once

#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <algorithm>
#include <cstdint>

// Force std implementation
template<typename T>             using dm_array = std::vector<T>;
template<typename T, typename C> using dm_map = std::unordered_map<T, C>;
template<typename T>             using dm_deque = std::deque<T>;

// Array wrapper functions for std::vector
template<typename T> inline int32_t dm_array_length(const dm_array<T>& arr) { return static_cast<int32_t>(arr.size()); }
template<typename T> inline int32_t dm_array_add(dm_array<T>& arr, const T& item) { 
    arr.push_back(item); 
    return static_cast<int32_t>(arr.size() - 1); 
}
template<typename T> inline int32_t dm_array_add_unique(dm_array<T>& arr, const T& item) { 
    auto it = std::find(arr.begin(), arr.end(), item);
    if (it == arr.end()) {
        arr.push_back(item);
        return static_cast<int32_t>(arr.size() - 1);
    }
    return static_cast<int32_t>(std::distance(arr.begin(), it));
}
template<typename T> inline int32_t dm_array_remove(dm_array<T>& arr, const T& item) { 
    auto it = std::find(arr.begin(), arr.end(), item);
    if (it != arr.end()) {
        arr.erase(it);
        return 1;
    }
    return 0;
}
template<typename T> inline T& dm_array_last(dm_array<T>& arr, uint32_t index_from_last = 0) { 
    return arr[arr.size() - 1 - index_from_last]; 
}
template<typename T> inline T& dm_array_get(dm_array<T>& arr, uint32_t index) { return arr[index]; }
template<typename T> inline const T& dm_array_get(const dm_array<T>& arr, uint32_t index) { return arr[index]; }
template<typename T> inline void dm_array_clear(dm_array<T>& arr) { arr.clear(); }
template<typename T> inline void dm_array_reserve(dm_array<T>& arr, uint32_t length) { arr.reserve(length); }
template<typename T> inline void dm_array_resize(dm_array<T>& arr, uint32_t length) { arr.resize(length); }
template<typename T> inline bool dm_array_empty(const dm_array<T>& arr) { return arr.empty(); }

// Additional utility functions
template<typename T> inline void dm_array_push_back(dm_array<T>& arr, const T& item) { arr.push_back(item); }
template<typename T> inline void dm_array_pop_back(dm_array<T>& arr) { if (!arr.empty()) arr.pop_back(); }
template<typename T> inline T* dm_array_data(dm_array<T>& arr) { return arr.data(); }
template<typename T> inline const T* dm_array_data(const dm_array<T>& arr) { return arr.data(); }

// Map wrapper functions
template<typename K, typename V> inline void dm_map_insert(dm_map<K, V>& map, const K& key, const V& value) { 
    map[key] = value; 
}
template<typename K, typename V> inline bool dm_map_contains(const dm_map<K, V>& map, const K& key) { 
    return map.find(key) != map.end(); 
}
template<typename K, typename V> inline V* dm_map_find(dm_map<K, V>& map, const K& key) { 
    auto it = map.find(key);
    return (it != map.end()) ? &it->second : nullptr;
}
template<typename K, typename V> inline const V* dm_map_find(const dm_map<K, V>& map, const K& key) { 
    auto it = map.find(key);
    return (it != map.end()) ? &it->second : nullptr;
}
template<typename K, typename V> inline bool dm_map_remove(dm_map<K, V>& map, const K& key) { 
    return map.erase(key) > 0; 
}
template<typename K, typename V> inline void dm_map_clear(dm_map<K, V>& map) { map.clear(); }
template<typename K, typename V> inline int32_t dm_map_size(const dm_map<K, V>& map) { 
    return static_cast<int32_t>(map.size()); 
}
template<typename K, typename V> inline bool dm_map_empty(const dm_map<K, V>& map) { return map.empty(); }