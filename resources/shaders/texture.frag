#version 450 core

in VertOut
{
	vec3 position_;
	vec3 normal_;
	vec2 texcoord_;
	vec4 color_;
} frag_in_;

out vec4 out_color_;

uniform sampler2D texture_sampler0_;
uniform vec4 base_color_factor_;

void main()
{
	vec4 texture_color = texture(texture_sampler0_, frag_in_.texcoord_);
	if(texture_color.a < 0.1)
	{
		discard;
	}

	out_color_ = base_color_factor_ * frag_in_.color_ * texture_color;
}