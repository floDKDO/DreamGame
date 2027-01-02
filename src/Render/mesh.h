#pragma once

#include "vertices.h"
#include "Common/constants.h"

class Mesh
{
	public: 
		struct Info
		{
			std::vector<GLushort> ebo_values_;
			Vertices vertices_;
			std::size_t material_res_id_ = constants::undef_res_id_;
			GLenum render_mode_ = GL_TRIANGLES;
		};

		struct Id
		{
			std::string file_name_;
			int32_t mesh_file_index_ = absent_mesh_file_index;

			bool operator==(const Id& other) const
			{
				return (file_name_ == other.file_name_ && mesh_file_index_ == other.mesh_file_index_);
			}
		};

		Mesh(const Id& mesh_id, const Info& mesh_info);
		Mesh(const Mesh&) = delete;
		Mesh(Mesh&& mesh);
		Mesh& operator=(const Mesh&) = delete;
		Mesh& operator=(Mesh&& mesh);
		~Mesh();

		void render(GLenum mode = GL_FILL) const;
		std::size_t get_material_res_id() const;
		std::size_t get_texture_res_id() const;
		bool has_transparent_material() const;
		void set_base_base_color_factor(glm::vec4 new_base_color_factor);

		static const int32_t absent_mesh_file_index;

	private:
		void load_mesh();
		void load_vertex_attribute(GLuint vbo_binding_index, attribute::Name attribute_name);
		void create_ebo();
		void create_vbo();
		void create_vao();
		void destroy_all_buffers();

		Id mesh_id_;
		Info mesh_info_;
		GLuint ebo_gl_id_, vbo_gl_id_, vao_gl_id_;
};

template <>
struct std::hash<Mesh::Id>
{
	std::size_t operator()(const Mesh::Id& mesh_res_id) const
	{
		return (std::hash<std::string>()(mesh_res_id.file_name_) ^ (std::hash<int32_t>()(mesh_res_id.mesh_file_index_) << 1));
	}
};