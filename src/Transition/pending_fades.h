#pragma once

#include "fade.h"

#include <vector>

class PendingFades
{
	public:
		PendingFades();

		Fade& get_current_fade();
		void add_fade(Fade::Info fade_info);
		bool is_fading() const;
		bool iteration_condition() const;
		void next_iteration();

	private:
		std::vector<Fade> pending_fades_;
		std::size_t current_fade_index_;
};