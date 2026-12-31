#pragma once

#include "OpenAL/source.h"
#include "OpenAL/buffer.h"
#include "OpenGL/gl_texture.h"
#include "OpenGL/shader_program.h"
#include "Render/model_instance.h"
#include "Render/mesh.h"
#include "Render/material.h"
#include "Common/texture.h"
#include "RAII_SDL3/font.h"
#include "RAII_SDL3/surface.h"
#include "glTF/model.h"

#include <string_view>
#include <unordered_map>

namespace resource
{

void destroy_all_resources();

std::size_t get_cubemap_mesh_res_id();

std::size_t add_gl_texture(Texture&& texture);
GLTexture* get_gl_texture(std::size_t res_id);
GLTexture* get_gl_texture(std::string_view tid);
std::size_t get_gl_texture_res_id_from_tid(std::string_view tid);

std::size_t add_al_buffer(std::string_view path);
al::Buffer* get_al_buffer(std::size_t res_id);

std::size_t add_al_source(std::string_view path, bool loop = false);
std::size_t add_al_source(std::string_view path, glm::vec3 position, bool loop = false);
al::Source* get_al_source(std::size_t res_id);

std::size_t add_mesh(std::string_view file_name, Mesh::Info mesh_info, int32_t mesh_index = Mesh::absent_mesh_file_index);
std::size_t add_mesh(Mesh::Info mesh_info, int32_t mesh_index = Mesh::absent_mesh_file_index);
std::size_t add_mesh_2d_text(std::string_view text, const sdl::Surface& surface, glm::vec4 color = glm::vec4(1.0f));
std::size_t add_mesh_2d_image(std::string_view path);
std::size_t add_mesh_cubemap(std::string_view directory_path);
std::size_t add_mesh_color_buffer_fbo(int width, int height);
Mesh* get_mesh(std::size_t res_id);

std::size_t add_aabb_mesh(std::string_view file_name, Mesh::Info aabb_mesh_info, int32_t mesh_index);
Mesh* get_aabb_mesh(std::size_t res_id);

std::size_t add_model_instance(ModelInstance::Info model_instance_info);
ModelInstance* get_model_instance(std::size_t res_id);
std::unordered_map<std::size_t, ModelInstance>& get_all_model_instances();

gltf::Model* get_model(std::size_t res_id); //ne retourne pas de const car la classe Player a besoin de modifier le modèle du joueur

std::size_t add_material(Material&& material);
Material* get_material(std::size_t res_id);
std::size_t get_material_res_id_from_tid(std::string_view tid);

std::size_t add_shader(std::string_view name, std::vector<std::string> shader_paths);
ShaderProgram* bind_shader(std::size_t res_id); //ne retourne pas de const car les méthodes d'ajout et de modification de variables uniformes ne sont pas const
ShaderProgram* bind_shader(std::string_view name); //ne retourne pas de const car les méthodes d'ajout et de modification de variables uniformes ne sont pas const
ShaderProgram* get_currently_bound_shader();

std::size_t add_font(std::string_view font_path, float font_size = 24.0f);
sdl::Font* get_font(std::size_t res_id);

}