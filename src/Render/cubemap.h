#pragma once

#include <string_view>

class Cubemap
{
	public:
		explicit Cubemap(std::string_view directory_path);

		std::size_t get_mesh_res_id() const;

	private:
		std::size_t mesh_res_id_;
};