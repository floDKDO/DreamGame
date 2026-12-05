#pragma once

#include <glm/vec2.hpp>
#include <glm/mat4x4.hpp>
//#include <string>
#include <string_view>

class Image
{
	public:
		/*struct RenderInfo
		{
			std::string name_;
			std::size_t mesh_id_;
			glm::mat4 model_matrix_;
			bool draw_;
		};*/

		explicit Image(std::string_view path);

		glm::vec2 get_position() const;
		float get_width() const;
		float get_height() const;
		glm::mat4 get_model_matrix() const;
		std::size_t get_mesh_id() const;
		//RenderInfo get_render_info() const;

		void set_position(glm::vec2 position);
		void set_angle(float angle);
		void set_size(glm::vec2 size);
		void render() const;

	private:
		//RenderInfo render_info_;
		int original_texture_width_, original_texture_height_;
		glm::vec2 position_, size_;
		float angle_;
		std::size_t mesh_id_;
};