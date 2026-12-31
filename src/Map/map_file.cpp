#include "map_file.h"
#include "Resource/resource_manager.h"
#include "Common/constants.h"
#include "Logging/logging.h"

#include <fstream>
#include <filesystem>
#include <iostream>


MapFile::MapFile(std::string_view map_file_path)
	: map_file_path_(map_file_path)
{
	open();
	gltf_to_map_format();
	add_models();
	add_cubemap();
}

std::string MapFile::get_map_name() const
{
	return std::string(map_data_["mapName"]);
}

std::string MapFile::get_map_music() const
{
	return std::string(map_data_["mapMusic"]);
}

void MapFile::open()
{
	std::filesystem::path path(map_file_path_);
	std::ifstream input_file(path);

	if(input_file.is_open())
	{
		gltf_data_ = json::parse(input_file, nullptr, false);

		if(gltf_data_.is_discarded())
		{
			gltf_data_ = json::object();
		}
	}
	else
	{
		logging::log("In MapFile::open(), the requested file was not found!", logging::Severity::WARNING);
	}
}

void MapFile::gltf_to_map_format()
{
	//copie des indices des root nodes dans un std::vector
	std::vector<int> root_node_indexes;
	json& scene = gltf_data_["scenes"][0];
	json& root_nodes_index = scene["nodes"];
	for(auto it = root_nodes_index.begin(); it != root_nodes_index.end(); ++it)
	{
		root_node_indexes.push_back(*it);
	}

	map_data_["models"] = {};
	map_data_["mapName"] = scene["name"];
	map_data_["mapMusic"] = "test.wav"; //TODO : hardcodé
	map_data_["mapSkybox"] = std::string(constants::cubemaps_path_) + "skybox/"; //TODO : hardcodé

	int j = 0;
	json& models = map_data_["models"];
	json& nodes = gltf_data_["nodes"];
	for(int i : root_node_indexes)
	{
		json& node = nodes[i];

		json model;
		model["instanceName"] = node["name"];
		model["modelFilename"] = node["extras"]["modelName"];

		if(node["translation"].is_null())
		{
			model["translation"] = json::array({0, 0, 0});
		}
		else
		{
			model["translation"] = node["translation"];
		}

		if(node["rotation"].is_null())
		{
			model["rotation"] = json::array({0, 0, 0, 1});
		}
		else
		{
			model["rotation"] = node["rotation"];
		}

		if(node["scale"].is_null())
		{
			model["scale"] = json::array({1, 1, 1});
		}
		else
		{
			model["scale"] = node["scale"];
		}

		if(node["extras"]["ambientSound"].is_null())
		{
			model["ambientSound"] = "";
		}
		else
		{
			model["ambientSound"] = node["extras"]["ambientSound"];
		}

		models[j] = model;
		j += 1;
	}

	//logging::log(map_data_.dump(2), logging::Severity::DEBUG);

	/*std::filesystem::path output_path(map_file_path_);
	std::string output_filename = output_path.stem().string() + ".map";
	std::ofstream output_file(output_filename);
	if(!output_file.is_open())
	{
		logging::log("In gltf_to_map_format(), the requested file was not found!", logging::Severity::WARNING);
		return;
	}
	output_file << output.dump(2);*/
}

void MapFile::add_models() const
{
	for(const auto& model : map_data_["models"].items())
	{
		json model_value = model.value();

		json translation = model_value["translation"];
		glm::vec3 translation_vec(translation[0], translation[1], translation[2]);

		json rotation = model_value["rotation"];
		glm::quat rotation_quat(rotation[3], rotation[0], rotation[1], rotation[2]);

		json scale = model_value["scale"];
		glm::vec3 scale_vec(scale[0], scale[1], scale[2]);

		Transform transform;
		transform.position_ = translation_vec;
		transform.rotation_ = rotation_quat;
		transform.scale_ = scale_vec;

		std::string model_filename = model_value["modelFilename"];
		std::string model_ambient_sound = model_value["ambientSound"];
		if(!model_ambient_sound.empty())
		{
			model_ambient_sound = std::string(constants::sounds_path_) + model_ambient_sound;
		}
		resource::add_model_instance(ModelInstance::Info{model_value["instanceName"], std::string(constants::models_path_) + model_filename, transform, model_ambient_sound});
	}
}

void MapFile::add_cubemap() const
{
	resource::add_mesh_cubemap(map_data_["mapSkybox"]);
}