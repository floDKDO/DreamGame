#include "model.h"

#include <iostream>

namespace gltf
{

Model::Model(std::unique_ptr<gltf::Node> root_node)
	: root_node_(std::move(root_node))
{}

const gltf::Node* Model::get_root_node() const
{
	return root_node_.get();
}

}