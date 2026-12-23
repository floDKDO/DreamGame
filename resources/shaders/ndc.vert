#version 450 core

#include "common.glsl"

layout (location = POSITION_LOCATION_INDEX_) in vec3 position_attribute_;
layout (location = NORMAL_LOCATION_INDEX_ ) in vec3 normal_attribute_;
layout (location = TEXCOORD_LOCATION_INDEX_) in vec2 texcoord_attribute_;
layout (location = COLOR_LOCATION_INDEX_) in vec4 color_attribute_;

out VertOut
{
	vec3 position_;
	vec3 normal_;
	vec2 texcoord_;
	vec4 color_;
} vert_out_;

void main()
{
    gl_Position = vec4(position_attribute_, 1.0);
	
	vert_out_.position_ = position_attribute_;
	vert_out_.normal_ = normal_attribute_;
	vert_out_.texcoord_ = texcoord_attribute_;
    vert_out_.color_ = color_attribute_;
}  