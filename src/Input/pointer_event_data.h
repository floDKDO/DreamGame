#pragma once

#include <glm/vec2.hpp>

//TODO : à utiliser dans les autres fichiers du dossier Input/

enum class MouseButton
{
	NO_BUTTON,
	LEFT,
	RIGHT,
	MIDDLE
};

struct PointerEventData
{
	MouseButton mouse_button_;
	glm::ivec2 pointer_position_;
};