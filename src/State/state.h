#pragma once

#include "game.h"

class State
{
	public:
		virtual ~State() = default;
		virtual void on_show() = 0;
		virtual void on_hide() = 0;
		virtual void display() = 0;
		virtual void update(float delta_time) = 0;
	
	protected:
		explicit State(Game& game);

		Game& game_;

	private:
};