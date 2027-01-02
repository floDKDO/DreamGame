#include "ui_manager.h"

UIManager::UIManager(const input::InputManager& input_manager)
	: input_manager_(input_manager), previous_selected_(nullptr), current_selected_(nullptr)
{

}

void UIManager::add_widget(UIWidget* widget)
{
	widgets_.push_back(widget);
	assign_neighbors_to_widgets(widgets_);
}

void UIManager::select_new_widget(UIWidget* widget)
{
	previous_selected_ = current_selected_;
	previous_selected_->set_selection_state(UIWidget::SelectionState::IDLE);

	current_selected_ = widget;
	current_selected_->set_selection_state(UIWidget::SelectionState::SELECTED);
}

UIWidget* get_best_neighbor(const UIWidget* widget, UIWidget* candidate, UIWidget* current_best)
{
	if(current_best == nullptr)
	{
		return candidate;
	}

	glm::vec2 widget_position = widget->get_transform().position_;
	glm::vec2 candidate_position = candidate->get_transform().position_;
	glm::vec2 current_best_position = current_best->get_transform().position_;

	float abs_pos_diff_candidate = std::abs(widget_position.x - candidate_position.x) + std::abs(widget_position.y - candidate_position.y);
	float abs_pos_diff_current_best = std::abs(widget_position.x - current_best_position.x) + std::abs(widget_position.y - current_best_position.y);

	if(abs_pos_diff_candidate < abs_pos_diff_current_best)
	{
		return candidate;
	}
	else
	{
		return current_best;
	}
}

void assign_neighbors_to_widgets(std::vector<UIWidget*>& widgets)
{
	for(UIWidget* widget : widgets)
	{
		glm::vec2 widget_position = widget->get_transform().position_;
		float widget_width = widget->get_transform().size_.x;
		float widget_height = widget->get_transform().size_.y;

		UIWidget* current_best_select_on_up = nullptr;
		UIWidget* current_best_select_on_down = nullptr;
		UIWidget* current_best_select_on_left = nullptr;
		UIWidget* current_best_select_on_right = nullptr;

		for(UIWidget* candidate : widgets)
		{
			if(candidate == widget)
			{
				continue;
			}

			glm::vec2 candidate_position = candidate->get_transform().position_;
			float candidate_width = candidate->get_transform().size_.x;
			float candidate_height = candidate->get_transform().size_.y;

			if(candidate_position.y + candidate_height <= widget_position.y) //le candidat est entièrement au-dessus du widget
			{
				current_best_select_on_up = get_best_neighbor(widget, candidate, current_best_select_on_up);
			}
			if(candidate_position.y >= widget_position.y + widget_height) //le candidat est entièrement en-dessous du widget
			{
				current_best_select_on_down = get_best_neighbor(widget, candidate, current_best_select_on_down);
			}
			if(candidate_position.x + candidate_width <= widget_position.x) //le candidat est entièrement à gauche du widget
			{
				current_best_select_on_left = get_best_neighbor(widget, candidate, current_best_select_on_left);
			}
			if(candidate_position.x >= widget_position.x + widget_width) //le candidat est entièrement à droite du widget
			{
				current_best_select_on_right = get_best_neighbor(widget, candidate, current_best_select_on_right);
			}
		}
		//Possiblement le même widget pour plusieurs direction (ex : le même widget voisin pour UP et LEFT) => pas un problème
		widget->set_neighboring_widgets(UIWidget::NeighboringWidgets{current_best_select_on_up, current_best_select_on_down, current_best_select_on_left, current_best_select_on_right});
	}
}

void UIManager::update(float delta_time)
{

}