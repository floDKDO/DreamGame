#pragma once

#include "Input/pointer_event_data.h"
#include "Common/transform.h"

#include <functional>

class UIWidget
{
	public:
		enum class SelectionState
		{
			IDLE,
			SELECTED,
			PRESSED
		};

		struct State
		{
			SelectionState selection_state_ = SelectionState::IDLE;
			bool has_keyboard_focus_ = false; //TODO : utiliser cette convention pour les bool
			bool has_mouse_entered_ = false;
			bool was_mouse_on_ui_before_drag_ = false;
		};

		struct NeighboringWidgets
		{
			UIWidget* select_on_up_ = nullptr;
			UIWidget* select_on_down_ = nullptr;
			UIWidget* select_on_left_ = nullptr;
			UIWidget* select_on_right_ = nullptr;
		};

		virtual ~UIWidget() = default;

		virtual void on_pointer_up(PointerEventData pointer_event_data);
		virtual void on_pointer_up_hook_end([[maybe_unused]] PointerEventData pointer_event_data) {}

		virtual void on_pointer_down(PointerEventData pointer_event_data);
		virtual void on_pointer_down_hook_end([[maybe_unused]] PointerEventData pointer_event_data) {}

		virtual void on_pointer_enter(PointerEventData pointer_event_data);
		virtual void on_pointer_enter_hook_end([[maybe_unused]] PointerEventData pointer_event_data) {}

		virtual void on_pointer_exit(PointerEventData pointer_event_data);
		virtual void on_pointer_exit_hook_end([[maybe_unused]] PointerEventData pointer_event_data) {}

		virtual void on_drag([[maybe_unused]] PointerEventData pointer_event_data) {}

		virtual void on_up_pressed();
		virtual void on_up_pressed_hook_end() {}

		virtual void on_down_pressed();
		virtual void on_down_pressed_hook_end() {}

		virtual void on_left_pressed();
		virtual void on_left_pressed_hook_end() {}

		virtual void on_right_pressed();
		virtual void on_right_pressed_hook_end() {}

		virtual void on_enter_pressed();
		virtual void on_enter_pressed_hook_end() {}

		virtual void on_up_released();
		virtual void on_up_released_hook_end() {}

		virtual void on_down_released();
		virtual void on_down_released_hook_end() {}

		virtual void on_left_released();
		virtual void on_left_released_hook_end() {}

		virtual void on_right_released();
		virtual void on_right_released_hook_end() {}

		virtual void on_enter_released();
		virtual void on_enter_released_hook_end() {}

		Transform2D get_transform() const;
		void set_neighboring_widgets(NeighboringWidgets neighboring_widgets);
		void set_selection_state(SelectionState selection_state);
		void set_was_mouse_on_ui_before_drag_(bool value);
		void set_has_mouse_entered(bool value);
		State get_state() const;
		NeighboringWidgets get_neighboring_widgets() const;

	protected:
		UIWidget(Transform2D transform, std::function<void([[maybe_unused]] UIWidget* widget)> callback_function);

		State state_;
		NeighboringWidgets neighboring_widgets_;
		Transform2D transform_;
		//bool pointer_was_on_ui_when_pointer_up_; //TODO : pour slider
		std::function<void([[maybe_unused]] UIWidget* widget)> callback_function_; //TODO : utiliser des lambdas et pas std::bind

	private:
};