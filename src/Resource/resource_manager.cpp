#include "resource_manager.h"
#include "resources.h"
#include "Common/utils.h"
#include "Logging/logging.h"
#include "glTF/gltf_loader.h"

#include <iostream>

namespace resource
{

Resources<std::string, ShaderProgram> shader_programs_;
Resources<Mesh::Id, Mesh> meshes_;
Resources<Mesh::Id, Mesh> aabb_meshes_;
Resources<sdl::Font::Id, sdl::Font> fonts_;
Resources<std::string, GLTexture> gl_textures_; //si la texture possède un path, sa clef est le path. Si la texture est au format embedded glTF, toujours l'insérer (cas peu commun et pas vraiment possible d'identifier de manière unique ce type de texture sans lire tout leur contenu)
Resources<std::string, al::Buffer> al_buffers_;
Resources<std::size_t, al::Source> al_sources_; //template specialization (voir "resources.h")
Resources<std::size_t, ModelInstance> model_instances_; //instances de modèles glTF, chacun avec sa propre transformation. Template specialization (voir "resources.h")
Resources<std::string, gltf::Model> models_; //modèles glTF (rempli par la méthode load_gltf_file() de gltf_loader.cpp)
Resources<std::string, Material> materials_;
std::size_t cubemap_mesh_res_id_ = constants::undef_res_id_; //une seule cubemap (ici skybox) peut être active à la fois

//Ces méthodes sont placées là (donc pas dans le header) car elles sont utilisées uniquement dans ce fichier .cpp
ShaderProgram* get_shader(std::size_t res_id);
ShaderProgram* get_shader(std::string_view name);
std::size_t get_res_id_from_font_id(sdl::Font::Id font_id);


void destroy_all_resources()
{
	for(auto& [name, texture] : gl_textures_.get_all_resources())
	{
		texture.destroy_image_texture(); //appel à stbi_image_free()
	}

	al_sources_.clear();
	al_buffers_.clear();
	shader_programs_.clear();
	materials_.clear();
	model_instances_.clear();
	models_.clear();
	meshes_.clear();
	aabb_meshes_.clear();
	fonts_.clear();
	gl_textures_.clear();
}

std::size_t get_cubemap_mesh_res_id()
{
	return cubemap_mesh_res_id_;
}

std::size_t add_gl_texture(Texture&& texture)
{
	std::string texture_key;
	if(std::holds_alternative<ImageTexture>(texture.specific_info_))
	{
		ImageTexture& image_texture = std::get<ImageTexture>(texture.specific_info_);
		if(!image_texture.path_.empty())
		{
			texture_key = image_texture.path_;
		}
		else
		{
			//Comme les images "embedded glTF" n'ont pas de path, la clef étant "", elle ne serait pas unique pour plusieurs images sans path
			//Pour assurer que chacune de ces images aient un path fictif unique, je lui ajoute la valeur du compteur global (incrémenté à chaque ajout) => le path n'étant pas consulté donc la valeur de cette clef n'a aucune importance
			//De toute façon, pour ce type d'image, aucune vérification n'est effectuée : elles sont ajoutées dans tous les cas dans gl_textures_
			texture_key = "Empty path " + std::to_string(GlobalResId::get());
		}
	}
	else if(std::holds_alternative<TextTexture>(texture.specific_info_))
	{
		//Idem ici pour les textures de type "text"
		texture_key = "Text " + std::to_string(GlobalResId::get());
	}
	else if(std::holds_alternative<CubemapTexture>(texture.specific_info_))
	{
		texture_key = "Cubemap " + std::to_string(GlobalResId::get());
	}
	else
	{
		texture_key = "Texture " + std::to_string(GlobalResId::get());
	}
	return gl_textures_.insert_resource(texture_key, GLTexture(std::move(texture)));
}

GLTexture* get_gl_texture(std::size_t res_id)
{
	return gl_textures_.get_resource(res_id);
}

GLTexture* get_gl_texture(std::string_view tid)
{
	return gl_textures_.get_resource(std::string(tid));
}

std::size_t get_gl_texture_res_id_from_tid(std::string_view tid)
{
	return gl_textures_.get_res_id_from_tid(std::string(tid));
}

std::size_t add_al_buffer(std::string_view path)
{
	return al_buffers_.insert_resource(std::string(path), al::Buffer(path));
}

al::Buffer* get_al_buffer(std::size_t res_id)
{
	return al_buffers_.get_resource(res_id);
}

std::size_t add_al_source(std::string_view path, bool loop)
{
	return add_al_source(path, glm::vec3(0.0f), loop);
}

std::size_t add_al_source(std::string_view path, glm::vec3 position, bool loop)
{
	std::size_t buffer_al_id = add_al_buffer(path);
	return al_sources_.insert_resource(al::Source(buffer_al_id, position, loop));
}

al::Source* get_al_source(std::size_t res_id)
{
	return al_sources_.get_resource(res_id);
}

std::size_t add_mesh_2d_text(std::string_view text, const sdl::Surface& surface, glm::vec4 color)
{
	int width = text.empty() ? 0 : surface.get_width();
	int height = text.empty() ? 0 : surface.get_height();
	Texture texture{TextureType::TEXTURE_2D, TextureKind::COLOR, TextureInfo{width, height, 4, false}, SamplingParams{}, text.empty() ? TextTexture{} : TextTexture{surface.get_pixels()}};
	std::size_t material_res_id = add_material(Material{"Material Text " + std::to_string(GlobalResId::get()), "OPAQUE", glm::vec4(1.0f), add_gl_texture(std::move(texture))});
	return add_mesh(text, Mesh::Info{utils::get_2d_ebo_values(), utils::get_2d_vertices(color), material_res_id, GL_TRIANGLES});
}

std::size_t add_mesh_2d_image(std::string_view path)
{
	ImageTexture image_texture{std::string(path)};
	TextureInfo texture_info;
	image_texture.pixels_ = utils::checked_stbi_load(image_texture.path_, texture_info.original_width_, texture_info.original_height_, texture_info.original_channels_);
	Texture texture;
	texture.specific_info_ = image_texture;
	texture.info_ = texture_info;
	std::size_t material_res_id = add_material(Material{"Material Image " + std::to_string(GlobalResId::get()), "OPAQUE", glm::vec4(1.0f), add_gl_texture(std::move(texture))});
	return add_mesh(path, Mesh::Info{utils::get_2d_ebo_values(), utils::get_2d_vertices(), material_res_id, GL_TRIANGLES});
}

std::size_t add_mesh_cubemap(std::string_view directory_path)
{
	SamplingParams sampling_params;
	sampling_params.wrap_s_ = WrapMode::CLAMP_TO_EDGE;
	sampling_params.wrap_t_ = WrapMode::CLAMP_TO_EDGE;
	sampling_params.wrap_r_ = WrapMode::CLAMP_TO_EDGE;

	std::string file_extension = utils::get_extension_from_cubemap_directory(directory_path);
	std::string directory_separator = directory_path[directory_path.size() - 1] == '/' ? "" : "/";
	std::string directory_path_str = std::string(directory_path) + directory_separator;
	int width, height, channels;

	std::string path_back = directory_path_str + "back" + file_extension;
	unsigned char* pixels_back = utils::checked_stbi_load(path_back, width, height, channels);
	ImageTexture image_texture_back{path_back, pixels_back};

	std::string path_bottom = directory_path_str + "bottom" + file_extension;
	ImageTexture image_texture_bottom{path_bottom, utils::checked_stbi_load(path_bottom)};

	std::string path_front = directory_path_str + "front" + file_extension;
	ImageTexture image_texture_front{path_front, utils::checked_stbi_load(path_front)};

	std::string path_left = directory_path_str + "left" + file_extension;
	ImageTexture image_texture_left{path_left, utils::checked_stbi_load(path_left)};

	std::string path_right = directory_path_str + "right" + file_extension;
	ImageTexture image_texture_right{path_right, utils::checked_stbi_load(path_right)};

	std::string path_top = directory_path_str + "top" + file_extension;
	ImageTexture image_texture_top{path_top, utils::checked_stbi_load(path_top)};

	CubemapTexture cubemap_texture;
	cubemap_texture.back_ = image_texture_back;
	cubemap_texture.bottom_ = image_texture_bottom;
	cubemap_texture.front_ = image_texture_front;
	cubemap_texture.left_ = image_texture_left;
	cubemap_texture.right_ = image_texture_right;
	cubemap_texture.top_ = image_texture_top;

	Texture texture{TextureType::TEXTURE_CUBE_MAP, TextureKind::COLOR, TextureInfo{width, height, channels, true}, sampling_params, cubemap_texture};
	std::size_t material_res_id = add_material(Material{"Material Cubemap " + std::to_string(GlobalResId::get()), "OPAQUE", glm::vec4(1.0f), add_gl_texture(std::move(texture))});

	cubemap_mesh_res_id_ = add_mesh(directory_path, Mesh::Info{utils::get_3d_ebo_values(), utils::get_3d_vertices(), material_res_id, GL_TRIANGLES});
	return cubemap_mesh_res_id_;
}

std::size_t add_mesh_color_buffer_fbo(int width, int height)
{
	Texture texture_color_buffer{TextureType::TEXTURE_2D, TextureKind::COLOR, TextureInfo{width, height}, SamplingParams{}};
	std::size_t material_color_buffer_res_id = add_material(Material{"Material FBO " + std::to_string(GlobalResId::get()), "OPAQUE", glm::vec4(1.0f), add_gl_texture(std::move(texture_color_buffer))});
	return add_mesh(Mesh::Info{utils::get_screen_ebo_values(), utils::get_screen_vertices(), material_color_buffer_res_id});
}

Mesh* get_mesh(std::size_t res_id)
{
	return meshes_.get_resource(res_id);
}

std::size_t add_mesh(std::string_view file_name, Mesh::Info mesh_info, int32_t mesh_index)
{
	Mesh::Id mesh_id{std::string(file_name), mesh_index};
	return meshes_.insert_resource(mesh_id, Mesh(mesh_id, mesh_info));
}

std::size_t add_mesh(Mesh::Info mesh_info, int32_t mesh_index)
{
	Mesh::Id mesh_id{std::string("Empty path " + std::to_string(GlobalResId::get())), mesh_index};
	return meshes_.insert_resource(mesh_id, Mesh(mesh_id, mesh_info));
}

std::size_t add_aabb_mesh(std::string_view file_name, Mesh::Info mesh_info, int32_t mesh_index)
{
	Mesh::Id mesh_id{std::string(file_name), mesh_index};
	return aabb_meshes_.insert_resource(mesh_id, Mesh(mesh_id, mesh_info));
}

Mesh* get_aabb_mesh(std::size_t res_id)
{
	return aabb_meshes_.get_resource(res_id);
}

std::size_t add_model_instance(ModelInstance::Info model_instance_info)
{
	std::size_t model_res_id = models_.insert_resource(model_instance_info.path_, gltf::load_gltf_file(model_instance_info.path_));
	return model_instances_.insert_resource(ModelInstance(model_res_id, model_instance_info));
}

gltf::Model* get_model(std::size_t res_id)
{
	return models_.get_resource(res_id);
}

ModelInstance* get_model_instance(std::size_t res_id)
{
	return model_instances_.get_resource(res_id);
}

std::unordered_map<std::size_t, ModelInstance>& get_all_model_instances()
{
	return model_instances_.get_all_resources();
}

std::size_t add_material(Material&& material)
{
	return materials_.insert_resource(material.name_, std::move(material));
}

Material* get_material(std::size_t res_id)
{
	return materials_.get_resource(res_id);
}

std::size_t get_material_res_id_from_tid(std::string_view tid)
{
	return materials_.get_res_id_from_tid(std::string(tid));
}

std::size_t add_shader(std::string_view name, std::vector<std::string> shader_paths)
{
	return shader_programs_.insert_resource(std::string(name), ShaderProgram(name, shader_paths));
}

ShaderProgram* bind_shader(std::size_t res_id)
{
	ShaderProgram* shader_program = get_shader(res_id);
	shader_program->use();
	return shader_program;
}

ShaderProgram* bind_shader(std::string_view name)
{
	ShaderProgram* shader_program = get_shader(name);
	shader_program->use();
	return shader_program;
}

ShaderProgram* get_shader(std::size_t res_id)
{
	return shader_programs_.get_resource(res_id);
}

ShaderProgram* get_shader(std::string_view name)
{
	std::string name_str = std::string(name);
	if(shader_programs_.get_all_resources().count(name_str))
	{
		return &shader_programs_.get_all_resources().at(name_str);
	}
	else
	{
		logging::log("get_shader() returned nullptr!", logging::Severity::WARNING);
		return nullptr;
	}
}

//TODO : inutilisée
ShaderProgram* get_currently_bound_shader()
{
	GLint shader_program_gl_id = 0;
	glGetIntegerv(GL_CURRENT_PROGRAM, &shader_program_gl_id);

	for(auto& [shader_program_name, shader_program] : shader_programs_.get_all_resources())
	{
		if(shader_program.get_shader_program_gl_id() == GLuint(shader_program_gl_id))
		{
			return &shader_program;
		}
	}
	logging::log("get_currently_bound_shader() returned nullptr!", logging::Severity::WARNING);
	return nullptr;
}

std::size_t get_res_id_from_font_id(sdl::Font::Id font_id)
{
	for(auto& [res_id, res_font_id] : fonts_.get_all_ids())
	{
		if(res_font_id == font_id)
		{
			return res_id;
		}
	}
	return constants::undef_res_id_;
}

std::size_t add_font(std::string_view font_path, float font_size)
{
	for(auto& [res_font_id, res_font] : fonts_.get_all_resources())
	{
		if(font_path == res_font_id.font_path_)
		{
			sdl::Font::Id font_id{res_font_id.font_path_, font_size};
			if(font_size != res_font_id.font_size_)
			{
				return fonts_.insert_resource(font_id, sdl::Font(res_font.copy(), font_size));
			}
			else
			{
				return get_res_id_from_font_id(font_id);
			}
		}
	}
	sdl::Font::Id font_id{std::string(font_path), font_size};
	return fonts_.insert_resource(font_id, sdl::Font(font_path, font_size));
}

sdl::Font* get_font(std::size_t res_id)
{
	return fonts_.get_resource(res_id);
}

}