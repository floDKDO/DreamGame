#include "game.h"
#include "State/state_machine.h"

//#include <imgui/imgui.h>
//#include <imgui/imgui_impl_sdl3.h>
//#include <imgui/imgui_impl_opengl3.h>

#include <iostream>

Game::Game()
	: backend_(), input_manager_(), camera_(input_manager_), renderer_(backend_, input_manager_, camera_), /*ui_manager_(input_manager_),*/ running_(true)
{
	create_all_states(*this);
}

void Game::run()
{
	Uint64 begin_current_frame = 0; //en ms
	Uint64 last_frame = 0;          //en ms
	float  delta_time = 0;          //en secondes
	Uint64 last_fps_refresh = 0;    //en ms
	unsigned int frame_count_this_second = 0; //nombre de frames par seconde

	while(running_)
	{
		begin_current_frame = SDL_GetTicks();
		delta_time = (float(begin_current_frame) - float(last_frame)) / 1000.0f; //conversion en secondes

		handle_events();

		//TODO
		////////////////////////////////////////////////////////////////////////////////////////
		//ImGui_ImplOpenGL3_NewFrame();
		//ImGui_ImplSDL3_NewFrame();
		//ImGui::NewFrame();
		//ImGui::ShowDemoWindow(); // Show demo window! :)
		////////////////////////////////////////////////////////////////////////////////////////

		update(delta_time);

		backend_.begin_frame();
		render();
		backend_.end_frame();

		update_fps_count(last_fps_refresh, frame_count_this_second);
		last_frame = begin_current_frame;
	}
}

void Game::handle_events()
{
	SDL_Event e;
	while(SDL_PollEvent(&e))
	{
		switch(e.type)
		{
			case SDL_EVENT_KEY_DOWN:
				if(e.key.key == SDLK_ESCAPE)
				{
					running_ = false;
				}
				break;

			case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
				running_ = false;
				break;

			default:
				break;
		}
		backend_.handle_events(e);
		input_manager_.handle_events(e);
		//ui_manager_.handle_events(e);
		renderer_.handle_events(e); //TODO : à supprimer

		////////////////////////////////////////////////////////////////////////////////////////
		//ImGui_ImplSDL3_ProcessEvent(&e); //TODO
		////////////////////////////////////////////////////////////////////////////////////////
	}
}

void Game::add_fade(Fade::Info fade_info)
{
	renderer_.add_fade(fade_info);
}

const input::InputManager& Game::get_input_manager() const
{
	return input_manager_;
}

Camera& Game::get_camera()
{
	return camera_;
}

void Game::render()
{
	renderer_.render();

	//TODO
	////////////////////////////////////////////////////////////////////////////////////////
	//ImGui::Render();
	//ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	////////////////////////////////////////////////////////////////////////////////////////
}

void Game::update_fps_count(Uint64& last_fps_refresh, unsigned int& frame_count_this_second) const
{
	frame_count_this_second += 1;
	if(SDL_GetTicks() >= last_fps_refresh + 1000) //tester une fois par seconde pour obtenir des frames par seconde
	{
		backend_.update_window_fps(frame_count_this_second);
		last_fps_refresh = SDL_GetTicks();
		frame_count_this_second = 0;
	}
}

void Game::update(float delta_time)
{
	input_manager_.update(delta_time);
	camera_.update(delta_time);
	renderer_.update(delta_time);
	get_current_state()->update(delta_time);

	//ui_manager_.update(delta_time); //TODO
}