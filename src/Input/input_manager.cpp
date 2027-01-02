#include "input_manager.h"

#include <iostream>

namespace input
{

InputManager::InputManager()
	: active_device_(ActiveDevice::MOUSE_KEYBOARD)
{}

bool InputManager::is_input_active(Info input_info) const
{
	return input_info.x_movement_intensity_ != 0.0f || input_info.y_movement_intensity_ != 0.0f || input_info.x_rotation_intensity_ != 0.0f || input_info.y_rotation_intensity_ != 0.0f;
}

void InputManager::handle_events(const SDL_Event& e)
{
	mouse_keyboard_input_.handle_events(e);
	gamepad_input_.handle_events(e);
}

void InputManager::update(float delta_time)
{
	mouse_keyboard_input_.update(delta_time);
	gamepad_input_.update(delta_time);

	if(is_input_active(gamepad_input_.get_input_info()))
	{
		active_device_ = ActiveDevice::GAMEPAD;
		//std::cout << "GAMEPAD IS ACTIVE!\n";
	}
	else if(is_input_active(mouse_keyboard_input_.get_input_info()))
	{
		active_device_ = ActiveDevice::MOUSE_KEYBOARD;
		//std::cout << "MOUSE/KEYBOARD IS ACTIVE!\n";
	}

	if(active_device_ == ActiveDevice::GAMEPAD)
	{
		//std::cout << "GAMEPAD IS ACTIVE! ";
		input_info_ = gamepad_input_.get_input_info();
	}
	else if(active_device_ == ActiveDevice::MOUSE_KEYBOARD)
	{
		//std::cout << "MOUSE/KEYBOARD IS ACTIVE! ";
		input_info_ = mouse_keyboard_input_.get_input_info();
	}

	//std::cout << "=> x: " << input_info_.x_movement_intensity_ << ", y: " << input_info_.y_movement_intensity_ << ", rotation_x: " << input_info_.x_rotation_intensity_ << ", rotation_y: " << input_info_.y_rotation_intensity_ << std::endl;
}

Info InputManager::get_input_info() const
{
	return input_info_;
}

bool InputManager::is_interacting() const
{
	if(gamepad_input_.cross_pressed_ || (mouse_keyboard_input_.space_pressed_ || mouse_keyboard_input_.left_click_pressed_)) //TODO : mettre la touche Entrée aussi ?
	{
		return true;
	}
	else
	{
		return false;
	}
}

glm::ivec2 InputManager::get_mouse_pointer_position() const
{
	return mouse_keyboard_input_.mouse_pointer_position_; //TODO : pas ouf (mieux encapsuler)
}

}