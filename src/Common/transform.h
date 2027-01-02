#pragma once

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

struct Transform
{
	glm::vec3 position_ = glm::vec3(0.0f);
	glm::quat rotation_ = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
	glm::vec3 scale_ = glm::vec3(1.0f);
};

struct Transform2D
{
	glm::vec2 position_ = glm::vec2(0.0f); //TODO : normaliser dans le code les positions float (glm::vec2) et int (glm::ivec2)
	float angle_ = 0.0f;
	glm::vec2 size_ = glm::vec2(0.0f);
};