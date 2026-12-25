#include <glm/vec4.hpp>
#include <string>

struct Material
{
	std::string name_; //id unique
	std::string alpha_mode_ = "OPAQUE"; //"OPAQUE", "MASK" ou "BLEND"
	glm::vec4 base_color_factor_ = glm::vec4(1.0f);
	std::size_t texture_res_id_ = constants::undef_res_id_;
	//int32_t texcoord_gltf_index_ = -1; //baseColorTexture
};