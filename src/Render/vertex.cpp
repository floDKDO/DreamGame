#include "vertex.h"
#include "../resources/shaders/common.glsl"

#include <iostream>

attribute::Info Vertex::get_attribute_info(attribute::Name attribute_name)
{
	if(attribute_name == attribute::Name::POSITION)
	{
		return attribute::Info{static_cast<GLuint>(POSITION_LOCATION_INDEX_), 3, GL_FALSE, offsetof(Vertex, position_)};
	}
	else if(attribute_name == attribute::Name::NORMAL)
	{
		return attribute::Info{static_cast<GLuint>(NORMAL_LOCATION_INDEX_), 3, GL_FALSE, offsetof(Vertex, normal_)};
	}
	else if(attribute_name == attribute::Name::TEXCOORD)
	{
		return attribute::Info{static_cast<GLuint>(TEXCOORD_LOCATION_INDEX_), 2, GL_FALSE, offsetof(Vertex, texcoord_)};
	}
	else //if(attribute_name == attribute::Name::COLOR) //if commenté pour retirer le warning "not all control paths return a value enum values" (on est assuré que le else s'exécute pour la valeur COLOR)
	{
		return attribute::Info{static_cast<GLuint>(COLOR_LOCATION_INDEX_), 4, GL_FALSE, offsetof(Vertex, color_)};
	}
}