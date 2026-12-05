#pragma once

#include "state.h"
#include "Resource/model_instance.h"
#include "Map/map_file.h"
#include "Image/image.h"
#include "Render/cubemap.h"
#include "glTF/node.h"
//#include "OpenGL/fbo.h"
#include "UI/textbox.h"
#include "Backend/backend.h"
#include "Camera/camera.h"
#include "Player/player.h"

class Mesh;

class InGameState : public State
{
	public:
		InGameState(const input::InputManager& input_manager, Backend& backend);
		void on_show() override;
		void on_hide() override;
		void display() override;
		void update([[maybe_unused]] float delta_time) override;

	private:
		struct RenderInfo
		{
			std::string node_name_;
			glm::mat4 model_matrix_;
			Mesh* mesh_;
			Mesh* aabb_mesh_;
		};

		struct RenderQueue
		{
			std::vector<RenderInfo> render_queue_phong_;
			std::vector<RenderInfo> render_queue_2d_;
		};

		void build_render_queue();
		void compute_node_render_info(const gltf::Node* node, glm::mat4 model_matrix);
		void compute_textbox_render_info(const Textbox& textbox);
		RenderQueue render_queue_;

		Player player_;
		Camera camera_;
		MapFile test_map_;
		ModelInstance* gizmo_;
		Image test_image_;
		Text test_text_;
		Textbox textbox_;
		Cubemap skybox_;
		//FBO fbo_;

		std::size_t mesh_id_; //TODO à supprimer
};