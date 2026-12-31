#include "fbo.h"
#include "Resource/resource_manager.h"
#include "Logging/logging.h"

//TODO : manque un appel à glDeleteRenderbuffers()

FBO::FBO(int width, int height)
	: width_(width), height_(height), mesh_color_buffer_res_id_(resource::add_mesh_color_buffer_fbo(width, height)),
	texture_depth_buffer_res_id_(resource::add_gl_texture(Texture{TextureType::TEXTURE_2D, TextureKind::DEPTH, TextureInfo{width, height}, SamplingParams{}}))
{
	GLTexture* gl_texture_color_buffer = resource::get_gl_texture(resource::get_mesh(mesh_color_buffer_res_id_)->get_texture_res_id());
	GLTexture* gl_texture_depth_buffer = resource::get_gl_texture(texture_depth_buffer_res_id_);
	
	glCreateFramebuffers(1, &fbo_gl_id_);
	glNamedFramebufferTexture(fbo_gl_id_, GL_COLOR_ATTACHMENT0, gl_texture_color_buffer->get_gl_id(), 0);
	glNamedFramebufferTexture(fbo_gl_id_, GL_DEPTH_ATTACHMENT, gl_texture_depth_buffer->get_gl_id(), 0); //TODO : hardcodé le fait qu'on utilise une texture pour le depth buffer (seul, pas de stencil buffer)
	
	if(glCheckNamedFramebufferStatus(fbo_gl_id_, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		logging::log("Framebuffer not complete!", logging::Severity::WARNING);
	}
}

GLuint FBO::get_fbo_gl_id() const
{
	return fbo_gl_id_;
}

std::size_t FBO::get_mesh_color_buffer_res_id() const
{
	return mesh_color_buffer_res_id_;
}

std::size_t FBO::get_texture_depth_buffer_res_id() const
{
	return texture_depth_buffer_res_id_;
}

void FBO::bind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo_gl_id_);
	glViewport(0, 0, width_, height_);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void FBO::blit(GLuint dest_framebuffer_gl_id, GLbitfield mask, GLenum filter) const
{
	//TODO : obligatoire d'utiliser GL_NEAREST si mask vaut GL_DEPTH_BUFFER_BIT ou GL_STENCIL_BUFFER_BIT donc le paramètre filter est utile uniquement si mask vaut GL_COLOR_BUFFER_BIT
	glBlitNamedFramebuffer(fbo_gl_id_, dest_framebuffer_gl_id, 0, 0, width_, height_, 0, 0, width_, height_, mask, filter);
}