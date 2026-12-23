#version 450 core

#include "common.glsl"

layout (location = POSITION_LOCATION_INDEX_) in vec3 position_attribute_;

out vec3 texcoord_;

layout(std140, binding = PROJECTION_BINDING_INDEX_) uniform ProjectionMatrix
{
	mat4 perspective_;
	mat4 orthographic_;
} projection_matrix_;

layout(std140, binding = CAMERA_BINDING_INDEX_) uniform Camera
{
	mat4 view_matrix_;
} camera_;

void main()
{
	mat4 view_matrix_without_translation = mat4(camera_.view_matrix_[0], camera_.view_matrix_[1], camera_.view_matrix_[2], vec4(0.0, 0.0, 0.0, 1.0)); //on retire la partie "translation" de la view_matrix (= la quatrième colonne de la matrice)
	gl_Position = projection_matrix_.perspective_ * view_matrix_without_translation * vec4(position_attribute_, 1.0);
	texcoord_ = position_attribute_;
}