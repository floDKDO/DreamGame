#include "shader_program.h"
#include "Common/utils.h"
#include "Common/constants.h"
#include "Logging/logging.h"

#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace
{

constexpr int info_log_size_ = 512;
constexpr std::string_view glsl_version = "#version 450 core\n";

}

ShaderProgram::ShaderProgram(std::string_view shader_program_name, std::vector<std::string> shader_paths)
	: shader_program_gl_id_(glCreateProgram()), shader_program_name_(shader_program_name)
{
	for(const std::string& shader_path : shader_paths)
	{
		std::filesystem::path path = shader_path;

		if(path.extension() == ".vert")
		{
			create_shader(GL_VERTEX_SHADER, shader_path);
		}
		else if(path.extension() == ".frag")
		{
			create_shader(GL_FRAGMENT_SHADER, shader_path);
		}
	}
	link();
}

ShaderProgram::ShaderProgram(ShaderProgram&& shader_program)
	: shader_program_gl_id_(shader_program.shader_program_gl_id_), shader_program_name_(shader_program.shader_program_name_), shaders_(shader_program.shaders_)
{
	shader_program.shader_program_gl_id_ = 0; // void glDeleteProgram(GLuint program); -> "A value of 0 for program will be silently ignored."
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& shader_program)
{
	if(this == &shader_program)
	{
		return *this;
	}

	if(glIsProgram(shader_program_gl_id_) == GL_TRUE)
	{
		glDeleteProgram(shader_program_gl_id_);
	}

	shader_program_gl_id_ = shader_program.shader_program_gl_id_;
	shader_program.shader_program_gl_id_ = 0; // void glDeleteProgram(GLuint program); -> "A value of 0 for program will be silently ignored."
	return *this;
}

ShaderProgram::~ShaderProgram()
{
	glDeleteProgram(shader_program_gl_id_);
}

void included_file(std::string& file_content, std::string& tree_of_paths, std::string_view shader_path)
{
	auto contains_comment = [](const std::string& str) -> bool
	{
		return str.find("//") != std::string::npos || (str.find("/*") != std::string::npos && str.find("*/") != std::string::npos);
	};

	auto get_included_file_name = [](const std::string& str) -> std::string
	{
		char delimiter = '\"';
		std::size_t index_delimiter = str.find_first_of(delimiter);
		std::size_t end_index_delimiter = str.find_last_of(delimiter);
		return std::string(str.substr(index_delimiter + 1, end_index_delimiter - (index_delimiter + 1)));
	};

	auto add_prefix_path = [](const std::string& path) -> std::string
	{
		if(std::string shaders_path_str(constants::shaders_path_); path.find(shaders_path_str) == std::string::npos)
		{
			return shaders_path_str + path;
		}
		else
		{
			return path;
		}
	};

	auto skip_line = [](const std::string& str) -> bool
	{
		return (str.find("#include") != std::string::npos || str.find("#version") != std::string::npos);
	};

	auto is_compatible_shader = [](const std::string& path_shader1, const std::string path_shader2) -> bool
	{
		std::filesystem::path path1(path_shader1);
		std::filesystem::path path2(path_shader2);
		return (path1.extension() == path2.extension()
		|| ((path1.extension() == ".vert" && path2.extension() == ".glsl") || (path1.extension() == ".glsl" && path2.extension() == ".vert")) //TODO : à optimiser
		|| ((path1.extension() == ".frag" && path2.extension() == ".glsl") || (path1.extension() == ".glsl" && path2.extension() == ".frag")));
	};

	std::string shader_path_str = add_prefix_path(std::string(shader_path));
	if(tree_of_paths.find(shader_path_str) != std::string::npos)
	{
		logging::log("The shader file '" + shader_path_str + "' was already included. It will not be re-included!", logging::Severity::WARNING);
		logging::log("This is the tree of paths: " + tree_of_paths, logging::Severity::DEBUG); //TODO : list of included files
		return;
	}
	tree_of_paths += shader_path_str + ' ';
	//std::cout << tree_of_paths << std::endl;

	std::ifstream shader_file(shader_path_str);
	std::string str;
	while(std::getline(shader_file, str))
	{
		if(std::size_t index = str.find("#include"); index != std::string::npos && !contains_comment(str)) //Ne pas exécuter si la ligne est commentée
		{
			std::string included_file_name = get_included_file_name(str);
			std::cout << std::boolalpha << is_compatible_shader(shader_path_str, included_file_name) << std::endl;
			included_file(file_content, tree_of_paths, included_file_name);
		}
		if(!skip_line(str)) //Ne pas ajouter les lignes inutiles
		{
			file_content += str;
			file_content += "\n";
		}
	}
}

void ShaderProgram::create_shader(GLenum shader_type, std::string_view shader_path)
{
	shaders_.push_back(glCreateShader(shader_type));
	GLuint shader = shaders_.back();

	std::string str_source_code = utils::get_string_from_file(shader_path);
	std::string file_content(glsl_version);
	std::string tree_of_paths;
	included_file(file_content, tree_of_paths, shader_path);
	//std::cout << file_content << std::endl;
	const char* source_code = file_content.c_str();

	glShaderSource(shader, 1, &source_code, nullptr);
	glCompileShader(shader);

	GLint compile_status;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compile_status);
	if(!compile_status)
	{
		GLchar info_log[info_log_size_];
		glGetShaderInfoLog(shader, info_log_size_, nullptr, info_log);
		logging::log("Shader error: " + std::string(info_log), logging::Severity::WARNING);
	}
}

void ShaderProgram::link() const
{
	for(GLuint shader : shaders_)
	{
		glAttachShader(shader_program_gl_id_, shader);
	}
	glLinkProgram(shader_program_gl_id_);

	GLint link_status;
	glGetProgramiv(shader_program_gl_id_, GL_LINK_STATUS, &link_status);
	if(!link_status)
	{
		GLchar info_log[info_log_size_];
		glGetProgramInfoLog(shader_program_gl_id_, info_log_size_, nullptr, info_log);
		logging::log("Shader linker error: " + std::string(info_log), logging::Severity::WARNING);
	}

	for(GLuint shader : shaders_)
	{
		glDeleteShader(shader);
	}
}

std::string ShaderProgram::get_shader_program_name() const
{
	return shader_program_name_;
}

GLuint ShaderProgram::get_shader_program_gl_id() const
{
	return shader_program_gl_id_;
}

void ShaderProgram::use()
{
	GLint shader_program_gl_id = 0;
	glGetIntegerv(GL_CURRENT_PROGRAM, &shader_program_gl_id);
	if(GLuint(shader_program_gl_id) != shader_program_gl_id_) //ne pas appeler glUseProgram() inutilement
	{
		glUseProgram(shader_program_gl_id_);
	}
}

void ShaderProgram::insert_uniform(const GLchar* name)
{
	std::string name_str = std::string(name);
	if(!uniforms_.count(name_str))
	{
		GLint location;
		if((location = glGetUniformLocation(shader_program_gl_id_, name)) == -1) //ne nécessite pas que le shader program soit actif pour fonctionner => pas besoin que glUseProgram() ait été appelé auparavant
		{
			logging::log("The requested uniform variable (" + std::string(name) + ") does not exist in the shader program " + shader_program_name_ + "!", logging::Severity::WARNING);
		}
		uniforms_.insert({name_str, location});
	}
}

void ShaderProgram::set_uniform_1f(const GLchar* name, GLfloat value)
{
	insert_uniform(name);
	glUniform1f(uniforms_.at(std::string(name)), value);
}

void ShaderProgram::set_uniform_1i(const GLchar* name, GLint value)
{
	insert_uniform(name);
	glUniform1i(uniforms_.at(std::string(name)), value);
}

void ShaderProgram::set_uniform_matrix_4fv(const GLchar* name, const GLfloat* value)
{
	insert_uniform(name);
	glUniformMatrix4fv(uniforms_.at(std::string(name)), 1, GL_FALSE, value);
}

void ShaderProgram::set_uniform_3f(const GLchar* name, glm::vec3 v)
{
	insert_uniform(name);
	glUniform3f(uniforms_.at(std::string(name)), v.x, v.y, v.z);
}

void ShaderProgram::set_uniform_4f(const GLchar* name, glm::vec4 v)
{
	insert_uniform(name);
	glUniform4f(uniforms_.at(std::string(name)), v.x, v.y, v.z, v.a);
}

void ShaderProgram::set_uniform_3fv(const GLchar* name, GLsizei count, glm::vec3 v)
{
	insert_uniform(name);
	glUniform3fv(uniforms_.at(std::string(name)), count, glm::value_ptr(v));
}