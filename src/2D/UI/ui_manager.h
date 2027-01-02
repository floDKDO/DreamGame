#pragma once

#include "ui_widget.h"
#include "Input/input_manager.h"

class UIManager
{
	public:
		UIManager(const input::InputManager& input_manager);

		void add_widget(UIWidget* widget);
		void update(float delta_time);

	private:
		void select_new_widget(UIWidget* widget);

		const input::InputManager& input_manager_;

		UIWidget* previous_selected_;
		UIWidget* current_selected_;

		std::vector<UIWidget*> widgets_;
};

UIWidget* get_best_neighbor(const UIWidget* widget, UIWidget* candidate, UIWidget* current_best);
void assign_neighbors_to_widgets(std::vector<UIWidget*>& widgets);