#include "gltf_utils.h"
#include "Logging/logging.h"

#include <tinygltf/tiny_gltf_v3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

namespace gltf
{

glm::mat4 get_mat4_from_1d_matrix(const double m[16])
{
	glm::mat4 matrix_mat4(1.0f);
	for(glm::length_t i = 0; i < 4 * 4; i += 4)
	{
		for(glm::length_t j = 0; j < 4; ++j)
		{
			matrix_mat4[i / 4][j] = float(m[i + j]);
		}
	}
	return matrix_mat4;
}

void print_1d_matrix(const double m[16])
{
	for(glm::length_t i = 0; i < 4; ++i)
	{
		for(glm::length_t j = 0; j < 4 * 4; j += 4)
		{
			std::cout << m[i + j] << ", \t";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

std::string get_target_str(int32_t target)
{
	std::string target_str;
	switch(target)
	{
		case GL_ARRAY_BUFFER:
			target_str = "GL_ARRAY_BUFFER";
			break;

		case GL_ELEMENT_ARRAY_BUFFER:
			target_str = "GL_ELEMENT_ARRAY_BUFFER";
			break;

		default:
			target_str = "****ERROR****: Unknown target!";
			logging::log("In get_target_str(), the requested target '" + std::to_string(target) + "' does not exist!", logging::Severity::WARNING);
			break;
	}
	return target_str;
}

std::string get_type_str(int32_t type)
{
	std::string type_str;
	switch(type)
	{
		case TG3_TYPE_SCALAR:
			type_str = "SCALAR";
			break;

		case TG3_TYPE_VEC2:
			type_str = "VEC2";
			break;

		case TG3_TYPE_VEC3:
			type_str = "VEC3";
			break;

		case TG3_TYPE_VEC4:
			type_str = "VEC4";
			break;

		case TG3_TYPE_MAT2:
			type_str = "MAT2";
			break;

		case TG3_TYPE_MAT3:
			type_str = "MAT3";
			break;

		case TG3_TYPE_MAT4:
			type_str = "MAT4";
			break;

		default:
			type_str = "****ERROR****: Unknown type!";
			logging::log("In get_type_str(), the requested type does not exist!", logging::Severity::WARNING);
			break;
	}
	return type_str;
}

std::string get_component_type_str(int32_t component_type)
{
	std::string component_type_str;
	switch(component_type)
	{
		case GL_BYTE:
			component_type_str = "GL_BYTE";
			break;

		case GL_UNSIGNED_BYTE:
			component_type_str = "GL_UNSIGNED_BYTE";
			break;

		case GL_SHORT:
			component_type_str = "GL_SHORT";
			break;

		case GL_UNSIGNED_SHORT:
			component_type_str = "GL_UNSIGNED_SHORT";
			break;

		case GL_UNSIGNED_INT:
			component_type_str = "GL_UNSIGNED_INT";
			break;

		case GL_FLOAT:
			component_type_str = "GL_FLOAT";
			break;

		default:
			component_type_str = "****ERROR****: Unknown component type!\n";
			logging::log("In get_component_type_str(), the requested component type does not exist!", logging::Severity::WARNING);
			break;
	}
	return component_type_str;
}

std::size_t get_component_type_size(int32_t component_type)
{
	std::size_t component_type_size;
	switch(component_type)
	{
		case GL_BYTE:
			component_type_size = sizeof(GLbyte);
			break;

		case GL_UNSIGNED_BYTE:
			component_type_size = sizeof(GLubyte);
			break;

		case GL_SHORT:
			component_type_size = sizeof(GLshort);
			break;

		case GL_UNSIGNED_SHORT:
			component_type_size = sizeof(GLushort);
			break;

		case GL_UNSIGNED_INT:
			component_type_size = sizeof(GLuint);
			break;

		case GL_FLOAT:
			component_type_size = sizeof(GLfloat);
			break;

		default:
			component_type_size = 0ULL;
			logging::log("In get_component_type_size(), the requested component type does not exist!", logging::Severity::WARNING);
			break;
	}
	return component_type_size;
}

std::string get_filter_str(int32_t filter)
{
	std::string filter_str;
	switch(filter)
	{
		case GL_NEAREST:
			filter_str = "GL_NEAREST";
			break;

		case GL_LINEAR:
			filter_str = "GL_LINEAR";
			break;

		case GL_NEAREST_MIPMAP_NEAREST:
			filter_str = "GL_NEAREST_MIPMAP_NEAREST";
			break;

		case GL_LINEAR_MIPMAP_NEAREST:
			filter_str = "GL_LINEAR_MIPMAP_NEAREST";
			break;

		case GL_NEAREST_MIPMAP_LINEAR:
			filter_str = "GL_NEAREST_MIPMAP_LINEAR";
			break;

		case GL_LINEAR_MIPMAP_LINEAR:
			filter_str = "GL_LINEAR_MIPMAP_LINEAR";
			break;

		default:
			filter_str = "****ERROR****: Unknown filter!";
			logging::log("In get_filter_str(), the requested filter does not exist!", logging::Severity::WARNING);
			break;
	}
	return filter_str;
}

Filter get_filter_from_gltf(int32_t filter)
{
	Filter texture_filter;
	switch(filter)
	{
		case GL_NEAREST:
			texture_filter = Filter::NEAREST;
			break;

		case GL_LINEAR:
			texture_filter = Filter::LINEAR;
			break;

		case GL_NEAREST_MIPMAP_NEAREST:
			texture_filter = Filter::NEAREST_MIPMAP_NEAREST;
			break;

		case GL_LINEAR_MIPMAP_NEAREST:
			texture_filter = Filter::LINEAR_MIPMAP_NEAREST;
			break;

		case GL_NEAREST_MIPMAP_LINEAR:
			texture_filter = Filter::NEAREST_MIPMAP_LINEAR;
			break;

		case GL_LINEAR_MIPMAP_LINEAR:
			texture_filter = Filter::LINEAR_MIPMAP_LINEAR;
			break;

		default:
			texture_filter = Filter::LINEAR; //valeur par défaut
			logging::log("In get_filter_from_gltf(), the requested filter does not exist!", logging::Severity::WARNING);
			break;
	}
	return texture_filter;
}

GLint get_gl_filter_from_gltf(Filter texture_filter)
{
	GLint gl_filter;
	switch(texture_filter)
	{
		case Filter::NEAREST:
			gl_filter = GL_NEAREST;
			break;

		case Filter::LINEAR:
			gl_filter = GL_LINEAR;
			break;

		case Filter::NEAREST_MIPMAP_NEAREST:
			gl_filter = GL_NEAREST_MIPMAP_NEAREST;
			break;

		case Filter::LINEAR_MIPMAP_NEAREST:
			gl_filter = GL_LINEAR_MIPMAP_NEAREST;
			break;

		case Filter::NEAREST_MIPMAP_LINEAR:
			gl_filter = GL_NEAREST_MIPMAP_LINEAR;
			break;

		case Filter::LINEAR_MIPMAP_LINEAR:
			gl_filter = GL_LINEAR_MIPMAP_LINEAR;
			break;

		default:
			gl_filter = GL_LINEAR; //valeur par défaut
			logging::log("In get_gl_filter_from_gltf(), the requested filter does not exist!", logging::Severity::WARNING);
			break;
	}
	return gl_filter;
}

std::string get_wrap_str(int32_t wrap)
{
	std::string wrap_str;
	switch(wrap)
	{
		case GL_CLAMP_TO_EDGE:
			wrap_str = "GL_CLAMP_TO_EDGE";
			break;

		case GL_MIRRORED_REPEAT:
			wrap_str = "GL_MIRRORED_REPEAT";
			break;

		case GL_REPEAT:
			wrap_str = "GL_REPEAT";
			break;

		default:
			wrap_str = "****ERROR****: Unknown wrap!";
			logging::log("In get_wrap_str(), the requested wrap does not exist!", logging::Severity::WARNING);
			break;
	}
	return wrap_str;
}

WrapMode get_wrap_from_gltf(int32_t wrap)
{
	WrapMode texture_wrap;
	switch(wrap)
	{
		case GL_CLAMP_TO_EDGE:
			texture_wrap = WrapMode::CLAMP_TO_EDGE;
			break;

		case GL_MIRRORED_REPEAT:
			texture_wrap = WrapMode::MIRRORED_REPEAT;
			break;

		case GL_REPEAT:
			texture_wrap = WrapMode::REPEAT;
			break;

		default:
			texture_wrap = WrapMode::REPEAT; //valeur par défaut
			logging::log("In get_wrap_from_gltf(), the requested wrap does not exist!", logging::Severity::WARNING);
			break;
	}
	return texture_wrap;
}

GLint get_gl_wrap_from_gltf(WrapMode texture_wrap)
{
	GLint gl_wrap;
	switch(texture_wrap)
	{
		case WrapMode::CLAMP_TO_EDGE:
			gl_wrap = GL_CLAMP_TO_EDGE;
			break;

		case WrapMode::MIRRORED_REPEAT:
			gl_wrap = GL_MIRRORED_REPEAT;
			break;

		case WrapMode::REPEAT:
			gl_wrap = GL_REPEAT;
			break;

		default:
			gl_wrap = GL_REPEAT; //valeur par défaut
			logging::log("In get_gl_wrap_from_gltf(), the requested wrap does not exist!", logging::Severity::WARNING);
			break;
	}
	return gl_wrap;
}

GLenum get_sized_enum_from_channels(int channels)
{
	GLenum enum_channel;
	switch(channels)
	{
		case 4:
			enum_channel = GL_RGBA8;
			break;

		case 3:
			enum_channel = GL_RGB8;
			break;

		case 2:
			enum_channel = GL_RG8;
			break;

		case 1:
			enum_channel = GL_R8;
			break;

		default:
			enum_channel = GL_RGBA8;
			logging::log("In get_sized_enum_from_channels(), the requested sized enum does not exist!", logging::Severity::WARNING);
			break;
	}
	return enum_channel;
}

GLenum get_base_enum_from_channels(int channels)
{
	GLenum enum_channel;
	switch(channels)
	{
		case 4:
			enum_channel = GL_RGBA;
			break;

		case 3:
			enum_channel = GL_RGB;
			break;

		case 2:
			enum_channel = GL_RG;
			break;

		case 1:
			enum_channel = GL_RED;
			break;

		default:
			enum_channel = GL_RGBA;
			logging::log("In get_base_enum_from_channels(), the requested base enum does not exist!", logging::Severity::WARNING);
			break;
	}
	return enum_channel;
}


//Selon la spécification de glTF : "When a COLOR_n attribute uses an accessor of "VEC3" type, its alpha component MUST be assumed to have a value of 1.0."
std::vector<glm::vec4> vec3_to_vec4_colors(std::vector<glm::vec3> vector)
{
	std::vector<glm::vec4> vector_vec4;
	vector_vec4.reserve(vector.size());
	for(const glm::vec3& v : vector)
	{
		vector_vec4.push_back(glm::vec4(v, 1.0f)); //1.0f = alpha
	}
	return vector_vec4;
}

}