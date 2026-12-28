#include "pending_fades.h"

PendingFades::PendingFades()
	: current_fade_index_(0ULL)
{}

Fade& PendingFades::get_current_fade()
{
	return pending_fades_[current_fade_index_];
}

void PendingFades::add_fade(Fade::Info fade_info)
{
	pending_fades_.push_back(Fade(fade_info));
}

bool PendingFades::is_fading() const
{
	return pending_fades_.size() > 0;
}

bool PendingFades::iteration_condition() const
{
	return (pending_fades_.size() > 0 && current_fade_index_ < pending_fades_.size());
}

void PendingFades::next_iteration()
{
	current_fade_index_ += 1;
	if(current_fade_index_ == pending_fades_.size())
	{
		current_fade_index_ = 0;
		pending_fades_.clear();
	}
}