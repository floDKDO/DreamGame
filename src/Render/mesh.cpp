#include "mesh.h"
#include "Logging/logging.h"
#include "Resource/resource_manager.h"

#include <iostream>

const int32_t Mesh::absent_mesh_file_index = -1;

Mesh::Mesh(const Id& mesh_id, const Info& mesh_info)
	: mesh_id_(mesh_id), mesh_info_(mesh_info), ebo_gl_id_(0), vbo_gl_id_(0), vao_gl_id_(0)
{
	if(mesh_info_.material_res_id_ == constants::undef_res_id_)
	{
		mesh_info_.material_res_id_ = resource::get_material_res_id_from_tid(constants::default_material_name_);
	}
	load_mesh();
}

Mesh::Mesh(Mesh&& mesh)
	: mesh_id_(mesh.mesh_id_), mesh_info_(mesh.mesh_info_), ebo_gl_id_(mesh.ebo_gl_id_), vbo_gl_id_(mesh.vbo_gl_id_), vao_gl_id_(mesh.vao_gl_id_)
{
	mesh.ebo_gl_id_ = 0; //glDeleteBuffers silently ignores 0's and names that do not correspond to existing buffer objects.
	mesh.vbo_gl_id_ = 0; //idem
	mesh.vao_gl_id_ = 0; //idem
}

Mesh& Mesh::operator=(Mesh&& mesh)
{
	if(this == &mesh)
	{
		return *this;
	}

	destroy_all_buffers();

	mesh_id_ = mesh.mesh_id_;
	mesh_info_ = mesh.mesh_info_;
	ebo_gl_id_ = mesh.ebo_gl_id_;
	vbo_gl_id_ = mesh.vbo_gl_id_;
	vao_gl_id_ = mesh.vao_gl_id_;

	mesh.ebo_gl_id_ = 0; //glDeleteBuffers silently ignores 0's and names that do not correspond to existing buffer objects.
	mesh.vbo_gl_id_ = 0; //idem
	mesh.vao_gl_id_ = 0; //idem
	return *this;
}

Mesh::~Mesh()
{
	destroy_all_buffers();
}

void Mesh::load_mesh()
{
	create_ebo();
	create_vbo();
	create_vao();
}

void Mesh::load_vertex_attribute(GLuint vbo_binding_index, attribute::Name attribute_name)
{
	attribute::Info attribute_info = Vertex::get_attribute_info(attribute_name);

	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering VAO's attribute code.");
	glEnableVertexArrayAttrib(vao_gl_id_, attribute_info.index_);
	glVertexArrayAttribFormat(vao_gl_id_, attribute_info.index_, attribute_info.component_count_, GL_FLOAT, attribute_info.normalized_, GLuint(attribute_info.offset_)); //offset contient la taille en octet de la distance entre le début de Vertex et l'attribut. Exemple : texcoord est après deux vec3 de taille 12 octets, son offset est donc de 12 + 12 = 24 octets
	glVertexArrayAttribBinding(vao_gl_id_, attribute_info.index_, vbo_binding_index);
	glPopDebugGroup();
}

void Mesh::create_ebo()
{
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering EBO creation and storage code.");
	glCreateBuffers(1, &ebo_gl_id_);
	glNamedBufferStorage(ebo_gl_id_, mesh_info_.ebo_values_.size() * sizeof(GLushort), mesh_info_.ebo_values_.data(), GL_DYNAMIC_STORAGE_BIT); //TODO : voir pour le dernier argument
	glPopDebugGroup();
}

void Mesh::create_vbo()
{
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering VBO creation and storage code.");
	glCreateBuffers(1, &vbo_gl_id_);
	glNamedBufferStorage(vbo_gl_id_, mesh_info_.vertices_.get_vertices_number() * sizeof(Vertex), mesh_info_.vertices_.get_vertices_data(), GL_DYNAMIC_STORAGE_BIT); //TODO : voir pour le dernier argument
	glPopDebugGroup();
}

void Mesh::create_vao()
{
	const GLuint vbo_binding_index = 0;

	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering VAO creation, binding and content code.");
	glCreateVertexArrays(1, &vao_gl_id_);
	glBindVertexArray(vao_gl_id_);
	glVertexArrayVertexBuffer(vao_gl_id_, vbo_binding_index, vbo_gl_id_, 0, GLsizei(sizeof(Vertex)));
	glVertexArrayElementBuffer(vao_gl_id_, ebo_gl_id_);
	glPopDebugGroup();

	if(mesh_info_.vertices_.has_position_attribute())
	{
		load_vertex_attribute(vbo_binding_index, attribute::Name::POSITION);
	}

	if(mesh_info_.vertices_.has_normal_attribute())
	{
		load_vertex_attribute(vbo_binding_index, attribute::Name::NORMAL);
	}

	if(mesh_info_.vertices_.has_texcoord_attribute())
	{
		load_vertex_attribute(vbo_binding_index, attribute::Name::TEXCOORD);
	}

	if(mesh_info_.vertices_.has_color_attribute())
	{
		load_vertex_attribute(vbo_binding_index, attribute::Name::COLOR);
	}
}

void Mesh::destroy_all_buffers()
{
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering EBO, VBO and VAO deletion code.");
	glDeleteBuffers(1, &ebo_gl_id_);
	glDeleteBuffers(1, &vbo_gl_id_);
	glDeleteVertexArrays(1, &vao_gl_id_); //Attention : si j'utilise glDeleteBuffers() pour le vao, je vais avoir des problèmes !
	glPopDebugGroup();

	ebo_gl_id_ = 0;
	vbo_gl_id_ = 0;
	vao_gl_id_ = 0;
}

std::size_t Mesh::get_material_res_id() const
{
	return mesh_info_.material_res_id_;
}

std::size_t Mesh::get_texture_res_id() const
{
	Material* material = resource::get_material(mesh_info_.material_res_id_);
	if(material == nullptr)
	{
		logging::log("The material is nullptr!", logging::Severity::WARNING);
		return constants::undef_res_id_;
	}
	std::size_t texture_res_id = material->texture_res_id_;
	return texture_res_id;
}

bool Mesh::has_transparent_material() const
{
	Material* material = resource::get_material(mesh_info_.material_res_id_);
	if(material == nullptr)
	{
		return false;
	}
	return material->alpha_mode_ == "BLEND";
}

void Mesh::set_base_base_color_factor(glm::vec4 new_base_color_factor)
{
	if(Material* material = resource::get_material(mesh_info_.material_res_id_); material != nullptr)
	{
		material->base_color_factor_ = new_base_color_factor;
	}
}

void Mesh::render(GLenum mode) const
{
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering binding VAO and drawing code.");
	glBindVertexArray(vao_gl_id_);
	glPolygonMode(GL_FRONT_AND_BACK, mode);
	glDrawElements(mesh_info_.render_mode_, GLsizei(mesh_info_.ebo_values_.size()), GL_UNSIGNED_SHORT, 0);
	//glBindVertexArray(0); //= unbind, commenté car provoque des erreurs
	glPopDebugGroup();
}