#pragma once

#include <glm/vec3.hpp>
#include <SDL3/SDL_stdinc.h>

class Fade
{
	public:
		struct Info
		{
			glm::vec3 color_ = glm::vec3(0.0f);
			float first_part_duration_ = 1000.0f;
			float second_part_duration_ = 1000.0f;
		};

		explicit Fade(Info info);

		void update([[maybe_unused]] float delta_time);
		std::size_t get_mesh_res_id() const;
		float get_alpha() const;
		bool is_finished() const;

	private:
		Info info_;
		std::size_t mesh_res_id_;
		bool init_;
		bool first_part_finished_;
		bool second_part_finished_;
		float alpha_;
		Uint64 last_time_;
};