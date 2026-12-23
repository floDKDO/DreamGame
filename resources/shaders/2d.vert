#version 450 core

#include "common.glsl"

layout (location = 0) in vec3 position_attribute_;
layout (location = 1) in vec3 normal_attribute_;
layout (location = 2) in vec2 texcoord_attribute_;
layout (location = 3) in vec4 color_attribute_;

out VertOut
{
	vec3 position_;
	vec3 normal_;
	vec2 texcoord_;
	vec4 color_;
} vert_out_;

uniform mat4 model_matrix_;

layout(std140, binding = PROJECTION_BINDING_INDEX_) uniform ProjectionMatrix
{
	mat4 perspective_;
	mat4 orthographic_;
} projection_matrix_;

void main()
{
	gl_Position = projection_matrix_.orthographic_ * model_matrix_ * vec4(position_attribute_, 1.0);
	vert_out_.position_ = position_attribute_;
	vert_out_.normal_ = normal_attribute_;
	vert_out_.texcoord_ = texcoord_attribute_;
    vert_out_.color_ = color_attribute_;
}