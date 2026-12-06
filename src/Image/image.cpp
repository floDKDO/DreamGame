#include "image.h"
#include "Resource/resource_manager.h"
#include "Common/utils.h"

//#include <glm/gtc/type_ptr.hpp>

Image::Image(std::string_view path)
{
	std::size_t mesh_res_id = resource::add_2d_image(path);
	const Mesh* mesh = resource::get_mesh(mesh_res_id);
	original_texture_width_ = mesh->get_original_texture_width();
	original_texture_height_ = mesh->get_original_texture_height();
	transform_2d_.size_ = glm::vec2(original_texture_width_, original_texture_height_);
	render_info_ = Renderable::RenderInfo{"Image: " + std::string(path), utils::get_2d_model_matrix(transform_2d_), mesh_res_id, constants::undef_res_id_, true};
}

glm::vec2 Image::get_position() const
{
	return transform_2d_.position_;
}

float Image::get_width() const
{
	return transform_2d_.size_.x;
}

float Image::get_height() const
{
	return transform_2d_.size_.y;
}

//convention : l'origine est en haut à gauche de l'écran
void Image::set_position(glm::vec2 position)
{
	transform_2d_.position_ = position;
	render_info_.model_matrix_ = utils::get_2d_model_matrix(transform_2d_);
}

void Image::set_angle(float angle)
{
	transform_2d_.angle_ = angle;
	render_info_.model_matrix_ = utils::get_2d_model_matrix(transform_2d_);
}

void Image::set_size(glm::vec2 size)
{
	transform_2d_.size_ = size;
	render_info_.model_matrix_ = utils::get_2d_model_matrix(transform_2d_);
}

void Image::render() const
{
	/*if(const Mesh* mesh = resource::get_mesh(mesh_res_id_); mesh != nullptr)
	{
		if(ShaderProgram* shader_program_2d = resource::bind_shader("2d"); shader_program_2d != nullptr)
		{
			shader_program_2d->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(get_model_matrix()));
		}
		mesh->render();
	}*/
}