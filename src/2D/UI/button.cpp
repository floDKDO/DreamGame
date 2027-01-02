#include "button.h"

Button::Button(Info info, Transform2D transform, std::function<void(UIWidget* widget)> callback_function)
	: UIWidget(transform, callback_function), info_(info), image_(info.image_path_), text_(info.text_)
{
	image_.set_size(transform.size_);
	image_.set_position(transform.position_);

	glm::vec2 image_position = image_.get_position();
	float text_x = image_position.x + image_.get_width() / 2 - text_.get_width() / 2;
	float text_y = image_position.y + image_.get_height() / 2 - text_.get_height() / 2;
	text_.set_position(glm::vec2(text_x, text_y));
}

const Image& Button::get_button_image() const
{
	return image_;
}

const Text& Button::get_button_text() const
{
	return text_;
}