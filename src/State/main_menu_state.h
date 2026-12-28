#pragma once

#include "state.h"

class MainMenuState : public State
{
	public:
		explicit MainMenuState(Game& game);
		void on_show() override;
		void on_hide() override;
		void display() override;
		void update([[maybe_unused]] float delta_time) override;

	private:
};