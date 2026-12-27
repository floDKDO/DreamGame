#pragma once

#include <GL/glew.h>
#include <cstddef>

class FBO
{
	public:
		FBO(int width, int height);

		void bind() const;
		std::size_t get_mesh_res_id() const;

	private:
		int width_, height_;
		std::size_t mesh_res_id_, texture_res_id_, material_res_id_;
		GLuint rbo_gl_id_, fbo_gl_id_;
};