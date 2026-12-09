#include "fbo.h"
#include "Resource/resource_manager.h"
#include "Common/utils.h"
#include "Logging/logging.h"

//TODO : manque un appel à glDeleteRenderbuffers()

FBO::FBO(int width, int height)
	: width_(width), height_(height)
{
	texture_res_id_ = resource::add_texture(Texture{TextureInfo{}, SamplingParameters{}, width_, height_});
	mesh_res_id_ = resource::add_mesh(Mesh::Info{utils::get_screen_ebo_values(), utils::get_screen_vertices(), texture_res_id_});

	//std::cout << resource::get_mesh(mesh_res_id_)->vao_gl_id_ << ", " << resource::get_mesh(mesh_res_id_)->vbo_gl_id_ << ", " << resource::get_mesh(mesh_res_id_)->ebo_gl_id_ << std::endl;

	glCreateRenderbuffers(1, &rbo_gl_id_);
	glNamedRenderbufferStorage(rbo_gl_id_, GL_DEPTH24_STENCIL8, width_, height_);

	glCreateFramebuffers(1, &fbo_gl_id_);
	glNamedFramebufferTexture(fbo_gl_id_, GL_COLOR_ATTACHMENT0, resource::get_texture(texture_res_id_)->info_.gl_id_, 0);
	glNamedFramebufferRenderbuffer(fbo_gl_id_, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo_gl_id_);
	
	if(glCheckNamedFramebufferStatus(fbo_gl_id_, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		logging::log("Framebuffer not complete!", logging::Severity::WARNING);
	}
}

std::size_t FBO::get_mesh_res_id() const
{
	return mesh_res_id_;
}

void FBO::render() const
{
	/*glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, backend_.get_window_size().x, backend_.get_window_size().y);
	glClearColor(0.5f, 0.5f, 0.5f, 1.0f); //TODO : hardcodé
	glClear(GL_COLOR_BUFFER_BIT);
	backend_.depth_write(false);

	resource::bind_shader("NDC");
	resource::get_mesh(mesh_res_id_)->render();*/
}

void FBO::bind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo_gl_id_);
	glViewport(0, 0, width_, height_);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}