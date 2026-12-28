#pragma once

#include "state.h"

class SettingsMenuState : public State
{
	public:
		explicit SettingsMenuState(Game& game);
		void on_show() override;
		void on_hide() override;
		void display() override;
		void update([[maybe_unused]] float delta_time) override;

	private:
};