#pragma once

#include "Common/constants.h"

#include <glm/mat4x4.hpp>
#include <string>

class Renderable
{
	public:
		struct RenderInfo
		{
			std::string name_;
			glm::mat4 model_matrix_ = glm::mat4(1.0f);
			std::size_t mesh_id_ = constants::undefined_resource_id_;
			std::size_t aabb_mesh_id_ = constants::undefined_resource_id_;
			bool draw_ = true;
		};

		std::string get_name() const;
		glm::mat4 get_model_matrix() const;
		RenderInfo get_render_info() const;
		void show();
		void hide();

	protected:
		Renderable() = default;

		RenderInfo render_info_;
};