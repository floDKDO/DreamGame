#version 450 core

in VertOut
{
	vec3 position_;
	vec3 normal_;
	vec2 texcoord_;
	vec4 color_;
} frag_in_;

out vec4 out_color_;

uniform float alpha_ = 0.0f;

void main()
{ 
    out_color_ = vec4(frag_in_.color_.xyz, alpha_);
}