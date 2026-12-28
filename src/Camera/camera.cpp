#include "camera.h"
#include "../resources/shaders/common.glsl"

#include <algorithm>
#include <iostream>

const float Camera::EulerAngles::min_pitch_ = -25.0f;
const float Camera::EulerAngles::max_pitch_ = 40.0f;

//glm::vec3 camera_front = glm::vec3(0.0f, 0.0f, -1.0f);

Camera::Camera(const input::InputManager& input_manager)
	: input_manager_(input_manager), 
	target_position_(glm::vec3(0.0f)), camera_y_offset_(0.0f, 2.5f, 0.0f), distance_camera_target_(7.0f), //TODO : hardcodés
	camera_position_(glm::vec3(0.0f)), //la position de la caméra sera automatiquement modifiée dans la fonction update() donc on peut la mettre à 0 ici
	view_matrix_(1.0f),
	euler_angles_(), ubo_camera_(CAMERA_BINDING_INDEX_, sizeof(glm::mat4))
{
	ubo_camera_.set_uniform_variable(view_matrix_, 0);
}

void Camera::update(float delta_time)
{
	//std::cout << camera_front << std::endl;
	camera_position_ = (compute_euler_angles(delta_time) * distance_camera_target_) /*+ camera_y_offset_*/ + target_position_;
	//camera_front = compute_euler_angles(delta_time);
	//camera_position_ = target_position_ + camera_y_offset_;
	view_matrix_ = look_at(camera_position_, /*camera_position_ + camera_front*/ target_position_ + camera_y_offset_, get_camera_up());
	ubo_camera_.set_uniform_variable(view_matrix_, 0);

	//std::cout << target_position_ << std::endl;
}

void Camera::set_target_position(glm::vec3 target_position)
{
	target_position_ = target_position;
}

glm::vec3 Camera::get_camera_position() const
{
	return camera_position_;
}

glm::vec3 Camera::get_camera_forward() const
{
	return glm::vec3(-view_matrix_[0][2], -view_matrix_[1][2], -view_matrix_[2][2]); //je prend la ligne d'indice 2 et non la colonne car la matrice a été transposée => vecteur backward dont on inverse le sens => vecteur forward
}

glm::vec3 Camera::get_camera_right() const
{
	return glm::vec3(view_matrix_[0][0], view_matrix_[1][0], view_matrix_[2][0]); //je prend la ligne d'indice 0 et non la colonne car la matrice a été transposée => vecteur right
}

glm::vec3 Camera::get_camera_up() const
{
	return glm::vec3(0.0f, 1.0f, 0.0f); //valeur fixe car la caméra ne permet pas le roll
}

glm::mat4 Camera::get_view_matrix() const
{
	return view_matrix_;
}

//<=> glm::lookAtRH
glm::mat4 Camera::look_at(glm::vec3 camera_position, glm::vec3 camera_target_position, glm::vec3 up_vector) const
{
	//Les noms de ces vecteurs sont du point de vue de la caméra (l'origine du repère étant la caméra)
	glm::vec3 backward = glm::normalize(camera_position - camera_target_position); //on obtient un vecteur qui part de la target vers la caméra (= backward), c'est-à-dire vers nous devant l'écran => RH
	glm::vec3 right = glm::normalize(glm::cross(up_vector, backward)); //on parle de right car en RH, si z pointe vers nous devant l'écran, alors l'axe x pointe vers la droite
	glm::vec3 up = glm::normalize(glm::cross(backward, right));

	//operator[] est column major
	//=> mat[0][1] = colonne 0 ligne 1

	//***Translation matrix***
	//(1    0    0  -x_camera)
	//(0    1    0  -y_camera)
	//(0    0    1  -z_camera)
	//(0    0    0      1    )
	glm::mat4 translation(1.0f);
	translation[3][0] = -camera_position.x;
	translation[3][1] = -camera_position.y;
	translation[3][2] = -camera_position.z;

	//*********Rotation matrix**********
	//( rightx     righty     rightz     0)
	//(  upx         upy        upz      0)
	//(backwardx  backwardy  backwardz   0)
	//(   0           0          0       1)
	glm::mat4 rotation(1.0f);
	rotation[0][0] = right.x;
	rotation[0][1] = right.y;
	rotation[0][2] = right.z;
	rotation[1][0] = up.x;
	rotation[1][1] = up.y;
	rotation[1][2] = up.z;
	rotation[2][0] = backward.x;
	rotation[2][1] = backward.y;
	rotation[2][2] = backward.z;
	rotation = glm::transpose(rotation);

	glm::mat4 view_matrix(1.0f);
	view_matrix = rotation * translation;

	return view_matrix;
}

glm::vec3 Camera::compute_euler_angles(float delta_time)
{
	//yaw et pitch n'ont pas de valeur max/min (grandissent à l'infini si on ne met pas les deux if avec valeur maximale) => pas un problème car on utilise cos et sin (valeur appartient à [-1.0, 1.0])
	float sensitivity = 100.0f;
	input::Info input_info = input_manager_.get_input_info();

	euler_angles_.yaw_ += input_info.x_rotation_intensity_ * sensitivity * delta_time;
	euler_angles_.pitch_ = std::clamp(euler_angles_.pitch_ + -(input_info.y_rotation_intensity_) * sensitivity * delta_time, EulerAngles::min_pitch_, EulerAngles::max_pitch_); // "-" pour que le sens soit bon (mettre la souris vers le haut déplace la caméra vers le haut). Enlever "-" pour inverser la caméra

	glm::vec3 direction_vector = glm::vec3(
		-(sin(glm::radians(-euler_angles_.yaw_)) * cos(glm::radians(euler_angles_.pitch_))), //x
		  sin(glm::radians(euler_angles_.pitch_)),                                           //y
		-(cos(glm::radians(-euler_angles_.yaw_)) * cos(glm::radians(euler_angles_.pitch_)))  //z
	);

	return glm::normalize(direction_vector);
}