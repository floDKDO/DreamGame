#pragma once

#include "state.h"
#include "Render/model_instance.h"
#include "Map/map_file.h"
#include "Player/player.h"

class InGameState : public State
{
	public:
		explicit InGameState(Game& game);
		void on_show() override;
		void on_hide() override;
		void display() override;
		void update([[maybe_unused]] float delta_time) override;

	private:
		Player player_;
		MapFile test_map_;
		ModelInstance* gizmo_;
};