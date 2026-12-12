#pragma once

#include "state.h"
#include "Resource/model_instance.h"
#include "Map/map_file.h"
#include "Player/player.h"
#include "Render/renderer.h"

class Mesh;
class ShaderProgram;

class InGameState : public State
{
	public:
		InGameState(const input::InputManager& input_manager, Backend& backend);
		void on_show() override;
		void on_hide() override;
		void display() override;
		void update([[maybe_unused]] float delta_time) override;

	private:
		Renderer renderer_; //TODO : placer dans Game ?
		Player player_;
		Camera camera_;
		MapFile test_map_;
		ModelInstance* gizmo_;
};