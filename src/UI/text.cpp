#include "text.h"
#include "Resource/resource_manager.h"
#include "Common/constants.h"
#include "Common/utils.h"

#include <glm/gtc/type_ptr.hpp>

Text::Text(std::string_view text, glm::vec4 color, int wrap_length)
	: is_wrapped_(wrap_length == 0 ? false : true), wrap_length_(wrap_length), quality_(Quality::SOLID),
	font_res_id_(resource::add_font(constants::default_text_font_)), surface_(), text_(text)
{
	init_surface_from_text();
	transform_2d_.size_ = glm::vec2(surface_.get_width(), surface_.get_height());
	render_info_ = Renderable::RenderInfo{"Text: " + std::string(text), utils::get_2d_model_matrix(transform_2d_), resource::add_2d_text(text, surface_, color), constants::undef_res_id_, true};
}

void Text::init_surface_from_text()
{
	if(sdl::Font* font = resource::get_font(font_res_id_); font != nullptr) //N'est normalement pas NULL
	{
		//la valeur "{255, 255, 255, 255}" n'est pas hardcodée : elle est nécessaire pour que la multiplication via l'attribut couleur des vertices fonctionne
		if(quality_ == Quality::SOLID)
		{
			if(is_wrapped_)
			{
				surface_.render_text_solid_wrapped(*font, text_, {255, 255, 255, 255}, wrap_length_);
			}
			else
			{
				surface_.render_text_solid(*font, text_, {255, 255, 255, 255});
			}
		}
		else
		{
			if(is_wrapped_)
			{
				surface_.render_text_lcd_wrapped(*font, text_, {255, 255, 255, 255}, wrap_length_);
			}
			else
			{
				surface_.render_text_lcd(*font, text_, {255, 255, 255, 255});
			}
		}
	}
}

void Text::recreate_text()
{
	init_surface_from_text();
	transform_2d_.size_ = glm::vec2(surface_.get_width(), surface_.get_height());
	resource::get_mesh(render_info_.mesh_res_id_)->edit_text_texture(int(transform_2d_.size_.x), int(transform_2d_.size_.y), surface_.get_pixels());
	render_info_.model_matrix_ = utils::get_2d_model_matrix(transform_2d_);
}

//convention : l'origine est en haut à gauche de l'écran
void Text::set_position(glm::vec2 position)
{
	transform_2d_.position_ = position;
	render_info_.model_matrix_ = utils::get_2d_model_matrix(transform_2d_);
}

void Text::set_font_size(float font_size)
{
	font_res_id_ = resource::add_font(constants::default_text_font_, font_size);
	recreate_text();
}

void Text::set_angle(float angle)
{
	transform_2d_.angle_ = angle;
	render_info_.model_matrix_ = utils::get_2d_model_matrix(transform_2d_);
}

void Text::edit_text(std::string_view new_text)
{
	text_ = new_text;
	recreate_text();
}

void Text::add_char(char c)
{
	text_ += c;
	recreate_text();
}

void Text::render() const
{
	/*if(!text_.empty())
	{
		if(const Mesh* mesh = resource::get_mesh(render_info_.mesh_res_id_); mesh != nullptr)
		{
			if(ShaderProgram* shader_program_2d = resource::bind_shader("2d"); shader_program_2d != nullptr)
			{
				shader_program_2d->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(get_model_matrix()));
			}
			mesh->render();
		}
	}*/
}