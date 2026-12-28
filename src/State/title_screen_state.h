#pragma once

#include "state.h"

class TitleScreenState : public State
{
	public:
		explicit TitleScreenState(Game& game);
		void on_show() override;
		void on_hide() override;
		void display() override;
		void update([[maybe_unused]] float delta_time) override;

	private:
};