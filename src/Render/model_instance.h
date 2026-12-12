#pragma once

#include "Common/transform.h"

#include <string>

class ModelInstance
{
	public:
		struct Info
		{
			std::string name_;
			std::string path_;
			Transform transform_;
			std::string ambient_sound_path_;
		};

		ModelInstance(std::size_t model_res_id, Info model_instance_info);

		glm::mat4 get_model_matrix() const;
		std::size_t get_model_res_id() const;
		const glm::vec3& get_position() const; //retourne une référence car la position est utilisée en tant que membre (const ref) dans la classe Camera
		std::string get_name() const; //get name of root_node_

		void add_translation(glm::vec3 position);
		void add_translation_x(float x);
		void add_translation_y(float y);
		void add_translation_z(float z);

		void add_rotation(glm::quat rotation);
		void add_scale(glm::vec3 scale);

		void set_translation(glm::vec3 position);
		void set_rotation(glm::quat rotation);
		void set_scale(glm::vec3 scale);

	private:
		Info model_instance_info_;
		glm::mat4 model_matrix_;
		std::size_t model_res_id_;
		std::size_t ambient_sound_res_id_;
};