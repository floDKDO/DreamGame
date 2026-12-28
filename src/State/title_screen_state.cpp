#include "title_screen_state.h"

#include <iostream>

TitleScreenState::TitleScreenState(Game& game)
	: State(game)
{}

void TitleScreenState::on_show()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON SHOW! (title screen)\n";
}

void TitleScreenState::on_hide()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON HIDE! (title screen)\n";
}

void TitleScreenState::display()
{
	//TODO : quoi mettre ?
}

void TitleScreenState::update([[maybe_unused]] float delta_time)
{

}