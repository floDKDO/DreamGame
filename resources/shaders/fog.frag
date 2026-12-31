#version 450 core

in VertOut
{
	vec3 position_;
	vec3 normal_;
	vec2 texcoord_;
	vec4 color_;
} frag_in_;

out vec4 out_color_;

uniform sampler2D texture_sampler0_; //color buffer
uniform sampler2D texture_sampler1_; //depth buffer
uniform vec4 base_color_factor_;
uniform vec4 fog_color_;

float near_plane_ = 0.1;
float far_plane_ = 10.0;

float min_fog_distance_ = 0.1;
float max_fog_distance_ = 8.0;

//retourne une valeur qui appartient à [near_plane_, far_plane_]
float linearize_depth(float depth_value)
{
	float ndc_depth_value = depth_value * 2.0 - 1.0;
	return (2.0 * near_plane_ * far_plane_) / (far_plane_ + near_plane_ - ndc_depth_value * (far_plane_ - near_plane_));
}

void main()
{
	vec4 color_value = texture(texture_sampler0_, frag_in_.texcoord_);
	float depth_value = texture(texture_sampler1_, frag_in_.texcoord_).r; //appartient à [0.0, 1.0]
	float linearize_depth_value = linearize_depth(depth_value);
	float fog_factor = clamp((max_fog_distance_ - linearize_depth_value) / (max_fog_distance_ - min_fog_distance_), 0.0, 1.0);
	out_color_ = mix(fog_color_, base_color_factor_ * color_value, fog_factor);
}