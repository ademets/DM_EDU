// Copyright branedev, Inc. All Rights Reserved.
#include "dm_file.h"

#include "dm_logging.h"
#include "dm_scene_io.h"
#include "dm_assimp.h"
#include "dm_gltf.h"


bool get_file_extension(const dm_string& filepath, dm_string& file_ext) {
	dm_string throw_away;
	return filepath.Split(".", &throw_away, &file_ext, ESearchCase::IgnoreCase, ESearchDir::FromEnd);
}

dm_scene_type ext_to_type(const dm_string& ext) {
	if (ext.Equals("dm")) {
		return dm_scene_type::st_dms;
	}
	else if (ext.Equals("dms")) {
		return dm_scene_type::st_dms;
	}
	else if (ext.Equals("dmz")) {
		return dm_scene_type::st_dmz;
	}
	else if (ext.Equals("dmb")) {
		return dm_scene_type::st_dmb;
	}
	else if (ext.Equals("fbx")) {
		return dm_scene_type::st_fbx;
	}
	else if (ext.Equals("obj")) {
		return dm_scene_type::st_obj;
	}
	else if (ext.Equals("gltf")) {
		return dm_scene_type::st_gltf;
	}
	else if (ext.Equals("glb")) {
		return dm_scene_type::st_glb;
	}
	return dm_scene_type::st_unknown;
}

dm_string type_to_ext(const dm_scene_type type) {
	switch (type) {
	case dm_scene_type::st_dms: return dm_string("dms");
	case dm_scene_type::st_dmz: return dm_string("dmz");
	case dm_scene_type::st_dmb: return dm_string("dmb");
	case dm_scene_type::st_fbx: return dm_string("fbx");
	case dm_scene_type::st_obj: return dm_string("obj");
	case dm_scene_type::st_gltf: return dm_string("gltf");
	case dm_scene_type::st_glb: return dm_string("glb");
	default: return dm_string("");
	}
	return dm_string("");
}

void
dm_scene_export(const dm_string& filename, const dm_scene* scene, bool save_textures, dm_scene_type type)
{
	dm_string ext;
	bool has_extension = get_file_extension(filename, ext);
	dm_scene_type save_as = type;
	if ((has_extension == true) && (type == dm_scene_type::st_from_file_extension)) {
		save_as = ext_to_type(ext);
	}
	switch (save_as) {
	case dm_scene_type::st_dms: dm_scene_save(scene, filename); break;
	case dm_scene_type::st_dmb: dm_scene_save(scene, filename); break;
	case dm_scene_type::st_dmz: dm_scene_save(scene, filename); break;
	case dm_scene_type::st_fbx: dm_assimp_save(scene, filename); break;
	case dm_scene_type::st_obj: dm_assimp_save(scene, filename); break;
	case dm_scene_type::st_gltf:dm_assimp_save(scene, filename); break;
	case dm_scene_type::st_glb: dm_assimp_save(scene, filename); break;
	}
}

#define USE_ASSIMP_FOR_GLTF 1
void
dm_scene_import(const dm_string& filepath, dm_scene*& scene_, bool load_textures)
{
	dm_string ext;
	get_file_extension(filepath, ext);
	dm_scene_type type = ext_to_type(ext);

	dm_log_msg("started loading ..." + filepath);

	switch (type) {
	case dm_scene_type::st_dmb: dm_scene_load(&scene_, filepath); break;
	case dm_scene_type::st_dms: dm_scene_load(&scene_, filepath); break;
	case dm_scene_type::st_dmz: dm_scene_load(&scene_, filepath); break;
	case dm_scene_type::st_fbx: dm_assimp_load(&scene_, filepath); break;
	case dm_scene_type::st_obj: dm_assimp_load(&scene_, filepath); break;
#if USE_ASSIMP_FOR_GLTF
	case dm_scene_type::st_gltf: dm_assimp_load(&scene_, filepath); break;
	case dm_scene_type::st_glb: dm_assimp_load(&scene_, filepath); break;
#else
	case dm_scene_type::st_gltf: dm_gltf_load(&scene_, filepath); break;
	case dm_scene_type::st_glb: dm_gltf_load(&scene_, filepath); break;
#endif
	default: dm_assimp_load(&scene_, filepath); break;
	}

	//filepath.Split("/",  &scene_->_filepath, &scene_->_filename, ESearchCase::IgnoreCase, ESearchDir::FromEnd);
	//scene_->_filepath = filepath;
}

//void
//save_assimp(const dm_string& filename, const dm_scene* scene_, dm_scene_type type)
//{
//	internal::dm_assimp_save_as(filename, *scene_);
//}
//
//void
//load_assimp(const dm_string& filename, dm_scene*& scene_, bool load_textures)
//{
//	//scene_ = internal::dm_assimp_load_from_file(filename);
//	internal::dm_assimp_load_from_file(&scene_, filename);
//}
//
//void
//save_obj(const dm_string& filename, const dm_scene* scene_)
//{
//	internal::dm_assimp_save_as(filename, *scene_);
//}
//
//void
//load_obj(const dm_string& filename, dm_scene*& scene_, bool load_textures)
//{
//	//scene_ = internal::dm_assimp_load_from_file(filename);
//	internal::dm_assimp_load_from_file(&scene_, filename);
//}
//
//void
//save_gltf(const dm_string& filename, const dm_scene* scene_, bool save_textures)
//{
//	internal::dm_assimp_save_as(filename, *scene_);
//}
//
//void
//load_gltf(const dm_string& filename, dm_scene*& scene_, bool load_textures)
//{
//	//scene_ = internal::dm_assimp_load_from_file(filename);
//	internal::dm_assimp_load_from_file(&scene_, filename);
//}
//
//void
//save_fbx(const dm_string& filename, const dm_scene* scene_, bool save_textures)
//{
//	internal::dm_assimp_save_as(filename, *scene_);
//}
//
//void
//load_fbx(const dm_string& filename, dm_scene*& scene_, bool load_textures)
//{
//	//scene_ = internal::dm_assimp_load_from_file(filename);
//	internal::dm_assimp_load_from_file(&scene_, filename);
//}



//// Object that holds a FILE* and calls fclose() when it gets out of scope
//struct fclose_guard {
//	fclose_guard(FILE* fs) : fs_{ fs } {}
//	~fclose_guard() { fclose(fs_); }
//	FILE* fs_ = nullptr;
//};
//
//
//bool
//load_obj_mesh(const dm_string& filename, dm_array<int>& points,
//	dm_array<vec2i>& lines, dm_array<vec3i>& triangles,
//	dm_array<vec3>& pos, dm_array<vec3>& norm,
//	dm_array<vec2>& texcoord, bool flip_texcoord = true)
//{
//	// clear
//	auto color = dm_array<vec4>{};
//	auto radius = dm_array<float>{};
//	//reset_mesh_data(points, lines, triangles, pos, norm, texcoord, color, radius);
//
//	// obj vertices
//	auto opos = std::deque<vec3f>();
//	auto onorm = std::deque<vec3f>();
//	auto otexcoord = std::deque<vec2f>();
//
//	// vertex maps
//	auto vert_map = std::unordered_map<obj_vertex, int, obj_vertex_hash>();
//
//	// Add  vertices to the current shape
//	auto add_verts = [&](const std::vector<obj_vertex>& verts) {
//		for (auto& vert : verts) {
//			auto it = vert_map.find(vert);
//			if (it != vert_map.end()) continue;
//			auto nverts = (int)pos.size();
//			vert_map.insert(it, { vert, nverts });
//			if (vert.pos) pos.push_back(opos.at(vert.pos - 1));
//			if (vert.texcoord)
//				texcoord.push_back(otexcoord.at(vert.texcoord - 1));
//			if (vert.norm) norm.push_back(onorm.at(vert.norm - 1));
//		}
//	};
//
//	auto cb = obj_callbacks();
//	cb.vert = [&](vec3f v) { opos.push_back(v); };
//	cb.norm = [&](vec3f v) { onorm.push_back(v); };
//	cb.texcoord = [&](vec2f v) { otexcoord.push_back(v); };
//	cb.face = [&](const std::vector<obj_vertex>& verts) {
//		add_verts(verts);
//		for (auto i = 2; i < verts.size(); i++)
//			triangles.push_back({ vert_map.at(verts[0]),
//				vert_map.at(verts[i - 1]), vert_map.at(verts[i]) });
//	};
//	cb.line = [&](const std::vector<obj_vertex>& verts) {
//		add_verts(verts);
//		for (auto i = 1; i < verts.size(); i++)
//			lines.push_back({ vert_map.at(verts[i - 1]), vert_map.at(verts[i]) });
//	};
//	cb.point = [&](const std::vector<obj_vertex>& verts) {
//		add_verts(verts);
//		for (auto i = 0; i < verts.size(); i++)
//			points.push_back(vert_map.at(verts[i]));
//	};
//
//	// load obj
//	return load_obj(filename, cb, flip_texcoord);
//}
//
//bool
//save_obj_mesh(const dm_string& filename, const dm_array<int>& points,
//	const dm_array<vec2i>& lines, const dm_array<vec3i>& triangles,
//	const dm_array<vec3>& pos, const dm_array<vec3>& norm,
//	const dm_array<vec2>& texcoord, bool flip_texcoord = true)
//{
//#ifdef DM_RUNTIME_UNREAL
//	auto fs = fopen(filename.c_str(), "wt");
//#else
//	auto fs = fopen(filename.c_str(), "wt");
//#endif // DM_RUNTIME_UNREAL
//	if (!fs) return false;
//	fclose_guard fs_{ fs };
//
//	for (auto& p : pos) fprintf(fs, "v %g %g %g\n", p.x, p.y, p.z);
//	for (auto& n : norm) fprintf(fs, "vn %g %g %g\n", n.x, n.y, n.z);
//	for (auto& t : texcoord)
//		fprintf(fs, "vt %g %g\n", t.x, (flip_texcoord) ? 1 - t.y : t.y);
//	auto mask = obj_vertex{ 1, texcoord.empty() ? 0 : 1, norm.empty() ? 0 : 1 };
//	auto vert = [mask](int i) {
//		return obj_vertex{
//			(i + 1) * mask.pos, (i + 1) * mask.texcoord, (i + 1) * mask.norm };
//	};
//	for (auto& t : triangles)
//		fprintf(fs, "f %s %s %s\n", to_string(vert(t.x)).c_str(),
//			to_string(vert(t.y)).c_str(), to_string(vert(t.z)).c_str());
//	for (auto& l : lines)
//		fprintf(fs, "l %s %s\n", to_string(vert(l.x)).c_str(),
//			to_string(vert(l.y)).c_str());
//	for (auto& p : points) fprintf(fs, "p %s\n", to_string(vert(p)).c_str());
//
//	fclose(fs);
//	return true;
//}
