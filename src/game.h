#pragma once

#include "Backend/backend.h"
#include "Input/input_manager.h"
#include "Render/renderer.h"
#include "2D/UI/ui_manager.h"

class Game
{
	public:
		Game();

		void run();
		void add_fade(Fade::Info fade_info);
		const input::InputManager& get_input_manager() const;
		Camera& get_camera(); //TODO : pas ouf que la méthode ne soit pas const

	private:
		void handle_events();
		void render();
		void update(float delta_time);
		void update_fps_count(Uint64& last_fps_refresh, unsigned int& frame_count_this_second) const;

		Backend backend_;
		input::InputManager input_manager_;
		Camera camera_;
		Renderer renderer_;
		//UIManager ui_manager_;
		bool running_;
};