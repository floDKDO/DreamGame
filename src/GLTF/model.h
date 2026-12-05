#pragma once

#include "glTF/node.h"

namespace gltf
{

class Model
{
	public:
		/*struct Info
		{
			std::string name_;
			std::string path_;
			Transform transform_;
			std::string ambient_sound_path_;
		};*/

		//explicit Model(Info model_info);
		explicit Model(std::unique_ptr<gltf::Node> root_node);

		void render(); //TODO : à supprimer

		//std::string get_name() const; //get name of root_node_
		const gltf::Node* get_root_node() const;

	private:
		//Info model_info_;
		std::unique_ptr<gltf::Node> root_node_;
		//std::size_t ambient_sound_id_;
};

}