#pragma once

#include "glTF/node.h"

namespace gltf
{

class Model
{
	public:
		explicit Model(std::unique_ptr<gltf::Node> root_node);

		const gltf::Node* get_root_node() const;

	private:
		std::unique_ptr<gltf::Node> root_node_;
};

}