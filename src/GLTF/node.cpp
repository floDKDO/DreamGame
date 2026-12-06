#include "node.h"
#include "Render/mesh.h"
#include "Resource/resource_manager.h"
#include "Common/utils.h"

#include <iostream>

namespace gltf
{

Node::Node(std::string_view name, const Info& node_info)
	: name_(name), node_info_(node_info), model_matrix_(compute_model_matrix())
{}

Renderable::RenderInfo Node::get_render_info() const
{
	return Renderable::RenderInfo{name_, get_model_matrix(), resource::get_mesh(node_info_.mesh_id_), resource::get_aabb_mesh(node_info_.aabb_info_.mesh_id_), true}; //TODO : hardcodé
}

glm::mat4 Node::compute_model_matrix() const
{
	glm::mat4 model_matrix = utils::get_model_matrix(node_info_.transform_, node_info_.parent_matrix_);

	/* Voici ce que dit la spécification de glTF : 
	"When a mesh primitive uses any triangle-based topology (i.e., triangles, triangle strip, or triangle fan), the determinant of the node’s global transform defines the winding order of that primitive. 
	If the determinant is a positive value, the winding order triangle faces is counterclockwise; in the opposite case, the winding order is clockwise."
	=> det(model_matrix) >= 0.0f -> CCW, det(model_matrix) < 0.0f -> CW */
	if(glm::determinant(model_matrix) < 0.0f)
	{
		//TODO : winding order
	}

	return model_matrix;
}

std::size_t Node::get_mesh_id() const
{
	return node_info_.mesh_id_;
}

std::size_t Node::get_aabb_mesh_id() const
{
	return node_info_.aabb_info_.mesh_id_;
}

glm::mat4 Node::get_model_matrix() const
{
	return model_matrix_;
}

glm::mat4 Node::get_parent_matrix() const
{
	return node_info_.parent_matrix_;
}

void Node::set_empty_node()
{
	node_info_.is_empty_node_ = true;
}

bool Node::is_empty_node() const
{
	return node_info_.is_empty_node_;
}

//TODO : à supprimer
void Node::render() const
{
	if(!node_info_.is_empty_node_)
	{
		if(const Mesh* mesh = resource::get_mesh(node_info_.mesh_id_); mesh != nullptr)
		{
			mesh->render();
		}

		if(node_info_.aabb_info_.mesh_id_ != constants::undefined_resource_id_)
		{
			if(const Mesh* aabb_mesh = resource::get_aabb_mesh(node_info_.aabb_info_.mesh_id_); aabb_mesh != nullptr)
			{
				aabb_mesh->render(GL_LINE); //affichage wireframe pour AABB
			}
		}
	}

	for(const std::unique_ptr<Node>& children_node : children_nodes_)
	{
		children_node->render();
	}
}

//TODO : nom plus clair que "true" ?
glm::vec3 Node::get_true_position(glm::vec3 position) const
{
	return glm::vec3(node_info_.parent_matrix_ * glm::vec4(position, 1.0f));
}

//TODO : nom plus clair que "true" ?
glm::quat Node::get_true_rotation(glm::quat rotation) const
{
	return glm::quat(node_info_.parent_matrix_ * glm::mat4_cast(rotation));
}

//TODO : nom plus clair que "true" ?
glm::vec3 Node::get_true_scale(glm::vec3 scale) const
{
	return glm::vec3(node_info_.parent_matrix_ * glm::vec4(scale, 1.0f));
}

void Node::add_child(std::unique_ptr<Node> child_node)
{
	children_nodes_.push_back(std::move(child_node));
}

std::string Node::get_name() const
{
	return name_;
}

std::vector<glm::vec3> Node::get_aabb_from_position(glm::mat4 model_instance_model_matrix) const
{
	AABB aabb = node_info_.aabb_info_.aabb_.value();
	std::vector<glm::vec3> aabb_points = aabb.get_corners();
	for(glm::vec3& v : aabb_points)
	{
		v = glm::vec3(glm::vec4(v, 1.0f) * model_instance_model_matrix);
	}
	glm::vec3 min_values(std::numeric_limits<float>::max());
	glm::vec3 max_values(std::numeric_limits<float>::lowest());

	for(const glm::vec3& aabb_point : aabb_points)
	{
		glm::vec3 world_position_attribute = glm::vec3(glm::vec4(aabb_point, 1.0f) * model_matrix_);
		min_values = glm::min(world_position_attribute, min_values);
		max_values = glm::max(world_position_attribute, max_values);
	}

	min_values += glm::vec3(model_instance_model_matrix * glm::vec4(get_true_position(node_info_.transform_.position_), 1.0f));
	max_values += glm::vec3(model_instance_model_matrix * glm::vec4(get_true_position(node_info_.transform_.position_), 1.0f));

	std::vector<glm::vec3> aabb_points_world
	{
		glm::vec3(max_values.x, min_values.y, min_values.z), //0 : bottom face, upper right
		glm::vec3(min_values.x, min_values.y, min_values.z), //1 : bottom face, upper left
		glm::vec3(max_values.x, min_values.y, max_values.z), //2 : bottom face, down right
		glm::vec3(min_values.x, min_values.y, max_values.z), //3 : bottom face, down left
		glm::vec3(max_values.x, max_values.y, min_values.z), //4 : top face, upper right
		glm::vec3(min_values.x, max_values.y, min_values.z), //5 : top face, upper left
		glm::vec3(max_values.x, max_values.y, max_values.z), //6 : top face, down right
		glm::vec3(min_values.x, max_values.y, max_values.z)  //7 : top face, down left
	};

	return aabb_points_world;
}

std::optional<AABB> Node::get_world_aabb(glm::mat4 model_instance_model_matrix) const
{
	if(!node_info_.aabb_info_.aabb_.has_value())
	{
		return std::nullopt;
	}
	else
	{
		return AABB(get_aabb_from_position(model_instance_model_matrix));
	}
}

const std::vector<std::unique_ptr<Node>>& Node::get_children_nodes() const
{
	return children_nodes_;
}

const glm::vec3& Node::get_position() const
{
	return node_info_.transform_.position_;
}

}