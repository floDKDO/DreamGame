#pragma once

#include "Common/texture.h"

#include <GL/glew.h>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <string>
#include <vector>

namespace gltf
{

inline constexpr std::string_view position_primitive_attribute_str_ = "POSITION";
inline constexpr std::string_view normal_primitive_attribute_str_ = "NORMAL";
inline constexpr std::string_view color_primitive_attribute_str_ = "COLOR_";
inline constexpr std::string_view texcoord_primitive_attribute_str_ = "TEXCOORD_";

glm::mat4 get_mat4_from_1d_matrix(const double m[16]);
void print_1d_matrix(const double m[16]);
std::string get_target_str(int32_t target);
std::string get_type_str(int32_t type);
std::string get_component_type_str(int32_t component_type);
std::size_t get_component_type_size(int32_t component_type);
std::string get_filter_str(int32_t filter);
Filter get_filter_from_gltf(int32_t filter);
GLint get_gl_filter_from_gltf(Filter texture_filter);
std::string get_wrap_str(int32_t wrap);
WrapMode get_wrap_from_gltf(int32_t wrap);
GLint get_gl_wrap_from_gltf(WrapMode texture_wrap);
GLenum get_sized_enum_from_channels(int channels);
GLenum get_base_enum_from_channels(int channels);
std::vector<glm::vec4> vec3_to_vec4_colors(std::vector<glm::vec3> vector);

}