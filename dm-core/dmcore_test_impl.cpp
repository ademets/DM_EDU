#include "dmcore_functions.h"
#include <iostream>

// Minimal implementations for testing (subset of main_dmcore.cpp)

dm_status dm_initialize(const dm_initialize_params* params) {
    if (!params) {
        return dm_status(dm_status::invalid_nullpointer_arg, "params cannot be null");
    }
    return dm_status(dm_status::okay);
}

dm_status dm_shutdown() {
    return dm_status(dm_status::okay);
}

dm_status dm_scene_create(dm_scene** scene) {
    if (!scene) {
        return dm_status(dm_status::invalid_nullpointer_arg, "scene pointer cannot be null");
    }
    *scene = new dm_scene();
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
    for (auto* mesh : scene->meshes) { delete mesh; }
    for (auto* camera : scene->cameras) { delete camera; }
    for (auto* material : scene->materials) { delete material; }
    for (auto* texture : scene->textures) { delete texture; }
    for (auto* animation : scene->animations) { delete animation; }
    for (auto* skin : scene->skins) { delete skin; }
    for (auto* joint : scene->joints) { delete joint; }
    for (auto* instance : scene->instances) { delete instance; }
    
    delete scene;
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
}

void dm_node_flip(dm_node* node, int flip_axis, bool flip_child_nodes) {
    if (!node) return;
    
    switch (flip_axis) {
        case 1: node->transform.scale.x *= -1.0f; break;
        case 2: node->transform.scale.y *= -1.0f; break;
        case 3: node->transform.scale.z *= -1.0f; break;
    }
    
    if (flip_child_nodes) {
        for (dm_node* child : node->children) {
            dm_node_flip(child, flip_axis, true);
        }
    }
}

void dm_node_mirror(dm_node* node, int flip_axis, bool flip_child_nodes) {
    dm_node_flip(node, flip_axis, flip_child_nodes);
}

void dm_node_reparent(dm_node* node, dm_node* new_parent) {
    if (!node) return;
    
    if (node->parent) {
        dm_array_remove(node->parent->children, node);
    }
    
    node->parent = new_parent;
    if (new_parent) {
        dm_array_add(new_parent->children, node);
    }
}

// Scene find functions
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

// Stub implementations for other functions (not needed for tests)
dm_status dm_scene_update(dm_scene* scene, float delta_time) {
    (void)scene; (void)delta_time;
    return dm_status(dm_status::okay);
}

dm_status dm_scene_from_json(dm_scene* scene, dm_string& str, bool merge_in) {
    (void)scene; (void)str; (void)merge_in;
    return dm_status(dm_status::okay);
}

int dm_scene_get_meshes(dm_scene* scene, dm_mesh_handle* meshes) {
    (void)scene; (void)meshes;
    return 0;
}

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
    (void)size;
    return new dm_primitive();
}