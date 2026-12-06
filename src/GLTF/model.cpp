#include "model.h"

#include <iostream>

namespace gltf
{

//Attention : pour l'instant, si je construit un Model directement (sans passer par un MapFile), la transform indiquée dans le fichier glTF du Model ne sera pas prise en compte
//=> soit "Apply all transforms" sur Blender ou définir nous-même une Transform dans Model::Info
/*Model::Model(Info model_info)
	: model_info_(model_info), gltf_file_(model_info.path_), root_node_(gltf_file_.get_root_node()),
	ambient_sound_id_(model_info.ambient_sound_path_.empty() ? constants::undefined_resource_id_ : resource::add_al_source(model_info.ambient_sound_path_, true)),
	model_matrix_(utils::get_model_matrix(glm::mat4(1.0f), model_info.transform_))
{
	set_translation(model_info.transform_.position_);
	set_rotation(model_info.transform_.rotation_);
	set_scale(model_info.transform_.scale_);

	if(ambient_sound_id_ != constants::undefined_resource_id_)
	{
		al::Source* source = resource::get_al_source(ambient_sound_id_);
		source->set_position(get_position());
		source->play();
	}
}*/

Model::Model(std::unique_ptr<gltf::Node> root_node)
	: root_node_(std::move(root_node))
{}

//TODO : à supprimer
void Model::render()
{
	/*if(get_name() == "Light source") //TODO : hardcodé
	{
		if(ShaderProgram* shader_program = resource::bind_shader("Phong"); shader_program != nullptr)
		{
			shader_program->set_uniform_3f("light_position_", get_position());
			shader_program->set_uniform_3fv("light_positions_[0]", 1, get_position());
		}
	}
	if(get_name() == "Light source.001") //TODO : hardcodé
	{
		if(ShaderProgram* shader_program = resource::bind_shader("Phong"); shader_program != nullptr)
		{
			shader_program->set_uniform_3f("light_position2_", get_position());
			shader_program->set_uniform_3fv("light_positions_[1]", 1, get_position());
		}
	}
	if(get_name() == "Light source.002") //TODO : hardcodé
	{
		if(ShaderProgram* shader_program = resource::bind_shader("Phong"); shader_program != nullptr)
		{
			shader_program->set_uniform_3f("light_position3_", get_position());
			shader_program->set_uniform_3fv("light_positions_[2]", 1, get_position());
		}
	}*/
	root_node_->render();
}

/*std::string Model::get_name() const
{
	return model_info_.name_;
}*/

const gltf::Node* Model::get_root_node() const
{
	return root_node_.get();
}

}