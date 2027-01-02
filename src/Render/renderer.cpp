#include "Render/renderer.h"
#include "Resource/resource_manager.h"
#include "Common/constants.h"

Renderer::Renderer(Backend& backend, const input::InputManager& input_manager, const Camera& camera)
	: backend_(backend), camera_(camera), ui_manager_(input_manager), fbo_(constants::initial_window_width_ / 2, constants::initial_window_height_ / 2),
	textbox_(input_manager), test_image_(std::string(constants::images_path_) + "yuri_tea.png"), test_text_("Ceci est un texte de test !"),
	button1_(Button::Info{"BUTTON", std::string(constants::images_path_) + "yuri_tea.png"}, Transform2D{glm::vec2(200, 300), 0.0f, glm::vec2(200, 200)}, [](UIWidget* widget){ std::cout << "BUTTON\n"; }),
	button2_(Button::Info{"RIGHT", std::string(constants::images_path_) + "yuri_tea.png"}, Transform2D{glm::vec2(400, 300), 0.0f, glm::vec2(200, 200)}, [](UIWidget* widget){ std::cout << "RIGHT\n"; }),
	button3_(Button::Info{"LEFT", std::string(constants::images_path_) + "yuri_tea.png"}, Transform2D{glm::vec2(0, 300), 0.0f, glm::vec2(200, 200)}, [](UIWidget* widget){ std::cout << "LEFT\n"; }),
	button4_(Button::Info{"UP", std::string(constants::images_path_) + "yuri_tea.png"}, Transform2D{glm::vec2(200, 100), 0.0f, glm::vec2(200, 200)}, [](UIWidget* widget){ std::cout << "UP\n"; }),
	button5_(Button::Info{"DOWN", std::string(constants::images_path_) + "yuri_tea.png"}, Transform2D{glm::vec2(200, 500), 0.0f, glm::vec2(200, 200)}, [](UIWidget* widget){ std::cout << "DOWN\n"; })
{
	textbox_.set_dialogues({
		{"Yuri", "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua."}, 
		{"Unknown", "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat."}
	});

	ui_manager_.add_widget(&button1_);
	ui_manager_.add_widget(&button2_);
	ui_manager_.add_widget(&button3_);
	ui_manager_.add_widget(&button4_);
	ui_manager_.add_widget(&button5_);
}

void Renderer::build_phong_render_queues()
{
	render_queue_.render_queue_phong_opaque_.clear();
	render_queue_.distances_from_camera_.clear();
	render_queue_.render_queue_phong_transparent_.clear();
	for(auto& [model_res_id, model_instance] : resource::get_all_model_instances())
	{
		const gltf::Model* model = resource::get_model(model_instance.get_model_res_id());
		compute_node_render_info(model->get_root_node(), model_instance.get_model_matrix());
	}
	for(const auto& [key, value] : render_queue_.distances_from_camera_)
	{
		render_queue_.render_queue_phong_transparent_.push_back(value);
	}
}

void Renderer::build_2d_render_queue()
{
	render_queue_.render_queue_2d_.clear();
	//render_queue_.render_queue_2d_.push_back(test_image_.get_render_info());
	//render_queue_.render_queue_2d_.push_back(test_text_.get_render_info());
	compute_button_render_info(button1_); //TODO : paramètre inutile pour l'instant
	compute_button_render_info(button2_); //TODO : paramètre inutile pour l'instant
	compute_button_render_info(button3_); //TODO : paramètre inutile pour l'instant
	compute_button_render_info(button4_); //TODO : paramètre inutile pour l'instant
	compute_button_render_info(button5_); //TODO : paramètre inutile pour l'instant
	//compute_textbox_render_info(textbox_); //TODO : paramètre inutile pour l'instant
}

void Renderer::bind_texture_of_mesh(const Mesh* mesh, ShaderProgram* shader_program, const std::string& uniform_variable) //utilisation de std::string car on veut s'assurer que la chaîne soit terminée par un '\0'
{
	if(Material* material = resource::get_material(mesh->get_material_res_id()); material != nullptr)
	{
		shader_program->set_uniform_4f("base_color_factor_", material->base_color_factor_);
		if(const GLTexture* gl_texture = resource::get_gl_texture(material->texture_res_id_); gl_texture != nullptr)
		{
			GLuint texture_unit = gl_texture->get_texture_unit();
			glBindTextureUnit(texture_unit, gl_texture->get_gl_id());
			shader_program->set_uniform_1i(uniform_variable.c_str(), texture_unit);
		}
	}
}

void Renderer::compute_node_render_info(const gltf::Node* node, glm::mat4 model_matrix)
{
	if(!node->is_empty_node())
	{
		Renderable::RenderInfo render_info = node->get_render_info();
		render_info.model_matrix_ = model_matrix * render_info.model_matrix_;

		if(Mesh* mesh = resource::get_mesh(render_info.mesh_res_id_); mesh != nullptr) //Forcément vrai pour un noeud qui n'est pas empty
		{
			if(mesh->has_transparent_material())
			{
				glm::vec3 node_position = glm::vec3(render_info.model_matrix_[3]); //récupérer la partie "translation" de la model matrix (= dernière colonne)
				float computed_length = glm::length(camera_.get_camera_position() - node_position);
				render_queue_.distances_from_camera_.insert({computed_length, render_info}); //on insert d'abord dans la map pour qu'elle contienne les RenderInfo triés selon leur distance à la caméra. Une fois remplie, la map est copiée dans render_queue_phong_transparent_
			}
			else
			{
				render_queue_.render_queue_phong_opaque_.push_back(render_info);
			}
		}
	}
	for(const std::unique_ptr<gltf::Node>& child_node : node->get_children_nodes())
	{
		compute_node_render_info(child_node.get(), model_matrix);
	}
}

void Renderer::compute_textbox_render_info(const Textbox& textbox)
{
	const Image& textbox_image = textbox.get_textbox_image();
	const Image& end_dialogue_indicator_image = textbox.get_end_dialogue_indicator_image();
	const Text& textbox_text = textbox.get_textbox_text();

	render_queue_.render_queue_2d_.push_back(textbox_text.get_render_info());
	render_queue_.render_queue_2d_.push_back(end_dialogue_indicator_image.get_render_info());
	render_queue_.render_queue_2d_.push_back(textbox_image.get_render_info());
}

void Renderer::compute_button_render_info(const Button& button)
{
	render_queue_.render_queue_2d_.push_back(button.get_button_text().get_render_info());
	render_queue_.render_queue_2d_.push_back(button.get_button_image().get_render_info());
}

void Renderer::render_mesh_with_texture(std::size_t mesh_res_id, ShaderProgram* shader_program, const std::string& sampler_uniform_name)
{
	const Mesh* mesh = resource::get_mesh(mesh_res_id);
	bind_texture_of_mesh(mesh, shader_program, sampler_uniform_name);
	mesh->render();
}

void Renderer::skybox_pass()
{
	if(ShaderProgram* shader_program_skybox = resource::bind_shader("Skybox"); shader_program_skybox != nullptr)
	{
		backend_.depth_write(false); //comme les depth values de la skybox sont sûrement plus petites que celles des modèles, on désactive l'écriture dans le depth buffer (il reste rempli de 1.0 donc les modèles pourront s'afficher)
		Renderable::RenderInfo render_info_skybox{"Cubemap skybox", glm::mat4(1.0f), resource::get_cubemap_mesh_res_id(), constants::undef_res_id_, true}; //TODO : pas de model matrix (matrice identité)
		render_mesh_with_texture(render_info_skybox.mesh_res_id_, shader_program_skybox, "cubemap_sampler0_");
		backend_.depth_write(true);
	}
}

void Renderer::render_phong(const Renderable::RenderInfo& render_info, ShaderProgram* shader_program)
{
	if(render_info.draw_)
	{
		shader_program->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(render_info.model_matrix_));
		render_mesh_with_texture(render_info.mesh_res_id_, shader_program, "texture_sampler0_");
		if(const Mesh* aabb_mesh = resource::get_aabb_mesh(render_info.aabb_mesh_res_id_); aabb_mesh != nullptr)
		{
			aabb_mesh->render(GL_LINE); //affichage wireframe pour AABB
		}
	}
}

void Renderer::phong_pass()
{
	build_phong_render_queues();

	if(ShaderProgram* shader_program_phong = resource::bind_shader("Phong"); shader_program_phong != nullptr)
	{
		glEnable(GL_CULL_FACE);
		glFrontFace(GL_CCW);
		glCullFace(GL_BACK);

		shader_program_phong->set_uniform_3f("view_position_", camera_.get_camera_position());
		for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_phong_opaque_)
		{
			render_phong(render_info, shader_program_phong);
		}
		glDisable(GL_CULL_FACE);

		if(render_queue_.render_queue_phong_transparent_.size() > 0)
		{
			glEnable(GL_BLEND);
			glBlendEquation(GL_FUNC_ADD);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_phong_transparent_)
			{
				render_phong(render_info, shader_program_phong);
			}
			glDisable(GL_BLEND);
		}
	}
}

void Renderer::pass_2d()
{
	build_2d_render_queue();

	if(ShaderProgram* shader_program_2d = resource::bind_shader("2d"); shader_program_2d != nullptr)
	{
		for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_2d_)
		{
			if(render_info.draw_)
			{
				shader_program_2d->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(render_info.model_matrix_));
				render_mesh_with_texture(render_info.mesh_res_id_, shader_program_2d, "texture_sampler0_");
			}
		}
	}
}

void Renderer::post_processing_fog_pass()
{
	if(ShaderProgram* shader_program_fog = resource::bind_shader("Fog"); shader_program_fog != nullptr)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, backend_.get_window_size().x, backend_.get_window_size().y);
		glClearColor(0.5f, 0.5f, 0.5f, 1.0f); //TODO : hardcodé
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		backend_.depth_write(false);
		shader_program_fog->set_uniform_4f("fog_color_", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f));
		if(const GLTexture* gl_texture = resource::get_gl_texture(fbo_.get_texture_depth_buffer_res_id()); gl_texture != nullptr)
		{
			glBindTextureUnit(1, gl_texture->get_gl_id());
			shader_program_fog->set_uniform_1i("texture_sampler1_", 1); //Info : j'ai hardcodé la texture unit (1 car 0 est utilisée par texture_sampler0_)
		}
		render_mesh_with_texture(fbo_.get_mesh_color_buffer_res_id(), shader_program_fog, "texture_sampler0_");
		backend_.depth_write(true);
	}
}

void Renderer::fade_pass()
{
	if(ShaderProgram* shader_program_color = resource::bind_shader("Color"); shader_program_color != nullptr)
	{
		if(pending_fades_.iteration_condition())
		{
			const Fade& fade = pending_fades_.get_current_fade();
			shader_program_color->set_uniform_4f("base_color_factor_", glm::vec4(1.0f));
			glDisable(GL_DEPTH_TEST);
			glEnable(GL_BLEND);
			glBlendEquation(GL_FUNC_ADD);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			//glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ZERO);
			shader_program_color->set_uniform_1f("alpha_", fade.get_alpha());
			resource::get_mesh(fade.get_mesh_res_id())->render();

			glDisable(GL_BLEND);
			glEnable(GL_DEPTH_TEST);
			backend_.depth_write(true);

			if(fade.is_finished())
			{
				pending_fades_.next_iteration();
			}
		}
	}
}

void Renderer::add_fade(Fade::Info fade_info)
{
	pending_fades_.add_fade(fade_info);
}

bool Renderer::is_fading() const
{
	return pending_fades_.is_fading();
}

void Renderer::render()
{
	fbo_.bind();
	skybox_pass();
	phong_pass();
	post_processing_fog_pass();
	pass_2d(); //placée après post_processing_fog_pass() car les éléments 2D ne doivent pas être affectés par le post-processing
	fade_pass();
}

void Renderer::handle_events(const SDL_Event& e)
{
	ui_manager_.handle_events(e);
}

void Renderer::update([[maybe_unused]] float delta_time)
{
	textbox_.update(delta_time);

	if(pending_fades_.iteration_condition())
	{
		pending_fades_.get_current_fade().update(delta_time);
	}

	ui_manager_.update(delta_time);
	//std::cout << glm::length(player_.get_model_instance()->get_position() - glm::vec3(4.0f, 0.0f, 3.0f)) << std::endl; //TODO : le joueur peut interagir avec des PNJs / objets (si la valeur retournée par glm::length() est en-dessous d'un certain seuil)
}