#include "ubo.h"

//TODO : manque un appel à glDeleteBuffers()

UBO::UBO(GLuint binding_point_index, std::size_t size)
	: binding_point_index_(binding_point_index)
{
	init(binding_point_index, size);
}

void UBO::init(GLuint binding_point_index, std::size_t size)
{
	glCreateBuffers(1, &gl_id_);
	glNamedBufferStorage(gl_id_, size, nullptr, GL_DYNAMIC_STORAGE_BIT); //TODO : voir pour le dernier argument
	glBindBufferBase(GL_UNIFORM_BUFFER, binding_point_index, gl_id_); //binding_point_index => "binding = binding_point_index" dans les shaders 
}