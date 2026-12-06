#pragma once

#include "Render/mesh.h"

#include <glm/mat4x4.hpp>

class Renderable
{
	public:
		struct RenderInfo
		{
			std::string name_;
			glm::mat4 model_matrix_;
			Mesh* mesh_;
			Mesh* aabb_mesh_;
			bool draw_;
		};

		virtual RenderInfo get_render_info() const = 0;

	private:
		//RenderInfo render_info_;
};