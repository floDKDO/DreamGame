#include "in_game_state.h"
#include "Resource/resource_manager.h"
#include "OpenAL/listener.h"
#include "Common/constants.h"

InGameState::InGameState(const input::InputManager& input_manager, Backend& backend)
	: State(input_manager, backend), player_(input_manager_),
	camera_(input_manager_, player_.get_model_instance()->get_position()),
	test_map_(std::string(constants::maps_path_) + "corridor_multiple_lights.gltf"), gizmo_(nullptr),
	renderer_(backend_, input_manager_, camera_)
{
	std::size_t gizmo_model_instance_res_id = resource::add_model_instance(ModelInstance::Info{"Axis guizmo", std::string(constants::models_path_) + "axis_gizmo.glb"});
	gizmo_ = resource::get_model_instance(gizmo_model_instance_res_id);

	/*std::size_t map_music_res_id = resource::add_al_source(std::string(constants::musics_path_) + test_map_.get_map_music(), true);
	al::Source* music_source = resource::get_al_source(map_music_res_id);
	music_source->play();*/
}

void InGameState::on_show()
{
	//TODO : fondu
	std::cout << "ON SHOW! (in game)\n";
}

void InGameState::on_hide()
{
	//TODO : fondu
	std::cout << "ON HIDE! (in game)\n";
}

void InGameState::display()
{
	renderer_.render();
}

void InGameState::update([[maybe_unused]] float delta_time)
{
	camera_.update(delta_time);
	player_.update(delta_time, camera_.get_camera_forward(), camera_.get_camera_right());
	
	renderer_.update(delta_time);

	al::set_listener_position(player_.get_model_instance()->get_position());
	al::set_listener_orientation(camera_.get_camera_forward(), camera_.get_camera_up());
	al::set_listener_velocity(glm::vec3(0.0f)); //TODO : utilité de le mettre dans une boucle
}