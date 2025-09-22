#pragma once

#include "dm_scene.h"
#include "dm_status.h"

dm_status dm_scene_load(dm_scene** scene, const dm_string path);
dm_status dm_scene_save(const dm_scene* scene, const dm_string& path);
