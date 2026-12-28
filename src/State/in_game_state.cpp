#include "in_game_state.h"
#include "Resource/resource_manager.h"
#include "OpenAL/listener.h"
#include "Common/constants.h"

InGameState::InGameState(Game& game)
	: State(game), player_(game_.get_input_manager()),
	test_map_(std::string(constants::maps_path_) + "corridor_gltf_models.gltf"), gizmo_(nullptr)
{
	std::size_t gizmo_model_instance_res_id = resource::add_model_instance(ModelInstance::Info{"Axis guizmo", std::string(constants::models_path_) + "axis_gizmo.gltf"});
	gizmo_ = resource::get_model_instance(gizmo_model_instance_res_id);

	/*std::size_t map_music_res_id = resource::add_al_source(std::string(constants::musics_path_) + test_map_.get_map_music(), true);
	al::Source* music_source = resource::get_al_source(map_music_res_id);
	music_source->play();*/
}

void InGameState::on_show()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON SHOW! (in game)\n";
}

void InGameState::on_hide()
{
	game_.add_fade(Fade::Info{});
	std::cout << "ON HIDE! (in game)\n";
}

void InGameState::display()
{
	//TODO : quoi mettre ?
}

void InGameState::update([[maybe_unused]] float delta_time)
{
	Camera& camera = game_.get_camera();

	player_.update(delta_time, camera.get_camera_forward(), camera.get_camera_right());
	camera.set_target_position(player_.get_model_instance()->get_position());

	al::set_listener_position(player_.get_model_instance()->get_position());
	al::set_listener_orientation(camera.get_camera_forward(), camera.get_camera_up());
	al::set_listener_velocity(glm::vec3(0.0f)); //TODO : utilité de le mettre dans une boucle
}