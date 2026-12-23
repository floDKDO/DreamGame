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

bool is_line_a_comment(const std::string& line);
bool is_line_skippable(const std::string& line);
std::string get_included_file_name(const std::string& line);
std::string add_relative_shader_path_prefix(const std::string& shader_path);
bool are_shaders_compatible(const std::string& shader1_path, const std::string shader2_path);
void get_shader_source_code_recursively(std::string& shader_source_code, std::string& included_files, std::string_view shader_path);
std::string get_shader_source_code(std::string_view shader_path);

constexpr int info_log_size_ = 512;
constexpr std::string_view glsl_version = "#version 450 core\n";

}

ShaderProgram::ShaderProgram(std::string_view shader_program_name, std::vector<std::string> shader_paths)
	: shader_program_gl_id_(glCreateProgram()), shader_program_name_(shader_program_name)
{
	for(const std::string& shader_path : shader_paths)
	{
		std::filesystem::path path(shader_path);
		std::filesystem::path path_extension = path.extension();

		if(path_extension == ".vert")
		{
			create_shader(GL_VERTEX_SHADER, shader_path);
		}
		else if(path_extension == ".frag")
		{
			create_shader(GL_FRAGMENT_SHADER, shader_path);
		}
		else if(path_extension == ".glsl")
		{
			logging::log("A shader file that has the .glsl extension is not a shader so we can't create a shader using it", logging::Severity::WARNING);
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

void ShaderProgram::create_shader(GLenum shader_type, std::string_view shader_path)
{
	shaders_.push_back(glCreateShader(shader_type));
	GLuint shader = shaders_.back();

	std::string str_source_code = get_shader_source_code(shader_path);
	const char* source_code = str_source_code.c_str();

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

namespace
{

bool is_line_a_comment(const std::string& line)
{
	return line.find("//") != std::string::npos || (line.find("/*") != std::string::npos && line.find("*/") != std::string::npos);
}

bool is_line_skippable(const std::string& line)
{
	return (line.find("#include") != std::string::npos || line.find("#version") != std::string::npos);
}

std::string get_included_file_name(const std::string& line)
{
	std::size_t index_start_delimiter = line.find_first_of("\"<");
	std::size_t index_end_delimiter = line.find_last_of("\">");
	if(index_start_delimiter != std::string::npos && index_end_delimiter != std::string::npos
	&& line[index_start_delimiter] == '<' && line[index_end_delimiter] == '>')
	{
		logging::log("Prefer using quotation marks instead of angle brackets when including a file inside a GLSL shader file", logging::Severity::DEBUG);
	}
	return std::string(line.substr(index_start_delimiter + 1, index_end_delimiter - (index_start_delimiter + 1)));
}

std::string add_relative_shader_path_prefix(const std::string& shader_path)
{
	if(std::string shaders_path_str(constants::shaders_path_); shader_path.find(shaders_path_str) == std::string::npos)
	{
		return shaders_path_str + shader_path;
	}
	else
	{
		return shader_path;
	}
}

bool are_shaders_compatible(const std::string& shader1_path, const std::string shader2_path)
{
	std::filesystem::path path_shader1(shader1_path);
	std::filesystem::path path_shader2(shader2_path);
	return (path_shader1.extension() == path_shader2.extension() //deux extensions identiques
	|| (path_shader1.extension() == ".glsl" || path_shader2.extension() == ".glsl")); //l'une des deux extensions est .glsl
}

void get_shader_source_code_recursively(std::string& shader_source_code, std::string& included_files, std::string_view shader_path)
{
	std::string shader_path_str = add_relative_shader_path_prefix(std::string(shader_path));
	if(included_files.find(shader_path_str) != std::string::npos) //inclusion circulaire ou multi-inclusion d'un même fichier
	{
		logging::log("The shader file '" + shader_path_str + "' was already included. It will not be re-included!", logging::Severity::WARNING);
		logging::log("List of included files: " + included_files, logging::Severity::DEBUG);
		return;
	}
	included_files += shader_path_str + ' ';

	std::ifstream shader_file(shader_path_str);
	if(!shader_file.is_open())
	{
		logging::log("In get_shader_source_code_recursively(), the requested file was not found!", logging::Severity::WARNING);
		return;
	}

	std::string line;
	while(std::getline(shader_file, line))
	{
		if(std::size_t index_include = line.find("#include"); index_include != std::string::npos && !is_line_a_comment(line)) //Ne pas exécuter si la ligne est commentée
		{
			std::string included_file_name = get_included_file_name(line);

			if(are_shaders_compatible(shader_path_str, included_file_name))
			{
				get_shader_source_code_recursively(shader_source_code, included_files, included_file_name);
			}
			else //shaders incompatibles
			{
				logging::log("The shader file '" + included_file_name + "' is incompatible with '" + utils::get_filename_from_path(shader_path) + "'. It will not be included!", logging::Severity::WARNING);
			}
		}
		if(!is_line_skippable(line)) //Ne pas ajouter les lignes inutiles
		{
			shader_source_code += line;
			shader_source_code += "\n";
		}
	}
}

std::string get_shader_source_code(std::string_view shader_path)
{
	std::string shader_source_code(glsl_version);
	std::string included_files;
	get_shader_source_code_recursively(shader_source_code, included_files, shader_path);
	return shader_source_code;
}

}