#include "backend.h"
#include "Common/utils.h"
#include "Resource/resource_manager.h"
#include "Logging/logging.h"
#include "Projection/projection.h"
#include "../resources/shaders/common.glsl"

#include <imgui/imgui.h>
#include <imgui/imgui_impl_sdl3.h>
#include <imgui/imgui_impl_opengl3.h>
#include <AL/alext.h>
//#include <stb/stb_image.h>
#include <iostream>

Backend::Backend()
	: sdl_(), sdl_ttf_(), window_(), pixel_processing_state_()
{
	init_glew();
	init_shaders();
	init_viewport();
	init_ubos();
	init_pixel_processing_state();
	init_debug();
	//init_imgui(); //TODO
	init_openal();
	init_seamless();
	init_white_pixel_texture();

	//stbi_set_flip_vertically_on_load(true); //TODO : commenté car la texture de la classe Image s'affiche à l'envers quand cette ligne est active => logique car l'origine est en haut à gauche donc pas besoin de flip
	print_opengl_stuff();
}

Backend::~Backend()
{
	resource::destroy_all_resources();
	destroy_openal(); //doit être fait après destroy_all_resources() car cette méthode détruit des objets OpenAL
	//destroy_imgui();
}

void Backend::handle_events(const SDL_Event& e)
{
	if(e.type == SDL_EVENT_WINDOW_RESIZED)
	{
		glViewport(0, 0, e.window.data1, e.window.data2);
		ubo_projection_matrix_.set_uniform_variable(projection::get_perspective_matrix(), 0); //mise à jour en cas de redimensionnement de la fenêtre
	}
}

void Backend::init_glew() const
{
	glewExperimental = GL_TRUE;
	if(GLenum error = glewInit(); error != GLEW_OK)
	{
		logging::log("glewInit() returned the error '" + utils::get_string_from_unsigned_char_ptr(glewGetErrorString(error)) + "'!", logging::Severity::CRITICAL);
		exit(EXIT_FAILURE);
	}
	logging::log("Using the version '" + utils::get_string_from_unsigned_char_ptr(glewGetString(GLEW_VERSION)) + "' of GLEW", logging::Severity::DEBUG);
}

void Backend::init_pixel_processing_state() const
{
	if(pixel_processing_state_.stencil_test_)
	{
		glEnable(GL_STENCIL_TEST);
		glClearStencil(pixel_processing_state_.stencil_clear_value_);
	}
	if(pixel_processing_state_.depth_test_)
	{
		glEnable(GL_DEPTH_TEST);
		glClearDepth(pixel_processing_state_.depth_clear_value_);
	}
}

void Backend::init_viewport() const
{
	window_.set_relative_mouse_mode(true);

	int w, h;
	window_.get_size(&w, &h);
	glViewport(0, 0, w, h);
}

void Backend::init_ubos()
{
	ubo_projection_matrix_.init(PROJECTION_BINDING_INDEX_, 2 * sizeof(glm::mat4)); //TODO : construction ici et non dans la member initializer list car à ce moment là, GLEW n'est pas encore initialisé
	ubo_projection_matrix_.set_uniform_variable(projection::get_perspective_matrix(), 0);
	ubo_projection_matrix_.set_uniform_variable(projection::get_orthographic_matrix(), sizeof(glm::mat4));
}

void Backend::init_debug() const
{
	glEnable(GL_DEBUG_OUTPUT);
	glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
	glDebugMessageCallback(opengl_message_callback, nullptr);
	glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE); //désactiver les messages de sévérité "Notification"
	//glDebugMessageControl(GL_DONT_CARE, GL_DEBUG_TYPE_PUSH_GROUP, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_TRUE); //activer les messages "Push Group"
	//glDebugMessageControl(GL_DONT_CARE, GL_DEBUG_TYPE_POP_GROUP, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_TRUE); //activer les messages "Pop Group"
}

void Backend::init_shaders() const
{
	resource::add_shader("Phong",  {"resources/shaders/mvp.vert",    "resources/shaders/phong.frag"});
	resource::add_shader("2d",     {"resources/shaders/2d.vert",     "resources/shaders/texture.frag"});
	resource::add_shader("NDC",    {"resources/shaders/ndc.vert",    "resources/shaders/texture.frag"});
	resource::add_shader("Color",  {"resources/shaders/ndc.vert",    "resources/shaders/color.frag"});
	resource::add_shader("Skybox", {"resources/shaders/skybox.vert", "resources/shaders/skybox.frag"});
	resource::add_shader("Fog",    {"resources/shaders/ndc.vert",    "resources/shaders/fog.frag"});
}

void Backend::init_seamless()
{
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
	texture_cubemap_seamless_ = true;
}

void Backend::init_white_pixel_texture()
{
	//Empêcher la création du Material par défaut pour tous les modèles exportés sans Materiel ("Materials No export" dans Blender)
	//=> tous les meshes qui n'ont pas de Material vont utiliser celui-ci par défaut
	ImageTexture image_texture{std::string(constants::white_pixel_texture_path_)};
	TextureInfo texture_info;
	image_texture.pixels_ = utils::checked_stbi_load(image_texture.path_, texture_info.original_width_, texture_info.original_height_, texture_info.original_channels_);
	Texture white_pixel{TextureType::TEXTURE_2D, TextureKind::COLOR, texture_info, SamplingParams{}, image_texture};
	resource::add_material(Material{std::string(constants::default_material_name_), "OPAQUE", glm::vec4(1.0f), resource::add_gl_texture(std::move(white_pixel))});
}

void Backend::init_imgui() const
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	io.MouseDrawCursor = true; //afficher un curseur de souris même s'il est caché par SDL

	ImGui_ImplSDL3_InitForOpenGL(window_.fetch(), window_.get_context());
	ImGui_ImplOpenGL3_Init();
}

void Backend::destroy_imgui() const
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();
}

void Backend::init_openal()
{
	if((device_ = alcOpenDevice(nullptr)) == nullptr)
	{
		logging::log("alcOpenDevice() returned nullptr!", logging::Severity::CRITICAL);
	}

	ALCint attributes[] = {ALC_CONTEXT_FLAGS_EXT, ALC_CONTEXT_DEBUG_BIT_EXT, 0};
	if((context_ = alcCreateContext(device_, attributes)) == nullptr)
	{
		logging::log("alcCreateContext() returned nullptr!", logging::Severity::CRITICAL);
	}

	if(!alcMakeContextCurrent(context_))
	{
		logging::log("alcMakeContextCurrent() returned an error!", logging::Severity::CRITICAL);
	}

	logging::log("Init OpenAL", logging::Severity::DEBUG);

	if(alIsExtensionPresent("AL_EXT_debug") == AL_TRUE)
	{
		logging::log("The OpenAL debug extension is available", logging::Severity::DEBUG);
		alEnable(AL_DEBUG_OUTPUT_EXT);

		using ALGETPROCADDRESS = void (*)(ALDEBUGPROCEXT callback, void* user_param);
		ALGETPROCADDRESS ptr_alGetProcAddress = ALGETPROCADDRESS(alGetProcAddress("alDebugMessageCallbackEXT"));
		ptr_alGetProcAddress(openal_message_callback, nullptr);

		using ALDEBUGMESSAGECONTROL = void (*)(ALenum source, ALenum type, ALenum severity, ALsizei count, const ALuint* ids, ALboolean enable);
		ALDEBUGMESSAGECONTROL ptr_alDebugMessageControl = ALDEBUGMESSAGECONTROL(alGetProcAddress("alDebugMessageControlEXT"));
		ptr_alDebugMessageControl(AL_DONT_CARE_EXT, AL_DONT_CARE_EXT, AL_DEBUG_SEVERITY_NOTIFICATION_EXT, 0, nullptr, AL_FALSE); //désactiver les messages de sévérité "Notification"
	}

	alDistanceModel(AL_LINEAR_DISTANCE_CLAMPED); //commun pour toutes les sources
}

void Backend::destroy_openal()
{
	if(!alcMakeContextCurrent(nullptr))
	{
		logging::log("alcMakeContextCurrent() returned an error!", logging::Severity::CRITICAL);
	}
	alcDestroyContext(context_);
	if(!alcCloseDevice(device_))
	{
		logging::log("alcCloseDevice() returned an error!", logging::Severity::CRITICAL);
	}
	logging::log("Quit OpenAL", logging::Severity::DEBUG);
}

void Backend::begin_frame() const
{
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //TODO : hardcodé

	GLbitfield clear_bits = GL_COLOR_BUFFER_BIT;
	clear_bits |= pixel_processing_state_.depth_test_ ? GL_DEPTH_BUFFER_BIT : 0x00000000;
	clear_bits |= pixel_processing_state_.depth_test_ ? GL_STENCIL_BUFFER_BIT : 0x00000000;
	glClear(clear_bits);
}

void Backend::end_frame()
{
	swap_window_buffers();
}

void Backend::stencil_test(bool enabled)
{
	if(pixel_processing_state_.stencil_test_ != enabled)
	{
		if(enabled)
		{
			glEnable(GL_STENCIL_TEST);
		}
		else
		{
			glDisable(GL_STENCIL_TEST);
		}
		pixel_processing_state_.stencil_test_ = enabled;
	}
}

void Backend::depth_test(bool enabled)
{
	if(pixel_processing_state_.depth_test_ != enabled)
	{
		if(enabled)
		{
			glEnable(GL_DEPTH_TEST);
		}
		else
		{
			glDisable(GL_DEPTH_TEST);
		}
		pixel_processing_state_.depth_test_ = enabled;
	}
}

void Backend::depth_write(bool enabled)
{
	GLboolean depth_mask = enabled ? GL_TRUE : GL_FALSE;
	if(pixel_processing_state_.depth_buffer_writing_ != depth_mask)
	{
		glDepthMask(depth_mask);
		pixel_processing_state_.depth_buffer_writing_ = depth_mask;
	}
}

glm::ivec2 Backend::get_window_size() const
{
	int w, h;
	window_.get_size(&w, &h);
	return glm::ivec2(w, h);
}

void Backend::swap_window_buffers() const
{
	window_.swap_buffers();
}

void Backend::update_window_fps(unsigned int frame_count_this_second) const
{
	window_.update_fps(frame_count_this_second);
}

void AL_APIENTRY openal_message_callback(ALenum source, ALenum type, ALuint id, ALenum severity, ALsizei length, const ALchar* message, [[maybe_unused]] void* user_param) noexcept
{
	auto lambda_source = [&source]() -> std::string
	{
		switch(source)
		{
			case AL_DEBUG_SOURCE_API_EXT:
				return "SOURCE: API, ";

			case AL_DEBUG_SOURCE_AUDIO_SYSTEM_EXT:
				return "SOURCE: Audio System, ";

			case AL_DEBUG_SOURCE_THIRD_PARTY_EXT:
				return "SOURCE: Third party, ";

			case AL_DEBUG_SOURCE_APPLICATION_EXT:
				return "SOURCE: Application, ";

			case AL_DEBUG_SOURCE_OTHER_EXT:
				return "SOURCE: Other, ";

			default:
				return "SOURCE: Unknown, ";
		}
	};

	auto lamda_type = [&type]() -> std::string
	{
		switch(type)
		{
			case AL_DEBUG_TYPE_ERROR_EXT:
				return "Error";

			case AL_DEBUG_TYPE_DEPRECATED_BEHAVIOR_EXT:
				return "Deprecated behavior";

			case AL_DEBUG_TYPE_UNDEFINED_BEHAVIOR_EXT:
				return "Undefined behavior";

			case AL_DEBUG_TYPE_PORTABILITY_EXT:
				return "Portability";

			case AL_DEBUG_TYPE_PERFORMANCE_EXT:
				return "Performance";

			case AL_DEBUG_TYPE_MARKER_EXT:
				return "Marker";

			case AL_DEBUG_TYPE_OTHER_EXT:
				return "Other";

			case AL_DEBUG_TYPE_POP_GROUP_EXT:
				return "Pop group";

			case AL_DEBUG_TYPE_PUSH_GROUP_EXT:
				return "Push group";

			default:
				return "Unknown";
		}
	};

	auto lambda_severity = [&severity]() -> std::string
	{
		switch(severity)
		{
			case AL_DEBUG_SEVERITY_HIGH_EXT:
				return "SEVERITY: High, ";

			case AL_DEBUG_SEVERITY_MEDIUM_EXT:
				return "SEVERITY: Medium, ";

			case AL_DEBUG_SEVERITY_LOW_EXT:
				return "SEVERITY: Low, ";

			case AL_DEBUG_SEVERITY_NOTIFICATION_EXT:
				return "SEVERITY: Notification, ";

			default:
				return "SEVERITY: Unknown, ";
		}
	};

	logging::log("[OpenAL " + lamda_type() + "] - " + lambda_severity() + lambda_source() + "ID: " + std::to_string(id) + ", MESSAGE (length=" + std::to_string(length) + "): \"" + message + "\"", logging::Severity::DEBUG);
}

void GLAPIENTRY opengl_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, [[maybe_unused]] const void* user_param)
{
	auto lambda_source = [&source]() -> std::string
	{
		switch(source)
		{
			case GL_DEBUG_SOURCE_API:
				return "SOURCE: API, ";

			case GL_DEBUG_SOURCE_APPLICATION:
				return "SOURCE: Application, ";

			case GL_DEBUG_SOURCE_OTHER:
				return "SOURCE: Other, ";

			case GL_DEBUG_SOURCE_SHADER_COMPILER:
				return "SOURCE: Shader compiler, ";

			case GL_DEBUG_SOURCE_THIRD_PARTY:
				return "SOURCE: Third party, ";

			case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
				return "SOURCE: Window system, ";

			default:
				return "SOURCE: Unknown, ";
		}
	};

	auto lamda_type = [&type]() -> std::string
	{
		switch(type)
		{
			case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
				return "Deprecated behavior";

			case GL_DEBUG_TYPE_ERROR:
				return "Error";

			case GL_DEBUG_TYPE_MARKER:
				return "Marker";

			case GL_DEBUG_TYPE_OTHER:
				return "Other";

			case GL_DEBUG_TYPE_PERFORMANCE:
				return "Performance";

			case GL_DEBUG_TYPE_POP_GROUP:
				return "Pop group";

			case GL_DEBUG_TYPE_PORTABILITY:
				return "Portability";

			case GL_DEBUG_TYPE_PUSH_GROUP:
				return "Push group";

			case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
				return "Undefined behavior";

			default:
				return "Unknown";
		}
	};

	auto lambda_severity = [&severity]() -> std::string
	{
		switch(severity)
		{
			case GL_DEBUG_SEVERITY_HIGH:
				return "SEVERITY: High, ";

			case GL_DEBUG_SEVERITY_LOW:
				return "SEVERITY: Low, ";

			case GL_DEBUG_SEVERITY_MEDIUM:
				return "SEVERITY: Medium, ";

			case GL_DEBUG_SEVERITY_NOTIFICATION:
				return "SEVERITY: Notification, ";

			default:
				return "SEVERITY: Unknown, ";
		}
	};

	logging::log("[OpenGL " + lamda_type() + "] - " + lambda_severity() + lambda_source() + "ID: " + std::to_string(id) + ", MESSAGE (length=" + std::to_string(length) + "): \"" + message + "\"", logging::Severity::DEBUG);
}

void print_opengl_stuff()
{
	logging::log("OpenGL Vendor: " + utils::get_string_from_unsigned_char_ptr(glGetString(GL_VENDOR)), logging::Severity::DEBUG);
	logging::log("OpenGL Renderer: " + utils::get_string_from_unsigned_char_ptr(glGetString(GL_RENDERER)), logging::Severity::DEBUG);
	logging::log("OpenGL Version: " + utils::get_string_from_unsigned_char_ptr(glGetString(GL_VERSION)), logging::Severity::DEBUG);
	logging::log("OpenGL Shading Language Version: " + utils::get_string_from_unsigned_char_ptr(glGetString(GL_SHADING_LANGUAGE_VERSION)), logging::Severity::DEBUG);
	std::cout << std::endl;

	//TODO
	/*int max_combined_texture_units;
	glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &max_combined_texture_units);

	int max_vertex_texture_units;
	glGetIntegerv(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS, &max_vertex_texture_units);

	int max_tessellation_control_texture_units;
	glGetIntegerv(GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS, &max_tessellation_control_texture_units);

	int max_tessellation_evaluation_texture_units;
	glGetIntegerv(GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS, &max_tessellation_evaluation_texture_units);

	int max_geometry_texture_units;
	glGetIntegerv(GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS, &max_geometry_texture_units);

	int max_fragment_texture_units;
	glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &max_fragment_texture_units);

	int max_compute_texture_units;
	glGetIntegerv(GL_MAX_COMPUTE_TEXTURE_IMAGE_UNITS, &max_compute_texture_units);

	logging::log("Max combined texture units: " + std::to_string(max_combined_texture_units) + ", including: "
		 + "\n  - max vertex shader texture units: " + std::to_string(max_vertex_texture_units)
		 + "\n  - max tessellation control shader texture units: " + std::to_string(max_tessellation_control_texture_units)
		 + "\n  - max tessellation evaluation shader texture units: " + std::to_string(max_tessellation_evaluation_texture_units)
		 + "\n  - max geometry shader texture units: " + std::to_string(max_geometry_texture_units)
		 + "\n  - max fragment shader texture units: " + std::to_string(max_fragment_texture_units)
		 + "\n  - max compute shader texture units: " + std::to_string(max_compute_texture_units), logging::Severity::DEBUG);
	std::cout << std::endl;*/
}