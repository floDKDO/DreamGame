#pragma once

#include "RAII_SDL3/surface.h"
#include "renderable.h"

#include <glm/vec2.hpp>
#include <glm/mat4x4.hpp>
#include <string>
#include <string_view>

class Text : public Renderable
{
	public:
		enum class Quality
		{
			SOLID,
			LCD
		};

		explicit Text(std::string_view text, glm::vec4 color = glm::vec4(1.0f), int wrap_length = 0);

		RenderInfo get_render_info() const override;

		void set_position(glm::vec2 position);
		void set_font_size(float font_size);
		void set_angle(float angle);
		void edit_text(std::string_view new_text);
		void add_char(char c);
		void render() const;
		glm::mat4 get_model_matrix() const;
		std::size_t get_mesh_id() const;

		bool draw_; //TODO : dupliqué avec Renderable::RenderInfo::draw_ et ne doit pas être public

	private:
		void init_surface_from_text();
		void recreate_text();

		bool is_wrapped_;
		int wrap_length_;

		Quality quality_;
		std::size_t font_id_;
		sdl::Surface surface_;
		std::string text_;
		glm::vec2 position_, size_;
		float angle_;
		std::size_t mesh_id_;
};