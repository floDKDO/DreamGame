#include "title_screen_state.h"

#include <iostream>

TitleScreenState::TitleScreenState(const input::InputManager& input_manager, Backend& backend)
	: State(input_manager, backend)
{}

void TitleScreenState::on_show()
{
	//TODO : fondu
	std::cout << "ON SHOW! (title screen)\n";
}

void TitleScreenState::on_hide()
{
	//TODO : fondu
	std::cout << "ON HIDE! (title screen)\n";
}

void TitleScreenState::display()
{
	//TODO : quoi mettre ?
}

void TitleScreenState::update([[maybe_unused]] float delta_time)
{

}