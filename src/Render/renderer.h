#pragma once

#include "Backend/backend.h"
#include "Camera/camera.h"
#include "OpenGL/fbo.h"
#include "OpenGL/shader_program.h"
#include "2D/textbox.h"
#include "glTF/node.h"
#include "Transition/pending_fades.h"
#include "mesh.h"
#include "2D/UI/button.h"
#include "2D/UI/ui_manager.h"

#include <map>

class Renderer
{
	public:
		Renderer(Backend& backend, const input::InputManager& input_manager, const Camera& camera);

		void render();
		void update([[maybe_unused]] float delta_time); //TODO : pas ouf d'avoir une méthode update dans le Renderer
		void handle_events(const SDL_Event& e); //TODO : à supprimer
		void add_fade(Fade::Info fade_info);
		bool is_fading() const;

	private:
		struct RenderQueue
		{
			std::vector<Renderable::RenderInfo> render_queue_phong_opaque_;

			std::map<float, Renderable::RenderInfo, std::greater<float>> distances_from_camera_; //Les clefs sont triées de la plus grande à la plus petite car on cherche les plus grandes distances depuis la caméra
			std::vector<Renderable::RenderInfo> render_queue_phong_transparent_;

			std::vector<Renderable::RenderInfo> render_queue_2d_;
		};

		void build_phong_render_queues();
		void build_2d_render_queue();
		void bind_texture_of_mesh(const Mesh* mesh, ShaderProgram* shader_program, const std::string& uniform_variable); //utilisation de std::string car on veut s'assurer que la chaîne soit terminée par un '\0'
		void compute_node_render_info(const gltf::Node* node, glm::mat4 model_matrix);
		void compute_textbox_render_info(const Textbox& textbox);
		void compute_button_render_info(const Button& button);
		void render_mesh_with_texture(std::size_t mesh_res_id, ShaderProgram* shader_program, const std::string& sampler_uniform_name); //utilisation de std::string car on veut s'assurer que la chaîne soit terminée par un '\0'
		void skybox_pass();
		void render_phong(const Renderable::RenderInfo& render_info, ShaderProgram* shader_program);
		void phong_pass();
		void pass_2d();
		void post_processing_fog_pass();
		void fade_pass();

		Backend& backend_;
		const Camera& camera_;

		UIManager ui_manager_; //TODO : à supprimer

		RenderQueue render_queue_;
		PendingFades pending_fades_;

		FBO fbo_;

		Textbox textbox_;
		Image test_image_;
		Text test_text_;

		Button button1_;
		Button button2_;
		Button button3_;
		Button button4_;
		Button button5_;
};