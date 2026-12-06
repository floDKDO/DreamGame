#pragma once

#include <GL/glew.h>
#include <glm/gtc/type_ptr.hpp>
#include <cstddef>

class UBO
{
	public:
		UBO(GLuint binding_point_index, std::size_t size);
		UBO() = default; //TODO : à retirer quand j'aurai déplacer l'UBO de la classe Backend

		void init(GLuint binding_point_index, std::size_t size); //TODO : à retirer quand j'aurai déplacer l'UBO de la classe Backend

		template <typename T>
		void set_uniform_variable(T var, GLintptr offset)
		{
			glNamedBufferSubData(gl_id_, offset, sizeof(T), glm::value_ptr(var));
		}

	private:
		GLuint gl_id_;
		GLuint binding_point_index_;
};