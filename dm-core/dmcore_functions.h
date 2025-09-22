// Function declarations for dmcore std implementation
#pragma once

#include "dmcore/include/dm_std_complete.h"

// Core initialization functions
dm_status dm_initialize(const dm_initialize_params* params);
dm_status dm_shutdown();

// Scene management functions  
dm_status dm_scene_create(dm_scene** scene);
dm_status dm_scene_remove(dm_scene* scene);

// Scene query functions
bool dm_scene_has_nodes(const dm_scene* scene);
bool dm_scene_has_meshes(const dm_scene* scene);
bool dm_scene_has_animations(const dm_scene* scene);
bool dm_scene_has_instances(const dm_scene* scene);
bool dm_scene_has_cameras(const dm_scene* scene);
bool dm_scene_has_materials(const dm_scene* scene);
bool dm_scene_has_textures(const dm_scene* scene);
bool dm_scene_has_skins(const dm_scene* scene);
bool dm_scene_has_scenes(const dm_scene* scene);
bool dm_scene_has_cmds(const dm_scene* scene);

// Scene count functions
int dm_scene_num_nodes(const dm_scene* scene);
int dm_scene_num_meshes(const dm_scene* scene);
int dm_scene_num_animations(const dm_scene* scene);
int dm_scene_num_instances(const dm_scene* scene);
int dm_scene_num_cameras(const dm_scene* scene);
int dm_scene_num_materials(const dm_scene* scene);
int dm_scene_num_textures(const dm_scene* scene);
int dm_scene_num_skins(const dm_scene* scene);
int dm_scene_num_scenes(const dm_scene* scene);
int dm_scene_num_cmds(const dm_scene* scene);
int dm_scene_num_joints(const dm_scene* scene);

// Node functions
dm_node* dm_node_create(const dm_string& name, dm_transform transform, dm_node* parent = nullptr);
dm_node* dm_node_create(const dm_string& name, dm_transform transform, dm_string& parentId);
dm_node* dm_node_copy(dm_node* node);
void dm_node_delete(dm_node*& node, bool delete_children);
void dm_node_clone(dm_node* in_node, dm_node* out_node, bool clone_children);
bool dm_node_compare(const dm_node* node_a, const dm_node* node_b);
void dm_node_move_relative(dm_node* joint, dm_transform delta_transform);
void dm_node_flip(dm_node* node, int flip_axis, bool flip_child_nodes);
void dm_node_mirror(dm_node* node, int flip_axis, bool flip_child_nodes);
void dm_node_reparent(dm_node* node, dm_node* new_parent);

// Scene update functions
dm_status dm_scene_update(dm_scene* scene, float delta_time);
dm_status dm_scene_from_json(dm_scene* scene, dm_string& str, bool merge_in);
int dm_scene_get_meshes(dm_scene* scene, dm_mesh_handle* meshes);

// Scene object creation functions
dm_mesh* dm_mesh_create(const dm_string& name);
dm_material* dm_material_create(const dm_string& name);
dm_texture* dm_texture_create(const dm_string& name, const dm_string& uri);
dm_camera* dm_camera_create(const dm_string& name);
dm_animation* dm_animation_create(const dm_string& name, float duration);
dm_primitive* dm_primitive_create_cube(float size);

// Scene find functions
dm_node* dm_scene_find_node(const dm_scene* scene, const dm_string& name);
dm_mesh* dm_scene_find_mesh(const dm_scene* scene, const dm_string& name);
dm_material* dm_scene_find_material(const dm_scene* scene, const dm_string& name);