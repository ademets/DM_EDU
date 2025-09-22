// Copyright branedev, Inc. All Rights Reserved.
#pragma once

#include "dm_status.h"
#include "dm_string.h"
#include "dm_scene.h"

// DEPRECATED
enum class dm_scene_type { st_from_file_extension, st_unknown, st_dms, st_dmb, st_dmz, st_fbx, st_obj, st_gltf, st_glb };

void dm_scene_export(const dm_string &filename, const dm_scene* scene_, bool save_textures, dm_scene_type type);
void dm_scene_import(const dm_string &filename, dm_scene*& scene_, bool load_textures);


//bool dm_file_
