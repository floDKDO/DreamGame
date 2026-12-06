#include "in_game_state.h"
#include "Resource/resource_manager.h"
#include "OpenAL/listener.h"
#include "Common/constants.h"
#include "Common/utils.h"

InGameState::InGameState(const input::InputManager& input_manager, Backend& backend)
	: State(input_manager, backend), player_(input_manager_),
	camera_(input_manager_, player_.get_model_instance()->get_position()),
	test_map_(std::string(constants::maps_path_) + "corridor_multiple_lights.gltf"), gizmo_(nullptr),
	test_image_(std::string(constants::images_path_) + "yuri_tea.png"),
	test_text_("Ceci est un texte de test !"),
	textbox_(input_manager), skybox_(std::string(constants::cubemaps_path_) + "skybox/")
	//,fbo_(backend, constants::initial_window_width_ / 2, constants::initial_window_height_ / 2)
{
	std::size_t gizmo_model_id = resource::add_model_instance(ModelInstance::Info{"Axis guizmo", std::string(constants::models_path_) + "axis_gizmo.glb"});

	gizmo_ = resource::get_model_instance(gizmo_model_id);
	textbox_.set_dialogues({{"Yuri", "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua."}, {"Unknown", "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat."}});

	/*std::size_t map_music_id = resource::add_al_source(std::string(constants::musics_path_) + test_map_.get_map_music(), true);
	al::Source* music_source = resource::get_al_source(map_music_id);
	music_source->play();*/

	mesh_id_ = resource::add_mesh(Mesh::Info{utils::get_screen_ebo_values(), utils::get_screen_vertices(glm::vec4(0.0f)), {}});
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

void InGameState::compute_textbox_render_info(const Textbox& textbox)
{
	const Image& textbox_image = textbox.get_textbox_image();
	const Image& end_dialogue_indicator_image = textbox.get_end_dialogue_indicator_image();
	const Text& textbox_text = textbox.get_textbox_text();

	//TODO : nom ?
	if(Renderable::RenderInfo render_info = textbox_text.get_render_info(); render_info.draw_)
	{
		render_queue_.render_queue_2d_.push_back(textbox_text.get_render_info());
	}
	if(Renderable::RenderInfo render_info = end_dialogue_indicator_image.get_render_info(); render_info.draw_)
	{
		render_queue_.render_queue_2d_.push_back(end_dialogue_indicator_image.get_render_info());
	}
	if(Renderable::RenderInfo render_info = textbox_image.get_render_info(); render_info.draw_)
	{
		render_queue_.render_queue_2d_.push_back(textbox_image.get_render_info());
	}
}

void InGameState::compute_node_render_info(const gltf::Node* node, glm::mat4 model_matrix)
{
	if(!node->is_empty_node())
	{
		if(Renderable::RenderInfo render_info = node->get_render_info(); render_info.draw_)
		{
			render_info.model_matrix_ = model_matrix * render_info.model_matrix_;
			render_queue_.render_queue_phong_.push_back(render_info);
		}
	}
	for(const std::unique_ptr<gltf::Node>& child_node : node->get_children_nodes())
	{
		compute_node_render_info(child_node.get(), model_matrix);
	}
}

void InGameState::build_render_queue()
{
	render_queue_.render_queue_phong_.clear();
	render_queue_.render_queue_2d_.clear();

	std::unordered_map<std::size_t, ModelInstance> model_instances = resource::get_all_model_instances();

	for(auto& [model_id, model_instance] : resource::get_all_model_instances())
	{
		gltf::Model* model = resource::get_model(model_instance.get_model_id());
		compute_node_render_info(model->get_root_node(), model_instance.get_model_matrix());
	}

	//TODO : nom ?
	if(Renderable::RenderInfo render_info = test_image_.get_render_info(); render_info.draw_)
	{
		render_queue_.render_queue_2d_.push_back(test_image_.get_render_info());
	}
	if(Renderable::RenderInfo render_info = test_text_.get_render_info(); render_info.draw_)
	{
		render_queue_.render_queue_2d_.push_back(test_text_.get_render_info());
	}

	compute_textbox_render_info(textbox_); //TODO : paramètre inutile pour l'instant
}

void InGameState::display()
{
	//fbo_.bind();

	//Skybox pass
	backend_.depth_write(false); //comme les depth values de la skybox sont sûrement plus petites que celles des modèles, on désactive l'écriture dans le depth buffer (il reste rempli de 1.0 donc les modèles pourront s'afficher)
	resource::bind_shader("Skybox");
	Renderable::RenderInfo render_info_skybox{"skybox", glm::mat4(1.0f), resource::get_mesh(skybox_.get_mesh_id()), nullptr, true}; //TODO : pas de model matrix (matrice identité)
	render_info_skybox.mesh_->render();
	backend_.depth_write(true);

	//phong pass
	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glCullFace(GL_BACK);
	build_render_queue();
	if(ShaderProgram* shader_program_phong = resource::bind_shader("Phong"); shader_program_phong != nullptr)
	{
		shader_program_phong->set_uniform_3f("view_position_", camera_.get_camera_position());
		for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_phong_)
		{
			shader_program_phong->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(render_info.model_matrix_));
			render_info.mesh_->render();
			if(render_info.aabb_mesh_ != nullptr)
			{
				render_info.aabb_mesh_->render(GL_LINE); //affichage wireframe pour AABB
			}
		}
	}
	glDisable(GL_CULL_FACE);

	//TODO : décommenter 
	//2d pass
	if(ShaderProgram* shader_program_2d = resource::bind_shader("2d"); shader_program_2d != nullptr)
	{
		for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_2d_)
		{
			shader_program_2d->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(render_info.model_matrix_));
			render_info.mesh_->render();
		}
	}
	
	//post-processing pass
	//fbo_.render();
	/*glDisable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendEquation(GL_FUNC_ADD);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ZERO);
	static float alpha = 0.0f;
	static Uint64 then = SDL_GetTicks() + 5000;
	float div = std::clamp(float(SDL_GetTicks()) / float(then), 0.0f, 1.0f);
	resource::bind_shader("Color");
	resource::get_currently_bound_shader()->set_uniform_1f("alpha_", alpha); //TODO : utiliser la valeur retournée par bind_shader() à la place de get_currently_bound_shader()
	resource::get_mesh(mesh_id_)->render();
	alpha = utils::lerp(0.0f, 1.0f, div);
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);*/
}

void InGameState::update([[maybe_unused]] float delta_time)
{
	camera_.update(delta_time);
	player_.update(delta_time, camera_.get_camera_forward(), camera_.get_camera_left());
	textbox_.update(delta_time);

	al::set_listener_position(player_.get_model_instance()->get_position());
	al::set_listener_orientation(camera_.get_camera_forward(), camera_.get_camera_up());
	al::set_listener_velocity(glm::vec3(0.0f)); //TODO : utilité de le mettre dans une boucle
}