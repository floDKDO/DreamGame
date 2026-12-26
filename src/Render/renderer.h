#pragma once

#include "Backend/backend.h"
#include "Camera/camera.h"
#include "OpenGL/fbo.h"
#include "OpenGL/shader_program.h"
#include "Render/cubemap.h"
#include "2D/textbox.h"
#include "glTF/node.h"
#include "mesh.h"

class Renderer
{
	public:
		Renderer(Backend& backend, const input::InputManager& input_manager, const Camera& camera);

		void render();
		void update([[maybe_unused]] float delta_time); //TODO : pas ouf d'avoir une méthode update dans le Renderer

	private:
		struct RenderQueue
		{
			std::vector<Renderable::RenderInfo> render_queue_phong_;
			std::vector<Renderable::RenderInfo> render_queue_2d_;
		};

		void build_phong_render_queue();
		void build_2d_render_queue();
		void bind_texture_of_mesh(const Mesh* mesh, ShaderProgram* shader_program, const std::string& uniform_variable); //utilisation de std::string car on veut s'assurer que la chaîne soit terminée par un '\0'
		void unbind_texture_of_mesh(const Mesh* mesh, ShaderProgram* shader_program, const std::string& uniform_variable); //utilisation de std::string car on veut s'assurer que la chaîne soit terminée par un '\0'
		void compute_node_render_info(const gltf::Node* node, glm::mat4 model_matrix);
		void compute_textbox_render_info(const Textbox& textbox);
		void skybox_pass();
		void phong_pass();
		void pass_2d();
		void post_processing_pass();
		void fade_pass();

		Backend& backend_;
		const Camera& camera_;

		RenderQueue render_queue_;
		Cubemap skybox_;
		Textbox textbox_;
		Image test_image_;
		Text test_text_;
		FBO fbo_;
		std::size_t mesh_res_id_; //TODO à supprimer
};