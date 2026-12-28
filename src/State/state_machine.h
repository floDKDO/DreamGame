#pragma once

#include "state.h"

#include <iostream> //pour les classes enfants (debug)

enum class StateId
{
	TITLE_SCREEN,
	MAIN_MENU,
	SETTINGS_MENU,
	IN_GAME
};

void create_all_states(Game& game);
void push_state(StateId state_id);
void pop_state();
State* get_current_state();