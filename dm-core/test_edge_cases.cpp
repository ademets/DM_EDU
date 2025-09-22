#include <iostream>
#include <cassert>
#include "dmcore_functions.h"

// Edge case testing for dmcore std implementation

// Test status system
bool test_status_system() {
    std::cout << "Testing status system...\n";
    
    // Test successful status
    dm_status ok_status;
    assert(ok_status.is_ok());
    assert(ok_status.state == dm_status::okay);
    
    // Test error status
    dm_status error_status(dm_status::file_not_found, "Test error message");
    assert(!error_status.is_ok());
    assert(error_status.state == dm_status::file_not_found);
    assert(error_status.error_string == "Test error message");
    
    // Test implicit bool conversion
    assert(ok_status);
    assert(!error_status);
    
    std::cout << "Status system tests passed!\n";
    return true;
}

// Test string operations
bool test_string_operations() {
    std::cout << "Testing string operations...\n";
    
    dm_string test_str = "Hello World";
    
    // Test basic properties
    assert(dm_string_length(test_str) == 11);
    assert(!dm_string_is_empty(test_str));
    assert(dm_string_contains(test_str, "World"));
    assert(!dm_string_contains(test_str, "xyz"));
    
    // Test substring
    dm_string sub = dm_string_substring(test_str, 6);
    assert(sub == "World");
    
    // Test append
    dm_string_append_char(test_str, '!');
    assert(test_str == "Hello World!");
    
    // Test conversions
    assert(dm_string_from_bool(true) == "true");
    assert(dm_string_from_bool(false) == "false");
    assert(dm_string_from_bool_numeric(true) == "1");
    assert(dm_string_from_bool_numeric(false) == "0");
    
    // Test numeric conversions
    assert(dm_string_from_int(42) == "42");
    assert(dm_string_from_float(3.14f) == "3.140000");
    
    // Test empty string
    dm_string empty_str;
    assert(dm_string_is_empty(empty_str));
    assert(dm_string_length(empty_str) == 0);
    
    std::cout << "String operations tests passed!\n";
    return true;
}

// Test container operations
bool test_container_operations() {
    std::cout << "Testing container operations...\n";
    
    dm_array<int> test_array;
    
    // Test empty array
    assert(dm_array_empty(test_array));
    assert(dm_array_length(test_array) == 0);
    
    // Test adding elements
    dm_array_add(test_array, 10);
    dm_array_add(test_array, 20);
    dm_array_add(test_array, 30);
    
    assert(!dm_array_empty(test_array));
    assert(dm_array_length(test_array) == 3);
    assert(dm_array_get(test_array, 0) == 10);
    assert(dm_array_get(test_array, 1) == 20);
    assert(dm_array_get(test_array, 2) == 30);
    
    // Test last element
    assert(dm_array_last(test_array) == 30);
    assert(dm_array_last(test_array, 1) == 20);
    
    // Test unique add
    int old_size = dm_array_length(test_array);
    dm_array_add_unique(test_array, 20);  // Should not add duplicate
    assert(dm_array_length(test_array) == old_size);
    
    dm_array_add_unique(test_array, 40);  // Should add new value
    assert(dm_array_length(test_array) == old_size + 1);
    assert(dm_array_last(test_array) == 40);
    
    // Test removal
    int removed = dm_array_remove(test_array, 20);
    assert(removed == 1);
    assert(dm_array_length(test_array) == 3);
    
    // Test removal of non-existent element
    removed = dm_array_remove(test_array, 999);
    assert(removed == 0);
    
    // Test clear
    dm_array_clear(test_array);
    assert(dm_array_empty(test_array));
    assert(dm_array_length(test_array) == 0);
    
    std::cout << "Container operations tests passed!\n";
    return true;
}

// Test math operations
bool test_math_operations() {
    std::cout << "Testing math operations...\n";
    
    // Test vector operations
    dm_vec3 v1(1.0f, 2.0f, 3.0f);
    dm_vec3 v2(4.0f, 5.0f, 6.0f);
    
    dm_vec3 sum = v1 + v2;
    assert(sum.x == 5.0f && sum.y == 7.0f && sum.z == 9.0f);
    
    dm_vec3 diff = v2 - v1;
    assert(diff.x == 3.0f && diff.y == 3.0f && diff.z == 3.0f);
    
    dm_vec3 scaled = v1 * 2.0f;
    assert(scaled.x == 2.0f && scaled.y == 4.0f && scaled.z == 6.0f);
    
    // Test length
    dm_vec3 unit_x(1.0f, 0.0f, 0.0f);
    assert(std::abs(unit_x.length() - 1.0f) < 0.001f);
    
    // Test normalization
    dm_vec3 normalized = v1.normalized();
    assert(std::abs(normalized.length() - 1.0f) < 0.001f);
    
    // Test transform
    dm_transform trans = dm_transform::identity();
    assert(trans.translation.x == 0.0f);
    assert(trans.scale.x == 1.0f);
    assert(trans.rotation.w == 1.0f);  // Identity quaternion
    
    // Test matrix
    dm_mat4 identity = dm_mat4::identity();
    assert(identity.m[0][0] == 1.0f);
    assert(identity.m[1][1] == 1.0f);
    assert(identity.m[2][2] == 1.0f);
    assert(identity.m[3][3] == 1.0f);
    assert(identity.m[0][1] == 0.0f);
    
    // Test color
    dm_color red(1.0f, 0.0f, 0.0f, 1.0f);
    assert(red.r == 1.0f && red.g == 0.0f && red.b == 0.0f && red.a == 1.0f);
    
    std::cout << "Math operations tests passed!\n";
    return true;
}

// Test scene creation and destruction edge cases
bool test_scene_edge_cases() {
    std::cout << "Testing scene edge cases...\n";
    
    // Test null pointer handling
    dm_status status = dm_scene_create(nullptr);
    assert(!status.is_ok());
    assert(status.state == dm_status::invalid_nullpointer_arg);
    
    // Test scene removal with null
    status = dm_scene_remove(nullptr);
    assert(!status.is_ok());
    
    // Test scene queries with null
    assert(!dm_scene_has_nodes(nullptr));
    assert(!dm_scene_has_meshes(nullptr));
    assert(dm_scene_num_nodes(nullptr) == 0);
    assert(dm_scene_num_meshes(nullptr) == 0);
    
    // Test scene find functions with null
    assert(dm_scene_find_node(nullptr, "test") == nullptr);
    assert(dm_scene_find_mesh(nullptr, "test") == nullptr);
    assert(dm_scene_find_material(nullptr, "test") == nullptr);
    
    // Test valid scene operations
    dm_scene* scene = nullptr;
    status = dm_scene_create(&scene);
    assert(status.is_ok());
    assert(scene != nullptr);
    
    // Test empty scene queries
    assert(!dm_scene_has_nodes(scene));
    assert(!dm_scene_has_meshes(scene));
    assert(dm_scene_num_nodes(scene) == 0);
    assert(dm_scene_num_meshes(scene) == 0);
    
    // Clean up
    status = dm_scene_remove(scene);
    assert(status.is_ok());
    
    std::cout << "Scene edge cases tests passed!\n";
    return true;
}

// Test node operations edge cases
bool test_node_edge_cases() {
    std::cout << "Testing node edge cases...\n";
    
    // Test node creation
    dm_transform identity = dm_transform::identity();
    dm_node* root = dm_node_create("root", identity, nullptr);
    assert(root != nullptr);
    assert(root->name == "root");
    assert(root->parent == nullptr);
    assert(dm_array_empty(root->children));
    
    // Test child creation
    dm_node* child = dm_node_create("child", identity, root);
    assert(child != nullptr);
    assert(child->parent == root);
    assert(dm_array_length(root->children) == 1);
    assert(dm_array_get(root->children, 0) == child);
    
    // Test node copy with null
    dm_node* null_copy = dm_node_copy(nullptr);
    assert(null_copy == nullptr);
    
    // Test node copy
    dm_node* copy = dm_node_copy(root);
    assert(copy != nullptr);
    assert(copy->name == "root_copy");
    assert(copy->parent == nullptr);
    assert(dm_array_length(copy->children) == 1);
    
    // Test node comparison
    assert(!dm_node_compare(nullptr, nullptr));
    assert(!dm_node_compare(root, nullptr));
    assert(!dm_node_compare(nullptr, child));
    assert(dm_node_compare(root, root));
    
    // Test node deletion with null
    dm_node* null_node = nullptr;
    dm_node_delete(null_node, true);  // Should not crash
    
    // Test reparenting
    dm_node* new_parent = dm_node_create("new_parent", identity, nullptr);
    dm_node_reparent(child, new_parent);
    assert(child->parent == new_parent);
    assert(dm_array_length(new_parent->children) == 1);
    assert(dm_array_empty(root->children));
    
    // Test reparenting with null
    dm_node_reparent(nullptr, new_parent);  // Should not crash
    dm_node_reparent(child, nullptr);
    assert(child->parent == nullptr);
    assert(dm_array_empty(new_parent->children));
    
    // Cleanup
    dm_node_delete(root, true);
    dm_node_delete(copy, true);
    dm_node_delete(new_parent, true);
    dm_node_delete(child, false);
    
    std::cout << "Node edge cases tests passed!\n";
    return true;
}

// Test memory management and large data
bool test_memory_management() {
    std::cout << "Testing memory management...\n";
    
    // Test large array operations
    dm_array<int> large_array;
    const int large_size = 10000;
    
    // Reserve space
    dm_array_reserve(large_array, large_size);
    
    // Add many elements
    for (int i = 0; i < large_size; ++i) {
        dm_array_add(large_array, i);
    }
    
    assert(dm_array_length(large_array) == large_size);
    assert(dm_array_get(large_array, 0) == 0);
    assert(dm_array_get(large_array, large_size - 1) == large_size - 1);
    
    // Test large string
    dm_string large_string;
    for (int i = 0; i < 1000; ++i) {
        large_string += "test";
    }
    assert(dm_string_length(large_string) == 4000);
    
    // Clear large data
    dm_array_clear(large_array);
    assert(dm_array_empty(large_array));
    
    std::cout << "Memory management tests passed!\n";
    return true;
}

int main() {
    std::cout << "Dancing Meshes - Edge Case Testing\n";
    std::cout << "==================================\n\n";
    
    bool all_passed = true;
    
    try {
        all_passed &= test_status_system();
        all_passed &= test_string_operations();
        all_passed &= test_container_operations();
        all_passed &= test_math_operations();
        all_passed &= test_scene_edge_cases();
        all_passed &= test_node_edge_cases();
        all_passed &= test_memory_management();
        
        std::cout << "\n==================================\n";
        if (all_passed) {
            std::cout << "🎉 All edge case tests passed!\n";
            std::cout << "DMCore std implementation is robust and handles edge cases properly.\n";
        } else {
            std::cout << "❌ Some tests failed!\n";
            return 1;
        }
        
    } catch (const std::exception& e) {
        std::cout << "❌ Test crashed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cout << "❌ Test crashed with unknown exception!" << std::endl;
        return 1;
    }
    
    std::cout << "\nTest completed successfully!\n";
    return 0;
}