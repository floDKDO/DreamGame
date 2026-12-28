#include "Render/renderer.h"
#include "Resource/resource_manager.h"
#include "Common/utils.h"
#include "Common/constants.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/io.hpp>
#include <algorithm>

Renderer::Renderer(Backend& backend, const input::InputManager& input_manager, const Camera& camera)
	: backend_(backend), camera_(camera), textbox_(input_manager), skybox_(std::string(constants::cubemaps_path_) + "skybox/"),
	test_image_(std::string(constants::images_path_) + "yuri_tea.png"), test_text_("Ceci est un texte de test !"),
	fbo_(constants::initial_window_width_ / 2, constants::initial_window_height_ / 2),
	fade_mesh_res_id_(resource::add_mesh(Mesh::Info{utils::get_screen_ebo_values(), utils::get_screen_vertices(glm::vec4(0.0f)), constants::undef_res_id_})) //TODO : pas ouf de définir nous-même constants::undef_res_id_ pour dire qu'il n'y a pas de texture
{
	textbox_.set_dialogues({
		{"Yuri", "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua."}, 
		{"Unknown", "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat."}
	});
}

void Renderer::build_phong_render_queue()
{
	//TODO : le code n'est pas du tout performant !

	render_queue_.render_queue_phong_.clear();
	for(auto& [model_res_id, model_instance] : resource::get_all_model_instances())
	{
		const gltf::Model* model = resource::get_model(model_instance.get_model_res_id());
		compute_node_render_info(model->get_root_node(), model_instance.get_model_matrix());
	}

	std::vector<Renderable::RenderInfo> opaque_nodes;
	for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_phong_)
	{
		if(Mesh* mesh = resource::get_mesh(render_info.mesh_res_id_); mesh != nullptr)
		{
			if(!mesh->has_transparent_material())
			{
				opaque_nodes.push_back(render_info);
			}
		}
	}

	std::vector<Renderable::RenderInfo> transparent_nodes;
	for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_phong_)
	{
		if(Mesh* mesh = resource::get_mesh(render_info.mesh_res_id_); mesh != nullptr)
		{
			if(mesh->has_transparent_material())
			{
				transparent_nodes.push_back(render_info);
			}
		}
	}
	
	//On cherche les plus grandes distances depuis la caméra
	std::vector<Renderable::RenderInfo> sorted_transparent_nodes;
	float length = 0.0f;
	std::size_t index = -1;
	for(std::size_t i = 0; i < transparent_nodes.size(); ++i)
	{
		for(std::size_t j = i; j < transparent_nodes.size(); ++j)
		{
			glm::vec3 node_position = glm::vec3(transparent_nodes[j].model_matrix_[3]);
			if(float computed_length = glm::length(camera_.get_camera_position() - node_position); computed_length > length)
			{
				length = computed_length;
				index = j;
			}
		}
		if(index != -1)
		{
			sorted_transparent_nodes.push_back(transparent_nodes[index]);
		}
		length = 0.0f;
		index = -1;
	}

	render_queue_.render_queue_phong_.clear();
	render_queue_.render_queue_phong_ = opaque_nodes; 
	for(const Renderable::RenderInfo& render_info : sorted_transparent_nodes)
	{
		render_queue_.render_queue_phong_.push_back(render_info);
	}
}

void Renderer::build_2d_render_queue()
{
	render_queue_.render_queue_2d_.clear();
	render_queue_.render_queue_2d_.push_back(test_image_.get_render_info());
	render_queue_.render_queue_2d_.push_back(test_text_.get_render_info());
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
		render_queue_.render_queue_phong_.push_back(render_info);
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

void Renderer::skybox_pass()
{
	if(ShaderProgram* shader_program_skybox = resource::bind_shader("Skybox"); shader_program_skybox != nullptr)
	{
		backend_.depth_write(false); //comme les depth values de la skybox sont sûrement plus petites que celles des modèles, on désactive l'écriture dans le depth buffer (il reste rempli de 1.0 donc les modèles pourront s'afficher)

		//TODO : nom ?
		Renderable::RenderInfo render_info_skybox{"Skybox", glm::mat4(1.0f), skybox_.get_mesh_res_id(), constants::undef_res_id_, true}; //TODO : pas de model matrix (matrice identité)

		const Mesh* skybox_mesh = resource::get_mesh(render_info_skybox.mesh_res_id_);
		bind_texture_of_mesh(skybox_mesh, shader_program_skybox, "cubemap_sampler0_");
		skybox_mesh->render();
		backend_.depth_write(true);
	}
}

void Renderer::phong_pass()
{
	build_phong_render_queue();

	if(ShaderProgram* shader_program_phong = resource::bind_shader("Phong"); shader_program_phong != nullptr)
	{
		glEnable(GL_CULL_FACE);
		glFrontFace(GL_CCW);
		glCullFace(GL_BACK);

		shader_program_phong->set_uniform_3f("view_position_", camera_.get_camera_position());
		for(const Renderable::RenderInfo& render_info : render_queue_.render_queue_phong_)
		{
			if(render_info.draw_)
			{
				shader_program_phong->set_uniform_matrix_4fv("model_matrix_", glm::value_ptr(render_info.model_matrix_));
				const Mesh* phong_mesh = resource::get_mesh(render_info.mesh_res_id_);
				bind_texture_of_mesh(phong_mesh, shader_program_phong, "texture_sampler0_");
				
				//TODO : pas ouf
				if(phong_mesh->has_transparent_material())
				{
					glDisable(GL_CULL_FACE);
					glEnable(GL_BLEND);
					glBlendEquation(GL_FUNC_ADD);
					glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
				}
				phong_mesh->render();
				if(const Mesh* aabb_mesh = resource::get_aabb_mesh(render_info.aabb_mesh_res_id_); aabb_mesh != nullptr)
				{
					aabb_mesh->render(GL_LINE); //affichage wireframe pour AABB
				}
			}
		}
		glDisable(GL_BLEND);
		glDisable(GL_CULL_FACE);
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
				const Mesh* mesh_2d = resource::get_mesh(render_info.mesh_res_id_);
				bind_texture_of_mesh(mesh_2d, shader_program_2d, "texture_sampler0_");
				mesh_2d->render();
			}
		}
	}
}

void Renderer::post_processing_pass()
{
	if(ShaderProgram* shader_program_ndc = resource::bind_shader("NDC"); shader_program_ndc != nullptr)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, backend_.get_window_size().x, backend_.get_window_size().y);
		glClearColor(0.5f, 0.5f, 0.5f, 1.0f); //TODO : hardcodé
		glClear(GL_COLOR_BUFFER_BIT);
		backend_.depth_write(false);
		const Mesh* fbo_mesh = resource::get_mesh(fbo_.get_mesh_res_id());
		bind_texture_of_mesh(fbo_mesh, shader_program_ndc, "texture_sampler0_");
		fbo_mesh->render();
		backend_.depth_write(true);
	}
}

void Renderer::fade_pass()
{
	if(ShaderProgram* shader_program_color = resource::bind_shader("Color"); shader_program_color != nullptr)
	{
		shader_program_color->set_uniform_4f("base_color_factor_", glm::vec4(1.0f));
		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendEquation(GL_FUNC_ADD);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		//glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ZERO);
		static float alpha = 0.0f;
		static Uint64 then = SDL_GetTicks() + 5000;
		float div = std::clamp(float(SDL_GetTicks()) / float(then), 0.0f, 1.0f);
		shader_program_color->set_uniform_1f("alpha_", alpha);
		resource::get_mesh(fade_mesh_res_id_)->render();
		alpha = utils::lerp(0.0f, 1.0f, div);
		glDisable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);
		backend_.depth_write(true);
	}
}

void Renderer::render()
{
	fbo_.bind();
	skybox_pass();
	phong_pass();
	pass_2d();
	post_processing_pass();
	//fade_pass();
}

void Renderer::update([[maybe_unused]] float delta_time)
{
	textbox_.update(delta_time);

	//std::cout << glm::length(player_.get_model_instance()->get_position() - glm::vec3(4.0f, 0.0f, 3.0f)) << std::endl; //TODO : le joueur peut interagir avec des PNJs / objets (si la valeur retournée par glm::length() est en-dessous d'un certain seuil)
}