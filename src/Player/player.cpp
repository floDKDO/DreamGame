#include "player.h"
#include "Collision/collision.h"
#include "Resource/resource_manager.h"
#include "Common/constants.h"

#include <iostream>

Player::Player(const input::InputManager& input_manager)
	: input_manager_(input_manager), model_instance_(nullptr)
{
	std::size_t player_model_instance_res_id = resource::add_model_instance(ModelInstance::Info{"Player", std::string(constants::models_path_) + "player.gltf"});
	model_instance_ = resource::get_model_instance(player_model_instance_res_id);
	model_instance_->add_translation_y(1.0f);
}

void Player::handle_collisions()
{
	gltf::Model* model_instance_model = resource::get_model(model_instance_->get_model_res_id());
	for(auto& [model_instance_res_id, model_instance] : resource::get_all_model_instances())
	{
		gltf::Model* model = resource::get_model(model_instance.get_model_res_id());
		if(model != model_instance_model)
		{
			if(std::optional<std::pair<glm::vec3, AABB>> collision_info = collision::detection(model->get_root_node(), model_instance_model->get_root_node(), model_instance.get_model_matrix(), model_instance_->get_model_matrix());
			collision_info.has_value())
			{
				collision::TranslationInfo translation_info = collision::response(collision_info.value(), model_instance_model->get_root_node(), model_instance_->get_model_matrix()); //TODO : deux derniers paramètres dupliqués avec collision::detection()
				if(translation_info.axis_ == collision::TranslationAxis::X)
				{
					model_instance_->add_translation_x(translation_info.value_);
				}
				else if(translation_info.axis_ == collision::TranslationAxis::Y)
				{
					model_instance_->add_translation_y(translation_info.value_);
				}
				else if(translation_info.axis_ == collision::TranslationAxis::Z)
				{
					model_instance_->add_translation_z(translation_info.value_);
				}
			}
		}
	}
}

void Player::update(float delta_time, glm::vec3 camera_forward, glm::vec3 camera_right)
{
	const float sensitivity = 7.5f;
	input::Info input_info = input_manager_.get_input_info();

	if(input_info.y_movement_intensity_ != 0.0f)
	{
		model_instance_->add_translation((input_info.y_movement_intensity_ * sensitivity * delta_time) * camera_forward);
	}

	if(input_info.x_movement_intensity_ != 0.0f)
	{
		model_instance_->add_translation((input_info.x_movement_intensity_ * sensitivity * delta_time) * camera_right);
	}

	//model_instance_->add_translation(glm::vec3(0.0f, -0.1f, 0.0f)); //gravité
	//model_instance_->rotate(glm::angleAxis(-glm::degrees(atan2((input_info.x_movement_intensity_ * sensitivity * delta_time)/* * camera_right.x*/, (input_info.y_movement_intensity_ * sensitivity * delta_time)/* * camera_forward.z*/)), glm::vec3(0.0f, 1.0f, 0.0f)));

	handle_collisions();
}

ModelInstance* Player::get_model_instance() const
{
	return model_instance_;
}