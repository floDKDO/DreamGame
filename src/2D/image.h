#pragma once

#include "Render/renderable.h"
#include "Common/transform.h"

#include <glm/vec2.hpp>
#include <string_view>

class Image : public Renderable
{
	public:
		explicit Image(std::string_view path); //TODO : possiblement indiquer la transform2d en paramètre du constructeur

		//TODO : trop de méthodes dupliquées avec la classe Text

		glm::vec2 get_position() const;
		float get_width() const;
		float get_height() const;

		void set_color(glm::vec4 color);
		void set_position(glm::vec2 position);
		void set_angle(float angle);
		void set_size(glm::vec2 size);

	private:
		std::size_t mesh_res_id_;
		Transform2D transform_2d_;
		int original_texture_width_, original_texture_height_;
};