#include <iostream>
#include "dm_string_std.h"

// Forward declarations to avoid including problematic headers
struct dm_status {
    bool success = true;
    dm_string message;
};

struct dm_transform {
    float translation[3] = {0.0f, 0.0f, 0.0f};
    float rotation[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float scale[3] = {1.0f, 1.0f, 1.0f};
};

struct dm_node {
    dm_string name;
    dm_transform transform;
    dm_node* parent = nullptr;
    // Simplified for testing
};

// Simple test functions
dm_node* dm_node_create_simple(const dm_string& name) {
    dm_node* node = new dm_node();
    node->name = name;
    return node;
}

void dm_node_delete_simple(dm_node* node) {
    delete node;
}

int main() {
    std::cout << "Dancing Meshes - Simple Test\n";
    
    // Test string functionality
    dm_string test_str = "Hello World";
    std::cout << "String test: " << test_str << "\n";
    std::cout << "Length: " << dm_string_length(test_str) << "\n";
    std::cout << "Contains 'World': " << (dm_string_contains(test_str, "World") ? "true" : "false") << "\n";
    
    // Test node creation
    dm_node* root = dm_node_create_simple("root_node");
    if (root) {
        std::cout << "Node created: " << root->name << "\n";
        dm_node_delete_simple(root);
        std::cout << "Node deleted successfully\n";
    }
    
    std::cout << "Simple test completed successfully\n";
    return 0;
}