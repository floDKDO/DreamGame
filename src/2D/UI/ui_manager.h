#pragma once

#include "ui_widget.h"
#include "Input/input_manager.h"

class UIManager
{
	public:
		UIManager(const input::InputManager& input_manager);

		void add_widget(UIWidget* widget);
		void update(float delta_time);
		void handle_events(const SDL_Event& e);

	private:
		void select_new_widget(UIWidget* widget);
		void on_input_pressed(const SDL_Event& e);
		void on_input_released(const SDL_Event& e);

		void unselect_previous(UIWidget* widget, PointerEventData pointer_event_data); //TODO
		bool is_mouse_on_specific_widget(UIWidget* widget, PointerEventData pointer_event_data); //TODO

		const input::InputManager& input_manager_;

		bool is_mouse_left_button_held_down_;
		UIWidget* previous_selected_;
		UIWidget* current_selected_;

		std::vector<UIWidget*> widgets_;
};

UIWidget* get_best_neighbor(const UIWidget* widget, UIWidget* candidate, UIWidget* current_best);
void assign_neighbors_to_widgets(std::vector<UIWidget*>& widgets);