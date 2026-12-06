#include "renderable.h"

Renderable::RenderInfo Renderable::get_render_info() const
{
	return render_info_;
}

std::string Renderable::get_name() const
{
	return render_info_.name_;
}

glm::mat4 Renderable::get_model_matrix() const
{
	return render_info_.model_matrix_;
}

void Renderable::show()
{
	render_info_.draw_ = true;
}

void Renderable::hide()
{
	render_info_.draw_ = false;
}