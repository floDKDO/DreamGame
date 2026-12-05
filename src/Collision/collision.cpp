#include "collision.h"

#include <iostream>

namespace collision
{

std::optional<std::pair<glm::vec3, AABB>> detection(const gltf::Node* map_node, const gltf::Node* player_node, glm::mat4 map_node_model_matrix, glm::mat4 player_model_matrix)
{
	if(!map_node->is_empty_node())
	{
		std::optional<AABB> map_node_aabb_optional = map_node->get_world_aabb(map_node_model_matrix);
		if(!map_node_aabb_optional.has_value())
		{
			return std::nullopt;
		}

		const AABB& map_node_aabb = map_node_aabb_optional.value();
		std::optional<AABB> player_node_aabb_optional = player_node->get_world_aabb(player_model_matrix);
		const AABB& player_node_aabb = player_node_aabb_optional.value(); //on part du principe que le joueur aura toujours un AABB

		if(player_node_aabb.intersection_with_aabb(map_node_aabb))
		{
			return std::make_pair(player_node_aabb.get_overlap_with_aabb(map_node_aabb), map_node_aabb);
		}
		else
		{
			return std::nullopt;
		}
	}

	for(const std::unique_ptr<gltf::Node>& child_node : map_node->get_children_nodes())
	{
		std::optional<std::pair<glm::vec3, AABB>> result = detection(child_node.get(), player_node, map_node_model_matrix, player_model_matrix);
		if(result.has_value())
		{
			return result;
		}
	}
	return std::nullopt;
}

TranslationInfo response(const std::pair<glm::vec3, AABB>& collision_info, const gltf::Node* player_node, glm::mat4 player_model_matrix)
{
	const AABB& map_node_aabb = collision_info.second;
	std::optional<AABB> player_node_aabb_optional = player_node->get_world_aabb(player_model_matrix);
	const AABB& player_node_aabb = player_node_aabb_optional.value(); //on part du principe que le joueur aura toujours un AABB

	glm::vec3 player_center = player_node_aabb.get_center();
	glm::vec3 map_node_center = map_node_aabb.get_center();
	glm::vec3 overlap = collision_info.first;
	TranslationInfo translation_info;

	//on cherche le plus petit overlap car on veut déplacer le joueur de la plus petite distance possible pour qu'il ne soit plus en collision avec le modèle
	if(overlap.x < overlap.y && overlap.x < overlap.z)
	{
		translation_info.axis_ = TranslationAxis::X;
		translation_info.value_ = (player_center.x < map_node_center.x) ? -overlap.x : overlap.x;
	}
	else if(overlap.y < overlap.z)
	{
		translation_info.axis_ = TranslationAxis::Y;
		translation_info.value_ = (player_center.y < map_node_center.y) ? -overlap.y : overlap.y;
	}
	else
	{
		translation_info.axis_ = TranslationAxis::Z;
		translation_info.value_ = (player_center.z < map_node_center.z) ? -overlap.z : overlap.z;
	}
	return translation_info;
}

}