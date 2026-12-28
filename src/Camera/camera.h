#pragma once

#include "Input/input_manager.h"
#include "OpenGL/ubo.h"

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

class Camera
{
	public:
		explicit Camera(const input::InputManager& input_manager);

		void update(float delta_time);

		void set_target_position(glm::vec3 target_position);
		glm::vec3 get_camera_position() const;
		glm::vec3 get_camera_forward() const;
		glm::vec3 get_camera_right() const;
		glm::vec3 get_camera_up() const;
		glm::mat4 get_view_matrix() const;

	private:
		struct EulerAngles
		{
			static const float min_pitch_;
			static const float max_pitch_;

			//valeur des angles en degrés
			float pitch_ = 30.0f;
			float yaw_ = 0.0f;
			float roll_ = 0.0f; //inutilisé pour l'instant
		};

		glm::mat4 look_at(glm::vec3 camera_position, glm::vec3 camera_target_position, glm::vec3 up_vector) const;
		glm::vec3 compute_euler_angles(float delta_time);

		const input::InputManager& input_manager_;
		glm::vec3 target_position_;
		glm::vec3 camera_y_offset_;
		float distance_camera_target_;
		glm::vec3 camera_position_;
		glm::mat4 view_matrix_;
		EulerAngles euler_angles_;
		UBO ubo_camera_;
};