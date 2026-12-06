#pragma once

#include "renderable.h"

#include <glm/vec2.hpp>
#include <glm/mat4x4.hpp>
//#include <string>
#include <string_view>

class Image : public Renderable
{
	public:
		explicit Image(std::string_view path);

		RenderInfo get_render_info() const override;

		glm::vec2 get_position() const;
		float get_width() const;
		float get_height() const;
		glm::mat4 get_model_matrix() const;
		std::size_t get_mesh_id() const;

		void set_position(glm::vec2 position);
		void set_angle(float angle);
		void set_size(glm::vec2 size);
		void render() const;

		bool draw_; //TODO : dupliqué avec Renderable::RenderInfo::draw_ et ne doit pas être public

	private:
		int original_texture_width_, original_texture_height_;
		glm::vec2 position_, size_;
		float angle_;
		std::size_t mesh_id_;
};