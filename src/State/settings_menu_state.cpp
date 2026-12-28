#include "settings_menu_state.h"

#include <iostream>

SettingsMenuState::SettingsMenuState(Game& game)
	: State(game)
{}

void SettingsMenuState::on_show()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON SHOW! (settings menu)\n";
}

void SettingsMenuState::on_hide()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON HIDE! (settings menu)\n";
}

void SettingsMenuState::display()
{
	//TODO : quoi mettre ?
}

void SettingsMenuState::update([[maybe_unused]] float delta_time)
{

}