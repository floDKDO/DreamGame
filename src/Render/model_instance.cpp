#include "model_instance.h"
#include "Resource/resource_manager.h"
#include "OpenAL/source.h"
#include "Common/utils.h"

#include <iostream>

//TODO : ce commentaire a-t-il toujours du sens ?
//Attention : pour l'instant, si je construit un Model directement (sans passer par un MapFile), la transform indiquée dans le fichier glTF du Model ne sera pas prise en compte
//=> soit "Apply all transforms" sur Blender ou définir nous-même une Transform dans Model::Info
ModelInstance::ModelInstance(std::size_t model_res_id, Info model_instance_info)
	: model_res_id_(model_res_id), model_instance_info_(model_instance_info), model_matrix_(utils::get_model_matrix(model_instance_info.transform_)),
	ambient_sound_res_id_(model_instance_info.ambient_sound_path_.empty() ? constants::undef_res_id_ : resource::add_al_source(model_instance_info.ambient_sound_path_, true))
{
	set_translation(model_instance_info_.transform_.position_);
	set_rotation(model_instance_info_.transform_.rotation_);
	set_scale(model_instance_info_.transform_.scale_);

	if(ambient_sound_res_id_ != constants::undef_res_id_)
	{
		al::Source* source = resource::get_al_source(ambient_sound_res_id_);
		source->set_position(get_position());
		source->play();
	}
}

glm::mat4 ModelInstance::get_model_matrix() const
{
	return model_matrix_;
}

std::size_t ModelInstance::get_model_res_id() const
{
	return model_res_id_;
}

const glm::vec3& ModelInstance::get_position() const
{
	return model_instance_info_.transform_.position_;
	//return model_->get_position();
}

std::string ModelInstance::get_name() const
{
	return model_instance_info_.name_;
}

void ModelInstance::add_translation(glm::vec3 position)
{
	Transform& transform = model_instance_info_.transform_;
	transform.position_ += position;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::add_translation_x(float x)
{
	Transform& transform = model_instance_info_.transform_;
	transform.position_.x += x;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::add_translation_y(float y)
{
	Transform& transform = model_instance_info_.transform_;
	transform.position_.y += y;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::add_translation_z(float z)
{
	Transform& transform = model_instance_info_.transform_;
	transform.position_.z += z;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::set_translation(glm::vec3 position)
{
	Transform& transform = model_instance_info_.transform_;
	transform.position_ = position;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::add_rotation(glm::quat rotation)
{
	Transform& transform = model_instance_info_.transform_;
	transform.rotation_ += rotation;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::set_rotation(glm::quat rotation)
{
	Transform& transform = model_instance_info_.transform_;
	transform.rotation_ = rotation;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::add_scale(glm::vec3 scale)
{
	Transform& transform = model_instance_info_.transform_;
	transform.scale_ += scale;
	model_matrix_ = utils::get_model_matrix(transform);
}

void ModelInstance::set_scale(glm::vec3 scale)
{
	Transform& transform = model_instance_info_.transform_;
	transform.scale_ = scale;
	model_matrix_ = utils::get_model_matrix(transform);
}