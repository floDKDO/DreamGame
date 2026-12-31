#pragma once

#include <GL/glew.h>
#include <cstddef>

class FBO
{
	public:
		FBO(int width, int height);

		void bind() const;
		void blit(GLuint dest_framebuffer_gl_id, GLbitfield mask, GLenum filter) const;
		GLuint get_fbo_gl_id() const;
		std::size_t get_mesh_color_buffer_res_id() const;
		std::size_t get_texture_depth_buffer_res_id() const;

	private:
		int width_, height_;
		std::size_t mesh_color_buffer_res_id_;
		std::size_t texture_depth_buffer_res_id_;
		GLuint fbo_gl_id_;
};