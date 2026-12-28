#include "main_menu_state.h"

#include <iostream>

MainMenuState::MainMenuState(Game& game)
	: State(game)
{}

void MainMenuState::on_show()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON SHOW! (main menu)\n";
}

void MainMenuState::on_hide()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON HIDE! (main menu)\n";
}

void MainMenuState::display()
{
	//TODO : quoi mettre ?
}

void MainMenuState::update([[maybe_unused]] float delta_time)
{

}