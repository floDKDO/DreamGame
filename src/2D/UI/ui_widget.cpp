#include "ui_widget.h"

UIWidget::UIWidget(Transform2D transform, std::function<void([[maybe_unused]] UIWidget* widget)> callback_function)
	: state_(), neighboring_widgets_(), transform_(transform), callback_function_(callback_function)
{}

void UIWidget::on_pointer_up(PointerEventData pointer_event_data) //appeler la fonction de callback quand le bouton de la souris est relâché
{
	state_.selection_state_ = SelectionState::SELECTED;
	callback_function_(this);
	on_pointer_up_hook_end(pointer_event_data);
}

void UIWidget::on_pointer_down(PointerEventData pointer_event_data)
{
	state_.selection_state_ = SelectionState::PRESSED;
	on_pointer_down_hook_end(pointer_event_data);
}

void UIWidget::on_pointer_enter(PointerEventData pointer_event_data)
{
	state_.selection_state_ = SelectionState::SELECTED;
	on_pointer_enter_hook_end(pointer_event_data);
}

void UIWidget::on_pointer_exit(PointerEventData pointer_event_data)
{
	if(state_.selection_state_ == SelectionState::PRESSED /*&& pointer_on_ui_when_pointer_up_*/) //TODO : pour slider
	{
		state_.selection_state_ = SelectionState::SELECTED;
	}

	on_pointer_exit_hook_end(pointer_event_data);
}

void UIWidget::on_up_pressed()
{
	on_up_pressed_hook_end();
}

void UIWidget::on_down_pressed()
{
	on_down_pressed_hook_end();
}

void UIWidget::on_left_pressed()
{
	on_left_pressed_hook_end();
}

void UIWidget::on_right_pressed()
{
	on_right_pressed_hook_end();
}

void UIWidget::on_enter_pressed() //appeler la fonction de callback quand la touche du clavier ou de la manette est enfoncée
{
	state_.selection_state_ = SelectionState::PRESSED;
	callback_function_(this);
	on_enter_pressed_hook_end();
}

void UIWidget::on_up_released()
{
	on_up_released_hook_end();
}

void UIWidget::on_down_released()
{
	on_down_released_hook_end();
}

void UIWidget::on_left_released()
{
	on_left_released_hook_end();
}

void UIWidget::on_right_released()
{
	on_right_released_hook_end();
}

void UIWidget::on_enter_released()
{
	state_.selection_state_ = SelectionState::SELECTED;
	on_enter_released_hook_end();
}

Transform2D UIWidget::get_transform() const
{
	return transform_;
}

void UIWidget::set_neighboring_widgets(NeighboringWidgets neighboring_widgets)
{
	neighboring_widgets_ = neighboring_widgets;
}

void UIWidget::set_selection_state(SelectionState selection_state)
{
	state_.selection_state_ = selection_state;
}

void UIWidget::set_was_mouse_on_ui_before_drag_(bool value)
{
	state_.was_mouse_on_ui_before_drag_ = value;
}

void UIWidget::set_has_mouse_entered(bool value)
{
	state_.has_mouse_entered_ = value;
}

UIWidget::State UIWidget::get_state() const
{
	return state_;
}

UIWidget::NeighboringWidgets UIWidget::get_neighboring_widgets() const
{
	return neighboring_widgets_;
}