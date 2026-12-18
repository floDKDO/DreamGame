#pragma once

#include "Render/model_instance.h"
#include "Input/input_manager.h"

class Player
{
	public:
		explicit Player(const input::InputManager& input_manager);

		void update(float delta_time, glm::vec3 camera_forward, glm::vec3 camera_right);
		ModelInstance* get_model_instance() const;

	private:
		void handle_collisions();

		const input::InputManager& input_manager_;
		ModelInstance* model_instance_;
};