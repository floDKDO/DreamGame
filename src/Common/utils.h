#pragma once

#include "Render/vertices.h"
#include "Common/transform.h"

#include <GL/glew.h>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <SDL3/SDL_pixels.h>
#include <string>
#include <string_view>

namespace utils
{

//TODO : il existe glm::mix à la place de lerp
template <typename Arithmetic1, typename Arithmetic2, typename Arithmetic3>
float lerp(Arithmetic1 a, Arithmetic2 b, Arithmetic3 t) //TODO : à terme, remplacer par la fonction std::lerp de C++20
{
	float a_f = static_cast<float>(a);
	float b_f = static_cast<float>(b);
	float t_f = static_cast<float>(t);

	return a_f + t_f * (b_f - a_f);
}

glm::mat4 get_2d_model_matrix(Transform2D transform_2d);
glm::mat4 get_model_matrix(Transform transform, glm::mat4 parent_matrix = glm::mat4(1.0f));
SDL_Color get_sdl_color_from_vec4(glm::vec4 color);
unsigned char* checked_stbi_load(std::string_view path, int& width, int& height, int& channels);
unsigned char* checked_stbi_load(std::string_view path);
unsigned char* checked_stbi_load_from_memory(const unsigned char* buffer, std::size_t size, int& width, int& height, int& channels);
unsigned char* checked_stbi_load_from_memory(const unsigned char* buffer, std::size_t size);
std::string get_extension_from_cubemap_directory(std::string_view directory_path);
std::vector<std::string> get_files_from_directory(std::string_view directory_path);
std::string get_string_from_bool(bool b);
std::string get_string_from_unsigned_char_ptr(const unsigned char* ptr);
std::string get_filename_from_path(std::string_view path);
std::string get_string_from_file(std::string_view path);
glm::vec3 get_camera_forward(glm::mat4 view_matrix);
glm::vec3 get_camera_right(glm::mat4 view_matrix);
GLfloat ieee754_to_float(uint64_t ieee754_number);
glm::vec3 get_translation_from_model_matrix(glm::mat4 model_matrix);
glm::vec3 get_scale_from_model_matrix(glm::mat4 model_matrix);
glm::quat get_rotation_from_model_matrix(glm::mat4 model_matrix);
std::string base64_decode(const void* data, const std::size_t len);
int get_viewport_width();
int get_viewport_height();
std::vector<GLushort> get_screen_ebo_values();
Vertices get_screen_vertices(glm::vec4 color = glm::vec4(1.0f));
std::vector<GLushort> get_2d_ebo_values();
Vertices get_2d_vertices(glm::vec4 color = glm::vec4(1.0f));
std::vector<GLushort> get_3d_ebo_values();
Vertices get_3d_vertices();

}