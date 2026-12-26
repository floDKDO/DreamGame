#pragma once

#include "Common/texture.h"

#include <GL/glew.h>

class GLTexture
{
	public:
		explicit GLTexture(Texture&& texture);

		void edit_text_texture(int new_width, int new_height, void* new_pixels);
		int get_original_texture_width() const;
		int get_original_texture_height() const;
		std::size_t get_texture_res_id() const;
		GLuint get_gl_id() const;
		GLuint get_texture_unit() const;
		void destroy_image_texture();

	private:
		struct Info
		{
			GLenum target_ = GL_TEXTURE_2D;
			GLuint gl_id_ = 0; //valeur retournée par la fonction glCreateTextures()
			GLuint texture_unit_ = 0;
		};

		void init_texture();
		void create_and_bind_texture();
		void set_texture_storage(int width, int height) const;
		void set_texture_params() const;
		void set_2d_texture_content(int width, int height, void* pixels) const;
		void set_cubemap_content();
		void create_texture();

		Texture texture_;
		Info info_;
};