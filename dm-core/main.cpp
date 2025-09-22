#include <iostream>
#include "dmcore/include/dm_core.h"
#include "dmcore/include/dm_scene.h"

int main() {
    std::cout << "Dancing Meshes - Basic Test\n";
    
    // Initialize dmcore
    dm_initialize_params init_params;
    dm_status status = dm_initialize(&init_params);
    
    if (!status.success) {
        std::cerr << "Failed to initialize dmcore\n";
        return -1;
    }
    
    // Create a scene
    dm_scene* scene = nullptr;
    status = dm_scene_create(&scene);
    
    if (!status.success || !scene) {
        std::cerr << "Failed to create scene\n";
        dm_shutdown();
        return -1;
    }
    
    std::cout << "Scene created successfully\n";
    
    // Create a simple node hierarchy
    dm_transform root_transform = {};
    dm_node* root_node = dm_node_create("root", root_transform);
    
    if (root_node) {
        std::cout << "Root node created: " << root_node->name.c_str() << "\n";
        
        // Create a child node
        dm_transform child_transform = {};
        dm_node* child_node = dm_node_create("child", child_transform, root_node);
        
        if (child_node) {
            std::cout << "Child node created: " << child_node->name.c_str() << "\n";
        }
    }
    
    // Check scene contents
    std::cout << "Scene stats:\n";
    std::cout << "  Nodes: " << dm_scene_num_nodes(scene) << "\n";
    std::cout << "  Meshes: " << dm_scene_num_meshes(scene) << "\n";
    std::cout << "  Animations: " << dm_scene_num_animations(scene) << "\n";
    
    // Cleanup
    if (root_node) {
        dm_node_delete(root_node, true);
    }
    
    dm_scene_remove(scene);
    dm_shutdown();
    
    std::cout << "Test completed successfully\n";
    return 0;
}