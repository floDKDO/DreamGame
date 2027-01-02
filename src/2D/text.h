#pragma once

#include "RAII_SDL3/surface.h"
#include "Render/renderable.h"
#include "Common/transform.h"

#include <glm/vec2.hpp>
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

		explicit Text(std::string_view text, glm::vec4 color = glm::vec4(1.0f), int wrap_length = 0); //TODO : possiblement indiquer la transform2d en paramètre du constructeur

		//TODO : devrait disposer d'une méthode set_size() ?

		//TODO : trop de méthodes dupliquées avec la classe Image

		glm::vec2 get_position() const;
		float get_width() const;
		float get_height() const;

		void set_position(glm::vec2 position);
		void set_font_size(float font_size);
		void set_angle(float angle);
		void edit_text(std::string_view new_text);
		void add_char(char c);

	private:
		void init_surface_from_text();
		void recreate_text();

		Transform2D transform_2d_;
		bool is_wrapped_;
		int wrap_length_;
		Quality quality_;
		std::size_t font_res_id_;
		sdl::Surface surface_;
		std::string text_;
};