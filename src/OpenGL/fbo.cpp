#include "fbo.h"
#include "Resource/resource_manager.h"
#include "Common/utils.h"
#include "Logging/logging.h"

//TODO : manque un appel à glDeleteRenderbuffers()

FBO::FBO(int width, int height)
	: width_(width), height_(height)
{
	//TODO : mettre cette construction dans une méthode de resource_manager
	texture_res_id_ = resource::add_gl_texture(Texture{TextureType::TEXTURE_2D, Info{width_, height_}, SamplingParams{}});
	material_res_id_ = resource::add_material(Material{"FBO", "OPAQUE", glm::vec4(1.0f), texture_res_id_});
	mesh_res_id_ = resource::add_mesh(Mesh::Info{utils::get_screen_ebo_values(), utils::get_screen_vertices(), material_res_id_});

	//std::cout << resource::get_mesh(mesh_res_id_)->vao_gl_id_ << ", " << resource::get_mesh(mesh_res_id_)->vbo_gl_id_ << ", " << resource::get_mesh(mesh_res_id_)->ebo_gl_id_ << std::endl;

	glCreateRenderbuffers(1, &rbo_gl_id_);
	glNamedRenderbufferStorage(rbo_gl_id_, GL_DEPTH24_STENCIL8, width_, height_);

	glCreateFramebuffers(1, &fbo_gl_id_);
	glNamedFramebufferTexture(fbo_gl_id_, GL_COLOR_ATTACHMENT0, resource::get_gl_texture(texture_res_id_)->get_gl_id(), 0);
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

void FBO::bind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo_gl_id_);
	glViewport(0, 0, width_, height_);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}