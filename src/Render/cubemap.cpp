#include "cubemap.h"
#include "Resource/resource_manager.h"

Cubemap::Cubemap(std::string_view directory_path)
	: mesh_res_id_(resource::add_cubemap(directory_path))
{}

void Cubemap::render() const
{
	/*if(const Mesh* mesh = resource::get_mesh(mesh_res_id_); mesh != nullptr)
	{
		resource::bind_shader("Skybox");
		mesh->render();
	}*/
}

std::size_t Cubemap::get_mesh_res_id() const
{
	return mesh_res_id_;
}