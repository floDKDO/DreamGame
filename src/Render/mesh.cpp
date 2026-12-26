#include "mesh.h"
#include "Logging/logging.h"
#include "Resource/resource_manager.h"
#include "glTF/gltf_utils.h"

#include <iostream>

const int32_t Mesh::absent_mesh_file_index = -1;

namespace
{

const GLint z_offset_cubemap_back_ = 5;  //TODO : attention, la valeur de zoffset est 5 et non 4
const GLint z_offset_cubemap_bottom_ = 3;
const GLint z_offset_cubemap_front_ = 4; //TODO : attention, la valeur de zoffset est 4 et non 5
const GLint z_offset_cubemap_left_ = 1;
const GLint z_offset_cubemap_right_ = 0;
const GLint z_offset_cubemap_top_ = 2;

}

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

	//Si le mesh ne contient pas de texture, lui assigner un pixel blanc comme texture => ne change pas sa couleur mais fait fonctionner la fonction texture() du shader
	/*if(mesh_info_.texture_res_id_ == constants::undef_res_id_)
	{
		mesh_info_.texture_res_id_ = resource::get_texture_res_id_from_tid(constants::white_pixel_texture_path_);
		if(Material* material = resource::get_material(mesh_info_.material_res_id_); material != nullptr)
		{
			material->texture_res_id_ = mesh_info_.texture_res_id_; //TODO : pas ouf
		}
	}
	create_texture();*/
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

//void Mesh::init_texture(Texture* texture) const
//{
//	create_and_bind_texture(texture);
//	set_texture_parameters(texture);
//}
//
//void Mesh::create_and_bind_texture(Texture* texture) const
//{
//	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture creation and binding code.");
//	glCreateTextures(texture->info_.target_, 1, &texture->info_.gl_id_);
//	glBindTextureUnit(texture->info_.texture_unit_, texture->info_.gl_id_);
//	glPopDebugGroup();
//}
//
//void Mesh::set_texture_storage(Texture* texture, int width, int height) const
//{
//	GLenum internal_format = gltf::get_sized_enum_from_channels(texture->original_channels_);
//	GLsizei number_of_texture_levels = texture->info_.should_have_mipmaps_ ? 1 + int(std::floor(std::log2(std::max(width, height)))) : 1;
//	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture storage code.");
//	glTextureStorage2D(texture->info_.gl_id_, number_of_texture_levels, internal_format, width, height); //ici (cas .png), il faut mettre GL_RGBA8 et non GL_RGBA car il faut mettre un "Sized Internal Format" (voir https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexStorage2D.xhtml)
//	glPopDebugGroup();
//}
//
//void Mesh::set_texture_parameters(const Texture* texture) const
//{
//	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture parameters code.");
//	glTextureParameteri(texture->info_.gl_id_, GL_TEXTURE_WRAP_S, gltf::get_gl_wrap_from_gltf(texture->sampling_params_.wrap_s_));
//	glTextureParameteri(texture->info_.gl_id_, GL_TEXTURE_WRAP_T, gltf::get_gl_wrap_from_gltf(texture->sampling_params_.wrap_t_));
//	if(texture->info_.target_ == GL_TEXTURE_CUBE_MAP) //TODO : ne pas oublier de modifier pour d'autres types de textures 3D
//	{
//		glTextureParameteri(texture->info_.gl_id_, GL_TEXTURE_WRAP_R, gltf::get_gl_wrap_from_gltf(texture->sampling_params_.wrap_r_));
//	}
//	glTextureParameteri(texture->info_.gl_id_, GL_TEXTURE_MAG_FILTER, gltf::get_gl_filter_from_gltf(texture->sampling_params_.mag_filter_));
//	glTextureParameteri(texture->info_.gl_id_, GL_TEXTURE_MIN_FILTER, gltf::get_gl_filter_from_gltf(texture->sampling_params_.min_filter_));
//	glPopDebugGroup();
//}
//
//void Mesh::set_2d_texture_content(Texture* texture, int width, int height, void* pixels) const
//{
//	if(pixels == nullptr)
//	{
//		logging::log("set_2d_texture_content(): pixels is nullptr!", logging::Severity::WARNING);
//		return; //retourner car la fonction glTextureSubImage2D() ne fonctionne pas si son dernier paramètre "pixels" vaut nullptr
//	}
//
//	GLenum format = gltf::get_base_enum_from_channels(texture->original_channels_);
//	GLint texture_level = 0; //on ne spécifie que la texture de niveau 0 et on génère automatiquement les mipmaps avec glGenerateTextureMipmap()
//	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture content code.");
//	glTextureSubImage2D(texture->info_.gl_id_, texture_level, 0, 0, width, height, format, GL_UNSIGNED_BYTE, pixels); //ici (cas .png), il faut mettre GL_RGBA et non GL_RGBA8, ce dernier n'étant pas supporté pour ce paramètre
//	glGenerateTextureMipmap(texture->info_.gl_id_);
//	glPopDebugGroup();
//}
//
//void Mesh::set_cubemap_content(Texture* texture) const
//{
//	CubemapTexture& cubemap_texture = std::get<CubemapTexture>(texture->specific_info_);
//	int width = texture->original_width_;
//	int height = texture->original_height_;
//	GLenum format = gltf::get_base_enum_from_channels(texture->original_channels_);
//	GLint texture_level = 0; //on ne spécifie que la texture de niveau 0 et on génère automatiquement les mipmaps avec glGenerateTextureMipmap()
//
//	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering cubemap content code.");
//	glTextureSubImage3D(texture->info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_back_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.back_.pixels_);
//	glTextureSubImage3D(texture->info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_bottom_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.bottom_.pixels_);
//	glTextureSubImage3D(texture->info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_front_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.front_.pixels_);
//	glTextureSubImage3D(texture->info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_left_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.left_.pixels_);
//	glTextureSubImage3D(texture->info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_right_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.right_.pixels_);
//	glTextureSubImage3D(texture->info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_top_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.top_.pixels_);
//	glGenerateTextureMipmap(texture->info_.gl_id_);
//	glPopDebugGroup();
//}
//
//void Mesh::create_texture()
//{
//	Material* material = resource::get_material(mesh_info_.material_res_id_);
//	if(material == nullptr)
//	{
//		logging::log("The material is nullptr!", logging::Severity::WARNING);
//		return;
//	}
//	if(material->texture_res_id_ == constants::undef_res_id_)
//	{
//		logging::log("The material doesn't have a texture!", logging::Severity::WARNING);
//		return;
//	}
//	std::size_t texture_res_id = material == nullptr || material->texture_res_id_ == constants::undef_res_id_ ? mesh_info_.texture_res_id_ : material->texture_res_id_; //TODO : pas ouf du tout
//	Texture* texture = resource::get_texture(texture_res_id);
//	if(texture == nullptr)
//	{
//		logging::log("The texture is nullptr!", logging::Severity::WARNING);
//		return;
//	}
//	else if(std::holds_alternative<TextTexture>(texture->specific_info_) && (texture->original_width_ == 0 && texture->original_height_ == 0))
//	{ 
//		if(TextTexture& text_texture = std::get<TextTexture>(texture->specific_info_); text_texture.pixels_ == nullptr)
//		{
//			init_texture(texture);
//			return;
//		}
//	}
//
//	init_texture(texture);
//
//	int width = texture->original_width_;
//	int height = texture->original_height_;
//	set_texture_storage(texture, width, height);
//
//	if(std::holds_alternative<ImageTexture>(texture->specific_info_))
//	{
//		ImageTexture& image_texture = std::get<ImageTexture>(texture->specific_info_);
//		unsigned char* pixels = image_texture.pixels_;
//		if(pixels == nullptr) //TODO : cas qui arrive pour le FBO
//		{
//			//std::cout << "IMAGE VIDE ! " << vao_gl_id_ << ", " << vbo_gl_id_ << ", " << ebo_gl_id_ << std::endl;
//		}
//		set_2d_texture_content(texture, width, height, pixels);
//	}
//	else if(std::holds_alternative<TextTexture>(texture->specific_info_))
//	{
//		const TextTexture& text_texture = std::get<TextTexture>(texture->specific_info_);
//		unsigned char* pixels = static_cast<unsigned char*>(text_texture.pixels_);
//		set_2d_texture_content(texture, width, height, pixels);
//	}
//	else if(std::holds_alternative<CubemapTexture>(texture->specific_info_))
//	{
//		set_cubemap_content(texture);
//	}
//}
//
//void Mesh::edit_text_texture(int new_width, int new_height, void* new_pixels) const
//{
//	Material* material = resource::get_material(mesh_info_.material_res_id_);
//	if(material == nullptr)
//	{
//		logging::log("The material is nullptr!", logging::Severity::WARNING);
//		return;
//	}
//	if(material->texture_res_id_ == constants::undef_res_id_)
//	{
//		logging::log("The material doesn't have a texture!", logging::Severity::WARNING);
//		return;
//	}
//	std::size_t texture_res_id = material == nullptr || material->texture_res_id_ == constants::undef_res_id_ ? mesh_info_.texture_res_id_ : material->texture_res_id_; //TODO : pas ouf du tout
//	Texture* texture = resource::get_texture(texture_res_id);
//	//Texture* texture = resource::get_texture(mesh_info_.texture_res_id_); //le mesh d'un Text ne contient qu'une seule texture
//	TextTexture& texture_text = std::get<TextTexture>(texture->specific_info_);
//
//	int old_width, old_height;
//	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture level parameters code.");
//	glGetTextureLevelParameteriv(texture->info_.gl_id_, 0, GL_TEXTURE_WIDTH, &old_width);
//	glGetTextureLevelParameteriv(texture->info_.gl_id_, 0, GL_TEXTURE_HEIGHT, &old_height);
//	glPopDebugGroup();
//
//	if(new_width != old_width || new_height != old_height)
//	{
//		texture->original_width_ = new_width;
//		texture->original_height_ = new_height;
//
//		glDeleteTextures(1, &texture->info_.gl_id_);
//		init_texture(texture);
//		set_texture_storage(texture, new_width, new_height);
//	}
//
//	texture_text.pixels_ = new_pixels;
//	set_2d_texture_content(texture, new_width, new_height, new_pixels);
//}
//
//int Mesh::get_original_texture_width() const
//{
//	Material* material = resource::get_material(mesh_info_.material_res_id_);
//	if(material == nullptr)
//	{
//		logging::log("The material is nullptr!", logging::Severity::WARNING);
//		return 0;
//	}
//	if(material->texture_res_id_ == constants::undef_res_id_)
//	{
//		logging::log("The material doesn't have a texture!", logging::Severity::WARNING);
//		return 0;
//	}
//	std::size_t texture_res_id = material == nullptr || material->texture_res_id_ == constants::undef_res_id_ ? mesh_info_.texture_res_id_ : material->texture_res_id_; //TODO : pas ouf du tout
//	return resource::get_texture(texture_res_id)->original_width_;
//
//	//return resource::get_texture(mesh_info_.texture_res_id_)->original_width_; //le mesh d'une Image ne contient qu'une seule texture
//}
//
//int Mesh::get_original_texture_height() const
//{
//	Material* material = resource::get_material(mesh_info_.material_res_id_);
//	if(material == nullptr)
//	{
//		logging::log("The material is nullptr!", logging::Severity::WARNING);
//		return 0;
//	}
//	if(material->texture_res_id_ == constants::undef_res_id_)
//	{
//		logging::log("The material doesn't have a texture!", logging::Severity::WARNING);
//		return 0;
//	}
//	std::size_t texture_res_id = material == nullptr || material->texture_res_id_ == constants::undef_res_id_ ? mesh_info_.texture_res_id_ : material->texture_res_id_; //TODO : pas ouf du tout
//	return resource::get_texture(texture_res_id)->original_height_;
//
//	//return resource::get_texture(mesh_info_.texture_res_id_)->original_height_; //le mesh d'une Image ne contient qu'une seule texture
//}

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
	//return mesh_info_.texture_res_id_;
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