#include <iostream>
#include "dmcore/include/dm_std_complete.h"

// Core function implementations for std backend
dm_status dm_initialize(const dm_initialize_params* params) {
    if (!params) {
        return dm_status(dm_status::invalid_nullpointer_arg, "params cannot be null");
    }
    std::cout << "dmcore initialized with API version: " << params->api_version << std::endl;
    return dm_status(dm_status::okay);
}

dm_status dm_shutdown() {
    std::cout << "dmcore shutdown complete" << std::endl;
    return dm_status(dm_status::okay);
}

dm_status dm_scene_create(dm_scene** scene) {
    if (!scene) {
        return dm_status(dm_status::invalid_nullpointer_arg, "scene pointer cannot be null");
    }
    *scene = new dm_scene();
    std::cout << "Scene created successfully" << std::endl;
    return dm_status(dm_status::okay);
}

dm_status dm_scene_remove(dm_scene* scene) {
    if (!scene) {
        return dm_status(dm_status::invalid_nullpointer_arg, "scene cannot be null");
    }
    
    // Clean up nodes
    for (auto* node : scene->nodes) {
        delete node;
    }
    
    // Clean up other resources
    for (auto* mesh : scene->meshes) {
        delete mesh;
    }
    for (auto* camera : scene->cameras) {
        delete camera;
    }
    for (auto* material : scene->materials) {
        delete material;
    }
    for (auto* texture : scene->textures) {
        delete texture;
    }
    for (auto* animation : scene->animations) {
        delete animation;
    }
    for (auto* skin : scene->skins) {
        delete skin;
    }
    for (auto* joint : scene->joints) {
        delete joint;
    }
    for (auto* instance : scene->instances) {
        delete instance;
    }
    for (auto* sub_scene : scene->scenes) {
        // Don't recursively delete sub-scenes here to avoid infinite loops
        // They should be managed separately
    }
    
    delete scene;
    std::cout << "Scene removed successfully" << std::endl;
    return dm_status(dm_status::okay);
}

// Scene query functions
bool dm_scene_has_nodes(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->nodes);
}

bool dm_scene_has_meshes(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->meshes);
}

bool dm_scene_has_animations(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->animations);
}

bool dm_scene_has_instances(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->instances);
}

bool dm_scene_has_cameras(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->cameras);
}

bool dm_scene_has_materials(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->materials);
}

bool dm_scene_has_textures(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->textures);
}

bool dm_scene_has_skins(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->skins);
}

bool dm_scene_has_scenes(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->scenes);
}

bool dm_scene_has_cmds(const dm_scene* scene) {
    return scene && !dm_array_empty(scene->cmds);
}

// Scene count functions
int dm_scene_num_nodes(const dm_scene* scene) {
    return scene ? dm_array_length(scene->nodes) : 0;
}

int dm_scene_num_meshes(const dm_scene* scene) {
    return scene ? dm_array_length(scene->meshes) : 0;
}

int dm_scene_num_animations(const dm_scene* scene) {
    return scene ? dm_array_length(scene->animations) : 0;
}

int dm_scene_num_instances(const dm_scene* scene) {
    return scene ? dm_array_length(scene->instances) : 0;
}

int dm_scene_num_cameras(const dm_scene* scene) {
    return scene ? dm_array_length(scene->cameras) : 0;
}

int dm_scene_num_materials(const dm_scene* scene) {
    return scene ? dm_array_length(scene->materials) : 0;
}

int dm_scene_num_textures(const dm_scene* scene) {
    return scene ? dm_array_length(scene->textures) : 0;
}

int dm_scene_num_skins(const dm_scene* scene) {
    return scene ? dm_array_length(scene->skins) : 0;
}

int dm_scene_num_scenes(const dm_scene* scene) {
    return scene ? dm_array_length(scene->scenes) : 0;
}

int dm_scene_num_cmds(const dm_scene* scene) {
    return scene ? dm_array_length(scene->cmds) : 0;
}

// Additional scene query functions
int dm_scene_num_joints(const dm_scene* scene) {
    return scene ? dm_array_length(scene->joints) : 0;
}

// Node functions
dm_node* dm_node_create(const dm_string& name, dm_transform transform, dm_node* parent) {
    dm_node* node = new dm_node(name, transform, parent);
    
    if (parent != nullptr) {
        dm_array_add(parent->children, node);
    }
    
    return node;
}

dm_node* dm_node_create(const dm_string& name, dm_transform transform, dm_string& parentId) {
    (void)parentId; // Suppress unused parameter warning
    // Simplified implementation - just create without parent lookup
    return dm_node_create(name, transform, nullptr);
}

dm_node* dm_node_copy(dm_node* node) {
    if (!node) return nullptr;
    
    dm_node* copy = new dm_node(node->name + "_copy", node->transform);
    
    // Copy children recursively
    for (dm_node* child : node->children) {
        dm_node* child_copy = dm_node_copy(child);
        if (child_copy) {
            child_copy->parent = copy;
            dm_array_add(copy->children, child_copy);
        }
    }
    
    return copy;
}

void dm_node_delete(dm_node*& node, bool delete_children) {
    if (!node) return;
    
    if (delete_children) {
        for (dm_node* child : node->children) {
            dm_node_delete(child, true);
        }
    }
    
    // Remove from parent
    if (node->parent) {
        dm_array_remove(node->parent->children, node);
    }
    
    delete node;
    node = nullptr;
}

void dm_node_clone(dm_node* in_node, dm_node* out_node, bool clone_children) {
    if (!in_node || !out_node) return;
    
    out_node->name = in_node->name;
    out_node->transform = in_node->transform;
    
    if (clone_children) {
        for (dm_node* child : in_node->children) {
            dm_node* cloned_child = dm_node_copy(child);
            if (cloned_child) {
                cloned_child->parent = out_node;
                dm_array_add(out_node->children, cloned_child);
            }
        }
    }
}

bool dm_node_compare(const dm_node* node_a, const dm_node* node_b) {
    if (!node_a || !node_b) return false;
    
    return node_a->name == node_b->name && 
           node_a->transform == node_b->transform;
}

void dm_node_move_relative(dm_node* joint, dm_transform delta_transform) {
    if (!joint) return;
    
    joint->transform.translation = joint->transform.translation + delta_transform.translation;
    // Simplified - just add translation, skip rotation/scale
}

void dm_node_flip(dm_node* node, int flip_axis, bool flip_child_nodes) {
    // Simplified implementation
    if (!node) return;
    
    switch (flip_axis) {
        case 1: // X
            node->transform.scale.x *= -1.0f;
            break;
        case 2: // Y
            node->transform.scale.y *= -1.0f;
            break;
        case 3: // Z
            node->transform.scale.z *= -1.0f;
            break;
    }
    
    if (flip_child_nodes) {
        for (dm_node* child : node->children) {
            dm_node_flip(child, flip_axis, true);
        }
    }
}

void dm_node_mirror(dm_node* node, int flip_axis, bool flip_child_nodes) {
    // For simplicity, just call flip
    dm_node_flip(node, flip_axis, flip_child_nodes);
}

void dm_node_reparent(dm_node* node, dm_node* new_parent) {
    if (!node) return;
    
    // Remove from old parent
    if (node->parent) {
        dm_array_remove(node->parent->children, node);
    }
    
    // Set new parent
    node->parent = new_parent;
    if (new_parent) {
        dm_array_add(new_parent->children, node);
    }
}

// Scene update functions
dm_status dm_scene_update(dm_scene* scene, float delta_time) {
    if (!scene) {
        return dm_status(dm_status::invalid_nullpointer_arg, "scene cannot be null");
    }
    
    // Basic scene update - just mark as not dirty
    // In a real implementation, this would update animations, physics, etc.
    std::cout << "Scene updated with delta time: " << delta_time << "s" << std::endl;
    return dm_status(dm_status::okay);
}

dm_status dm_scene_from_json(dm_scene* scene, dm_string& str, bool merge_in) {
    if (!scene) {
        return dm_status(dm_status::invalid_nullpointer_arg, "scene cannot be null");
    }
    
    std::cout << "Loading scene from JSON (simplified implementation)" << std::endl;
    std::cout << "JSON data length: " << dm_string_length(str) << " characters" << std::endl;
    std::cout << "Merge mode: " << (merge_in ? "true" : "false") << std::endl;
    
    return dm_status(dm_status::okay);
}

int dm_scene_get_meshes(dm_scene* scene, dm_mesh_handle* meshes) {
    if (!scene || !meshes) return 0;
    
    int num_meshes = dm_scene_num_meshes(scene);
    if (num_meshes > 0) {
        *meshes = static_cast<dm_mesh_handle>(dm_array_get(scene->meshes, 0));
        return num_meshes;
    } else {
        *meshes = nullptr;
        return 0;
    }
}

// Scene object creation functions
dm_mesh* dm_mesh_create(const dm_string& name) {
    dm_mesh* mesh = new dm_mesh();
    mesh->name = name;
    return mesh;
}

dm_material* dm_material_create(const dm_string& name) {
    dm_material* material = new dm_material();
    material->name = name;
    return material;
}

dm_texture* dm_texture_create(const dm_string& name, const dm_string& uri) {
    dm_texture* texture = new dm_texture();
    texture->name = name;
    texture->uri = uri;
    return texture;
}

dm_camera* dm_camera_create(const dm_string& name) {
    dm_camera* camera = new dm_camera();
    camera->name = name;
    return camera;
}

dm_animation* dm_animation_create(const dm_string& name, float duration) {
    dm_animation* animation = new dm_animation();
    animation->name = name;
    animation->duration = duration;
    return animation;
}

dm_primitive* dm_primitive_create_cube(float size) {
    dm_primitive* primitive = new dm_primitive();
    
    float half = size * 0.5f;
    
    // Create cube vertices
    dm_array_add(primitive->vertices, dm_vec3(-half, -half, -half)); // 0
    dm_array_add(primitive->vertices, dm_vec3( half, -half, -half)); // 1
    dm_array_add(primitive->vertices, dm_vec3( half,  half, -half)); // 2
    dm_array_add(primitive->vertices, dm_vec3(-half,  half, -half)); // 3
    dm_array_add(primitive->vertices, dm_vec3(-half, -half,  half)); // 4
    dm_array_add(primitive->vertices, dm_vec3( half, -half,  half)); // 5
    dm_array_add(primitive->vertices, dm_vec3( half,  half,  half)); // 6
    dm_array_add(primitive->vertices, dm_vec3(-half,  half,  half)); // 7
    
    // Create normals (simplified - just face normals)
    for (int i = 0; i < 8; ++i) {
        dm_array_add(primitive->normals, dm_vec3(0.0f, 0.0f, 1.0f));
    }
    
    // Create cube indices (12 triangles = 36 indices)
    int cube_indices[] = {
        0, 1, 2,  2, 3, 0,  // Front face
        1, 5, 6,  6, 2, 1,  // Right face
        5, 4, 7,  7, 6, 5,  // Back face
        4, 0, 3,  3, 7, 4,  // Left face
        3, 2, 6,  6, 7, 3,  // Top face
        4, 5, 1,  1, 0, 4   // Bottom face
    };
    
    for (int i = 0; i < 36; ++i) {
        dm_array_add(primitive->indices, cube_indices[i]);
    }
    
    // Create UV coordinates
    for (int i = 0; i < 8; ++i) {
        dm_array_add(primitive->uvs, dm_vec2(0.0f, 0.0f));
    }
    
    return primitive;
}

// Scene find functions (based on original dmcore)
dm_node* dm_scene_find_node(const dm_scene* scene, const dm_string& name) {
    if (!scene) return nullptr;
    for (dm_node* node : scene->nodes) {
        if (node && node->name == name) {
            return node;
        }
    }
    return nullptr;
}

dm_mesh* dm_scene_find_mesh(const dm_scene* scene, const dm_string& name) {
    if (!scene) return nullptr;
    for (dm_mesh* mesh : scene->meshes) {
        if (mesh && mesh->name == name) {
            return mesh;
        }
    }
    return nullptr;
}

dm_material* dm_scene_find_material(const dm_scene* scene, const dm_string& name) {
    if (!scene) return nullptr;
    for (dm_material* material : scene->materials) {
        if (material && material->name == name) {
            return material;
        }
    }
    return nullptr;
}

// Main application
int main() {
    std::cout << "Dancing Meshes - DMCore Integration Test\n";
    std::cout << "=========================================\n";
    
    // Initialize dmcore
    dm_initialize_params init_params;
    init_params.api_version = 41;
    dm_status status = dm_initialize(&init_params);
    
    if (!status.is_ok()) {
        std::cerr << "Failed to initialize dmcore: " << status.error_string << std::endl;
        return -1;
    }
    
    // Create a scene
    dm_scene* scene = nullptr;
    status = dm_scene_create(&scene);
    
    if (!status.is_ok() || !scene) {
        std::cerr << "Failed to create scene: " << status.error_string << std::endl;
        dm_shutdown();
        return -1;
    }
    
    std::cout << "Scene created successfully\n";
    
    // Create a node hierarchy
    dm_transform root_transform = dm_transform::identity();
    dm_node* root_node = dm_node_create("root", root_transform, nullptr);
    
    if (root_node) {
        std::cout << "Root node created: " << root_node->name << std::endl;
        
        // Add root node to scene
        dm_array_add(scene->nodes, root_node);
        
        // Create child nodes
        dm_transform child_transform = dm_transform::identity();
        child_transform.translation = dm_vec3(1.0f, 0.0f, 0.0f);
        
        dm_node* child1 = dm_node_create("child1", child_transform, root_node);
        dm_node* child2 = dm_node_create("child2", child_transform, root_node);
        
        if (child1 && child2) {
            std::cout << "Child nodes created: " << child1->name << ", " << child2->name << std::endl;
        }
        
        // Test node operations
        std::cout << "Root node has " << dm_array_length(root_node->children) << " children" << std::endl;
        
        // Test node copy
        dm_node* copied_node = dm_node_copy(child1);
        if (copied_node) {
            std::cout << "Node copied: " << copied_node->name << std::endl;
            dm_node_delete(copied_node, true);
        }
    }
    
    // Create and test mesh functionality
    std::cout << "\nMesh Creation Tests:\n";
    dm_mesh* cube_mesh = dm_mesh_create("test_cube");
    dm_primitive* cube_primitive = dm_primitive_create_cube(2.0f);
    dm_array_add(cube_mesh->primitives, *cube_primitive);
    dm_array_add(scene->meshes, cube_mesh);
    
    std::cout << "Created cube mesh with " << dm_array_length(cube_primitive->vertices) << " vertices" << std::endl;
    std::cout << "Cube has " << dm_array_length(cube_primitive->indices) << " indices" << std::endl;
    
    // Create and test material
    dm_material* test_material = dm_material_create("red_material");
    test_material->color_diffuse = dm_vec3(1.0f, 0.0f, 0.0f);  // Red
    test_material->roughness = 0.3f;
    test_material->metalness = 0.1f;
    dm_array_add(scene->materials, test_material);
    
    // Assign material to primitive
    cube_primitive->material = test_material;
    std::cout << "Created material: " << test_material->name << " with diffuse color (" 
              << test_material->color_diffuse.x << "," << test_material->color_diffuse.y 
              << "," << test_material->color_diffuse.z << ")" << std::endl;
    
    // Create camera
    dm_camera* test_camera = dm_camera_create("main_camera");
    test_camera->focal = 0.035f;  // 35mm
    test_camera->near_plane = 0.1f;
    test_camera->far_plane = 1000.0f;
    dm_array_add(scene->cameras, test_camera);
    
    std::cout << "Created camera: " << test_camera->name << " with focal length " 
              << test_camera->focal << "m" << std::endl;
    
    // Create animation
    dm_animation* test_animation = dm_animation_create("rotation_anim", 5.0f);
    dm_animation_channel channel;
    channel.target_node = "child1";
    channel.target_path = "rotation";
    channel.interpolation = "LINEAR";
    
    // Add some keyframes
    dm_array_add(channel.input, 0.0f);
    dm_array_add(channel.input, 2.5f);
    dm_array_add(channel.input, 5.0f);
    
    dm_array_add(channel.output_quat, dm_quat::identity());
    dm_array_add(channel.output_quat, dm_quat(0.0f, 0.707f, 0.0f, 0.707f));  // 90 deg Y
    dm_array_add(channel.output_quat, dm_quat::identity());
    
    dm_array_add(test_animation->channels, channel);
    dm_array_add(scene->animations, test_animation);
    
    std::cout << "Created animation: " << test_animation->name << " with duration " 
              << test_animation->duration << "s and " << dm_array_length(test_animation->channels) 
              << " channel(s)" << std::endl;
    
    // Test scene finding
    std::cout << "\nScene Search Tests:\n";
    dm_node* found_node = dm_scene_find_node(scene, "child1");
    if (found_node) {
        std::cout << "Found node: " << found_node->name << std::endl;
    }
    
    dm_mesh* found_mesh = dm_scene_find_mesh(scene, "test_cube");
    if (found_mesh) {
        std::cout << "Found mesh: " << found_mesh->name << " with " 
                  << dm_array_length(found_mesh->primitives) << " primitive(s)" << std::endl;
    }
    
    dm_material* found_material = dm_scene_find_material(scene, "red_material");
    if (found_material) {
        std::cout << "Found material: " << found_material->name << std::endl;
    }
    
    // Check scene contents
    std::cout << "\nFinal Scene Statistics:\n";
    std::cout << "  Nodes: " << dm_scene_num_nodes(scene) << std::endl;
    std::cout << "  Meshes: " << dm_scene_num_meshes(scene) << std::endl;
    std::cout << "  Animations: " << dm_scene_num_animations(scene) << std::endl;
    std::cout << "  Cameras: " << dm_scene_num_cameras(scene) << std::endl;
    std::cout << "  Materials: " << dm_scene_num_materials(scene) << std::endl;
    std::cout << "  Textures: " << dm_scene_num_textures(scene) << std::endl;
    std::cout << "  Skins: " << dm_scene_num_skins(scene) << std::endl;
    std::cout << "  Joints: " << dm_scene_num_joints(scene) << std::endl;
    std::cout << "  Instances: " << dm_scene_num_instances(scene) << std::endl;
    std::cout << "  Sub-scenes: " << dm_scene_num_scenes(scene) << std::endl;
    std::cout << "  Commands: " << dm_scene_num_cmds(scene) << std::endl;
    
    // Test scene update
    dm_scene_update(scene, 0.016f); // 60 FPS
    
    // Test JSON loading (simplified)
    dm_string test_json = "{\"scene\": {\"nodes\": []}}";
    dm_scene_from_json(scene, test_json, false);
    
    // Test string operations
    std::cout << "\nString Tests:\n";
    dm_string test_str = "Hello, DMCore!";
    std::cout << "Test string: " << test_str << std::endl;
    std::cout << "Length: " << dm_string_length(test_str) << std::endl;
    std::cout << "Contains 'DMCore': " << (dm_string_contains(test_str, "DMCore") ? "true" : "false") << std::endl;
    
    dm_string_append_char(test_str, '!');
    std::cout << "After append: " << test_str << std::endl;
    
    // Test math operations
    std::cout << "\nMath Tests:\n";
    dm_vec3 vec1(1.0f, 2.0f, 3.0f);
    dm_vec3 vec2(4.0f, 5.0f, 6.0f);
    dm_vec3 vec_sum = vec1 + vec2;
    
    std::cout << "Vector addition: (" << vec1.x << "," << vec1.y << "," << vec1.z << ") + ";
    std::cout << "(" << vec2.x << "," << vec2.y << "," << vec2.z << ") = ";
    std::cout << "(" << vec_sum.x << "," << vec_sum.y << "," << vec_sum.z << ")" << std::endl;
    
    std::cout << "Vector length: " << vec1.length() << std::endl;
    
    // Test transforms
    dm_transform test_transform;
    test_transform.translation = dm_vec3(5.0f, 10.0f, 15.0f);
    test_transform.scale = dm_vec3(2.0f, 2.0f, 2.0f);
    
    std::cout << "Transform translation: (" << test_transform.translation.x << "," 
              << test_transform.translation.y << "," << test_transform.translation.z << ")" << std::endl;
    
    // Cleanup
    dm_scene_remove(scene);
    dm_shutdown();
    
    std::cout << "\nTest completed successfully!" << std::endl;
    return 0;
}