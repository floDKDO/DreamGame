#include "text.h"
#include "Resource/resource_manager.h"
#include "Common/constants.h"

#include <glm/gtc/type_ptr.hpp>

Text::Text(std::string_view text, glm::vec4 color, int wrap_length)
	: is_wrapped_(wrap_length == 0 ? false : true), wrap_length_(wrap_length), quality_(Quality::SOLID),
	font_id_(resource::add_font(constants::default_text_font_)),
	surface_(), text_(text), position_(glm::vec2(0.0f)), angle_(0.0f), draw_(true)
{
	init_surface_from_text();
	size_ = glm::vec2(surface_.get_width(), surface_.get_height());
	mesh_id_ = resource::add_2d_text(text, surface_, color);
}

Renderable::RenderInfo Text::get_render_info() const
{
	return Renderable::RenderInfo{"text", get_model_matrix(), resource::get_mesh(mesh_id_), nullptr, draw_}; //TODO : nom hardcodé
}

void Text::init_surface_from_text()
{
	if(sdl::Font* font = resource::get_font(font_id_); font != nullptr) //N'est normalement pas NULL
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
	size_ = glm::vec2(surface_.get_width(), surface_.get_height());
	resource::get_mesh(mesh_id_)->edit_text_texture(int(size_.x), int(size_.y), surface_.get_pixels());
}

//convention : l'origine est en haut à gauche de l'écran
void Text::set_position(glm::vec2 position)
{
	position_ = position;
}

void Text::set_font_size(float font_size)
{
	font_id_ = resource::add_font(constants::default_text_font_, font_size);
	recreate_text();
}

void Text::set_angle(float angle)
{
	angle_ = angle;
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

glm::mat4 Text::get_model_matrix() const
{
	glm::mat4 model_matrix(1.0f);
	model_matrix = glm::translate(model_matrix, glm::vec3(position_, 0.0f));
	model_matrix = glm::translate(model_matrix, glm::vec3(0.5f * size_.x, 0.5f * size_.y, 0.0f));
	model_matrix = glm::rotate(model_matrix, glm::radians(angle_), glm::vec3(0.0f, 0.0f, 1.0f));
	model_matrix = glm::translate(model_matrix, glm::vec3(-0.5f * size_.x, -0.5f * size_.y, 0.0f));
	model_matrix = glm::scale(model_matrix, glm::vec3(size_, 0.0f));
	return model_matrix;
}

std::size_t Text::get_mesh_id() const
{
	return mesh_id_;
}

void Text::render() const
{
	if(!text_.empty())
	{
		if(const Mesh* mesh = resource::get_mesh(mesh_id_); mesh != nullptr)
		{
			if(ShaderProgram* shader_program_2d = resource::bind_shader("2d"); shader_program_2d != nullptr)
			{
				shader_program_2d->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(get_model_matrix()));
			}
			mesh->render();
		}
	}
}