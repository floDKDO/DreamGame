#include "gl_texture.h"
#include "glTF/gltf_utils.h"
#include "Logging/logging.h"
#include "Resource/resource_manager.h"

namespace
{

const GLint z_offset_cubemap_back_ = 5;  //TODO : attention, la valeur de zoffset est 5 et non 4
const GLint z_offset_cubemap_bottom_ = 3;
const GLint z_offset_cubemap_front_ = 4; //TODO : attention, la valeur de zoffset est 4 et non 5
const GLint z_offset_cubemap_left_ = 1;
const GLint z_offset_cubemap_right_ = 0;
const GLint z_offset_cubemap_top_ = 2;

}

/*GLTexture::GLTexture(std::size_t texture_res_id)
	: texture_res_id_(texture_res_id), texture_(resource::get_texture(texture_res_id))
{
	if(texture_.type_ == TextureType::TEXTURE_CUBE_MAP) //TODO : ne pas oublier de modifier pour d'autres types de textures
	{
		texture_gl_info_.target_ = GL_TEXTURE_CUBE_MAP;
	}
	create_texture();
}*/

GLTexture::GLTexture(Texture&& texture)
	: texture_res_id_(constants::undef_res_id_), texture_(std::move(texture))
{
	if(texture_.type_ == TextureType::TEXTURE_CUBE_MAP) //TODO : ne pas oublier de modifier pour d'autres types de textures
	{
		texture_gl_info_.target_ = GL_TEXTURE_CUBE_MAP;
	}
	create_texture();
}

void GLTexture::init_texture()
{
	create_and_bind_texture();
	set_texture_parameters();
}

void GLTexture::create_and_bind_texture()
{
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture creation and binding code.");
	glCreateTextures(texture_gl_info_.target_, 1, &texture_gl_info_.gl_id_);
	glBindTextureUnit(texture_gl_info_.texture_unit_, texture_gl_info_.gl_id_);
	glPopDebugGroup();
}

void GLTexture::set_texture_storage(int width, int height) const
{
	GLenum internal_format = gltf::get_sized_enum_from_channels(texture_.original_channels_);
	GLsizei number_of_texture_levels = texture_.should_have_mipmaps_ ? 1 + int(std::floor(std::log2(std::max(width, height)))) : 1;
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture storage code.");
	glTextureStorage2D(texture_gl_info_.gl_id_, number_of_texture_levels, internal_format, width, height); //ici (cas .png), il faut mettre GL_RGBA8 et non GL_RGBA car il faut mettre un "Sized Internal Format" (voir https://registry.khronos.org/OpenGL-Refpages/gl4/html/glTexStorage2D.xhtml)
	glPopDebugGroup();
}

void GLTexture::set_texture_parameters() const
{
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture parameters code.");
	glTextureParameteri(texture_gl_info_.gl_id_, GL_TEXTURE_WRAP_S, gltf::get_gl_wrap_from_gltf(texture_.sampling_params_.wrap_s_));
	glTextureParameteri(texture_gl_info_.gl_id_, GL_TEXTURE_WRAP_T, gltf::get_gl_wrap_from_gltf(texture_.sampling_params_.wrap_t_));
	if(texture_gl_info_.target_ == GL_TEXTURE_CUBE_MAP) //TODO : ne pas oublier de modifier pour d'autres types de textures 3D
	{
		glTextureParameteri(texture_gl_info_.gl_id_, GL_TEXTURE_WRAP_R, gltf::get_gl_wrap_from_gltf(texture_.sampling_params_.wrap_r_));
	}
	glTextureParameteri(texture_gl_info_.gl_id_, GL_TEXTURE_MAG_FILTER, gltf::get_gl_filter_from_gltf(texture_.sampling_params_.mag_filter_));
	glTextureParameteri(texture_gl_info_.gl_id_, GL_TEXTURE_MIN_FILTER, gltf::get_gl_filter_from_gltf(texture_.sampling_params_.min_filter_));
	glPopDebugGroup();
}

void GLTexture::set_2d_texture_content(int width, int height, void* pixels) const
{
	if(pixels == nullptr)
	{
		logging::log("set_2d_texture_content(): pixels is nullptr!", logging::Severity::WARNING);
		return; //retourner car la fonction glTextureSubImage2D() ne fonctionne pas si son dernier paramètre "pixels" vaut nullptr
	}

	GLenum format = gltf::get_base_enum_from_channels(texture_.original_channels_);
	GLint texture_level = 0; //on ne spécifie que la texture de niveau 0 et on génère automatiquement les mipmaps avec glGenerateTextureMipmap()
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture content code.");
	glTextureSubImage2D(texture_gl_info_.gl_id_, texture_level, 0, 0, width, height, format, GL_UNSIGNED_BYTE, pixels); //ici (cas .png), il faut mettre GL_RGBA et non GL_RGBA8, ce dernier n'étant pas supporté pour ce paramètre
	glGenerateTextureMipmap(texture_gl_info_.gl_id_);
	glPopDebugGroup();
}

void GLTexture::set_cubemap_content()
{
	CubemapTexture& cubemap_texture = std::get<CubemapTexture>(texture_.specific_info_);
	int width = texture_.original_width_;
	int height = texture_.original_height_;
	GLenum format = gltf::get_base_enum_from_channels(texture_.original_channels_);
	GLint texture_level = 0; //on ne spécifie que la texture de niveau 0 et on génère automatiquement les mipmaps avec glGenerateTextureMipmap()

	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering cubemap content code.");
	glTextureSubImage3D(texture_gl_info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_back_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.back_.pixels_);
	glTextureSubImage3D(texture_gl_info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_bottom_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.bottom_.pixels_);
	glTextureSubImage3D(texture_gl_info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_front_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.front_.pixels_);
	glTextureSubImage3D(texture_gl_info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_left_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.left_.pixels_);
	glTextureSubImage3D(texture_gl_info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_right_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.right_.pixels_);
	glTextureSubImage3D(texture_gl_info_.gl_id_, texture_level, 0, 0, z_offset_cubemap_top_, width, height, 1, format, GL_UNSIGNED_BYTE, cubemap_texture.top_.pixels_);
	glGenerateTextureMipmap(texture_gl_info_.gl_id_);
	glPopDebugGroup();
}

void GLTexture::create_texture()
{
	/*if(texture_ == nullptr)
	{
		logging::log("The texture is nullptr!", logging::Severity::WARNING);
		return;
	}
	else*/ if(std::holds_alternative<TextTexture>(texture_.specific_info_) && (texture_.original_width_ == 0 && texture_.original_height_ == 0))
	{
		if(TextTexture& text_texture = std::get<TextTexture>(texture_.specific_info_); text_texture.pixels_ == nullptr)
		{
			init_texture();
			return;
		}
	}

	init_texture();

	int width = texture_.original_width_;
	int height = texture_.original_height_;
	set_texture_storage(width, height);

	if(std::holds_alternative<ImageTexture>(texture_.specific_info_))
	{
		ImageTexture& image_texture = std::get<ImageTexture>(texture_.specific_info_);
		unsigned char* pixels = image_texture.pixels_;
		if(pixels == nullptr) //TODO : cas qui arrive pour le FBO
		{
			//std::cout << "IMAGE VIDE ! " << vao_gl_id_ << ", " << vbo_gl_id_ << ", " << ebo_gl_id_ << std::endl;
		}
		set_2d_texture_content(width, height, pixels);
	}
	else if(std::holds_alternative<TextTexture>(texture_.specific_info_))
	{
		const TextTexture& text_texture = std::get<TextTexture>(texture_.specific_info_);
		unsigned char* pixels = static_cast<unsigned char*>(text_texture.pixels_);
		set_2d_texture_content(width, height, pixels);
	}
	else if(std::holds_alternative<CubemapTexture>(texture_.specific_info_))
	{
		set_cubemap_content();
	}
}

void GLTexture::edit_text_texture(int new_width, int new_height, void* new_pixels)
{
	TextTexture& texture_text = std::get<TextTexture>(texture_.specific_info_);

	int old_width, old_height;
	glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 1, -1, "Entering texture level parameters code.");
	glGetTextureLevelParameteriv(texture_gl_info_.gl_id_, 0, GL_TEXTURE_WIDTH, &old_width);
	glGetTextureLevelParameteriv(texture_gl_info_.gl_id_, 0, GL_TEXTURE_HEIGHT, &old_height);
	glPopDebugGroup();

	if(new_width != old_width || new_height != old_height)
	{
		texture_.original_width_ = new_width;
		texture_.original_height_ = new_height;

		glDeleteTextures(1, &texture_gl_info_.gl_id_);
		init_texture();
		set_texture_storage(new_width, new_height);
	}

	texture_text.pixels_ = new_pixels;
	set_2d_texture_content(new_width, new_height, new_pixels);
}

int GLTexture::get_original_texture_width() const
{
	return texture_.original_width_; //le mesh d'une Image ne contient qu'une seule texture
}

int GLTexture::get_original_texture_height() const
{
	return texture_.original_height_; //le mesh d'une Image ne contient qu'une seule texture
}

std::size_t GLTexture::get_texture_res_id() const
{
	return texture_res_id_;
}

GLuint GLTexture::get_gl_id() const
{
	return texture_gl_info_.gl_id_;
}

GLuint GLTexture::get_texture_unit() const
{
	return texture_gl_info_.texture_unit_;
}