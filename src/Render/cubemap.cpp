#include "cubemap.h"
#include "Resource/resource_manager.h"

Cubemap::Cubemap(std::string_view directory_path)
	: mesh_res_id_(resource::add_cubemap(directory_path))
{}

std::size_t Cubemap::get_mesh_res_id() const
{
	return mesh_res_id_;
}