#include "fade.h"
#include "Resource/resource_manager.h"
#include "Common/utils.h"

#include <glm/vec4.hpp>
#include <algorithm>

Fade::Fade(Info info)
	: info_(info),
	mesh_res_id_(resource::add_mesh(Mesh::Info{utils::get_screen_ebo_values(), utils::get_screen_vertices(glm::vec4(info_.color_, 1.0f)), constants::undef_res_id_})), //TODO : pas ouf de définir nous-même constants::undef_res_id_ pour dire qu'il n'y a pas de material
	init_(false), first_part_finished_(false), second_part_finished_(false), alpha_(0.0f), last_time_(0ULL)
{}

void Fade::update([[maybe_unused]] float delta_time)
{
	Uint64 now = SDL_GetTicks();
	if(!init_)
	{
		last_time_ = now;
		init_ = true;
	}

	if(!first_part_finished_)
	{
		float t1 = std::clamp((float(now) - float(last_time_)) / info_.first_part_duration_, 0.0f, 1.0f);
		alpha_ = utils::lerp(0.0f, 1.0f, t1); //on veut que l'alpha augmente avec le temps
		if(t1 >= 1.0f)
		{
			first_part_finished_ = true;
			last_time_ = SDL_GetTicks();
		}
	}
	else
	{
		float t2 = std::clamp((float(now) - float(last_time_)) / info_.second_part_duration_, 0.0f, 1.0f);
		alpha_ = utils::lerp(1.0f, 0.0f, t2); //opération inverse : on veut que l'alpha diminue avec le temps
		if(t2 >= 1.0f)
		{
			second_part_finished_ = true;
		}
	}
}

std::size_t Fade::get_mesh_res_id() const
{
	return mesh_res_id_;
}

float Fade::get_alpha() const
{
	return alpha_;
}

bool Fade::is_finished() const
{
	return first_part_finished_ && second_part_finished_;
}