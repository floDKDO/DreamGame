#include "ui_manager.h"

#include <SDL3/SDL.h>
#include <iostream>

UIManager::UIManager(const input::InputManager& input_manager)
	: input_manager_(input_manager), is_mouse_left_button_held_down_(false), previous_selected_(nullptr), current_selected_(nullptr)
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

void UIManager::unselect_previous(UIWidget* widget, PointerEventData pointer_event_data)
{
	if(is_mouse_on_specific_widget(widget, pointer_event_data))
	{
		if(current_selected_ != widget && !is_mouse_left_button_held_down_)
		{
			previous_selected_ = current_selected_;
			previous_selected_->set_selection_state(UIWidget::SelectionState::IDLE);
			current_selected_ = widget;
		}
	}
}

bool UIManager::is_mouse_on_specific_widget(UIWidget* widget, PointerEventData pointer_event_data)
{
	//TODO : tester si widget vaut nullptr
	glm::vec2 widget_position = widget->get_transform().position_;
	float widget_width = widget->get_transform().size_.x;
	float widget_height = widget->get_transform().size_.y;

	//TODO : ne pas utiliser la SDL pour ça !
	SDL_Point point;
	point.x = pointer_event_data.pointer_position_.x;
	point.y = pointer_event_data.pointer_position_.y;
	SDL_Rect rect;
	rect.x = int(widget_position.x);
	rect.y = int(widget_position.y);
	rect.w = int(widget_width);
	rect.h = int(widget_height);
	return SDL_PointInRect(&point, &rect);
}

void UIManager::on_input_pressed(const SDL_Event& e)
{
	if((e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_UP)
			|| (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_UP))
	{
		current_selected_->on_up_pressed();
		if(!current_selected_->get_state().has_keyboard_focus_ && current_selected_->get_neighboring_widgets().select_on_up_ != nullptr)
		{
			select_new_widget(current_selected_->get_neighboring_widgets().select_on_up_);
		}
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_DOWN)
		 || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_DOWN))
	{
		current_selected_->on_down_pressed();
		if(!current_selected_->get_state().has_keyboard_focus_ && current_selected_->get_neighboring_widgets().select_on_down_ != nullptr)
		{
			select_new_widget(current_selected_->get_neighboring_widgets().select_on_down_);
		}
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_LEFT)
		 || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_LEFT))
	{
		current_selected_->on_left_pressed();
		if(!current_selected_->get_state().has_keyboard_focus_ && current_selected_->get_neighboring_widgets().select_on_left_ != nullptr)
		{
			select_new_widget(current_selected_->get_neighboring_widgets().select_on_left_);
		}
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_RIGHT)
		 || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_RIGHT))
	{
		current_selected_->on_right_pressed();
		if(!current_selected_->get_state().has_keyboard_focus_ && current_selected_->get_neighboring_widgets().select_on_right_ != nullptr)
		{
			select_new_widget(current_selected_->get_neighboring_widgets().select_on_right_);
		}
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH)
		 || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_RETURN))
	{
		current_selected_->on_enter_pressed();
	}
}

void UIManager::on_input_released(const SDL_Event& e)
{
	if((e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_UP)
			|| (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_UP))
	{
		current_selected_->on_up_released();
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_DOWN)
		 || (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_DOWN))
	{
		current_selected_->on_down_released();
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_LEFT)
		 || (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_LEFT))
	{
		current_selected_->on_left_released();
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_RIGHT)
		 || (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_RIGHT))
	{
		current_selected_->on_right_released();
	}
	else if((e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH)
		 || (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_RETURN))
	{
		current_selected_->on_enter_released();
	}
}

void UIManager::update(float delta_time)
{
	if(current_selected_ == nullptr)
	{
		if(widgets_.size() > 0)
		{
			current_selected_ = widgets_[0]; //TODO : dégeulasse
		}
	}
	else
	{
		//std::cout << current_selected_->get_transform().position_.x << std::endl;
	}
}

void UIManager::handle_events(const SDL_Event& e)
{
	for(UIWidget* widget : widgets_)
	{
		if(e.type == SDL_EVENT_MOUSE_MOTION)
		{
			PointerEventData pointer_event_data = {MouseButton::LEFT, glm::ivec2(e.motion.x, e.motion.y)};
			unselect_previous(widget, pointer_event_data);
		}
	}

	switch(e.type)
	{
		case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
		case SDL_EVENT_KEY_DOWN:
			on_input_pressed(e);
			break;

		case SDL_EVENT_GAMEPAD_BUTTON_UP:
		case SDL_EVENT_KEY_UP:
			on_input_released(e);
			break;

		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			if(e.button.button == SDL_BUTTON_LEFT)
			{
				PointerEventData pointer_event_data = {MouseButton::LEFT, glm::ivec2(e.motion.x, e.motion.y)};
				if(is_mouse_on_specific_widget(current_selected_, pointer_event_data) && !is_mouse_left_button_held_down_)
				{
					is_mouse_left_button_held_down_ = true;
					current_selected_->set_was_mouse_on_ui_before_drag_(true);
					current_selected_->on_pointer_down(pointer_event_data);
				}
			}
			break;

		case SDL_EVENT_MOUSE_BUTTON_UP:
			if(e.button.button == SDL_BUTTON_LEFT)
			{
				PointerEventData pointer_event_data = {MouseButton::LEFT, glm::ivec2(e.motion.x, e.motion.y)};

				if(is_mouse_left_button_held_down_ && (current_selected_->get_state().selection_state_ == UIWidget::SelectionState::SELECTED || current_selected_->get_state().selection_state_ == UIWidget::SelectionState::PRESSED)) //cas "state == State::SELECTED" uniquement pour pouvoir bouger la poignée du Slider sans que la souris soit sur la poignée
				{
					is_mouse_left_button_held_down_ = false;
					//TODO
					if(/*(current_selected_->pointer_on_ui_when_pointer_up_ &&*/ is_mouse_on_specific_widget(current_selected_, pointer_event_data)) //first condition: the callback function is called only if the pointer is on the UI when it is released/up
					/*|| !current_selected_->pointer_on_ui_when_pointer_up_)*/ //second conditon: the callback function is called even if the pointer is not on the UI when it is released/up
					{
						current_selected_->on_pointer_up(pointer_event_data);
						current_selected_->set_was_mouse_on_ui_before_drag_(false);
					}
				}
			}
			break;

		case SDL_EVENT_MOUSE_MOTION:
		{
			PointerEventData pointer_event_data = {MouseButton::NO_BUTTON, glm::ivec2(e.motion.x, e.motion.y)};
			if(is_mouse_on_specific_widget(current_selected_, pointer_event_data))
			{
				current_selected_->set_has_mouse_entered(true);
				if(!is_mouse_left_button_held_down_ && current_selected_->get_state().selection_state_ == UIWidget::SelectionState::IDLE)
				{
					current_selected_->on_pointer_enter(pointer_event_data);
				}
			}
			else
			{
				if(current_selected_->get_state().has_mouse_entered_)
				{
					current_selected_->set_has_mouse_entered(false);
					current_selected_->on_pointer_exit(pointer_event_data);
				}
			}

			if(is_mouse_left_button_held_down_ && current_selected_->get_state().was_mouse_on_ui_before_drag_)
			{
				current_selected_->on_drag(pointer_event_data);
			}
		}
		break;

		default:
			break;
	}
}