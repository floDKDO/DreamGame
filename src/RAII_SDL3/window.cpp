#include "window.h"
#include "Common/constants.h"
#include "Logging/logging.h"
#include "Common/utils.h"

#include <GL/glew.h>
#include <string>
#include <iostream>

namespace sdl
{

Window::Window() 
	: window_icon_()
{
	set_opengl_attributes();

	if((window_ = SDL_CreateWindow("DreamGame, FPS: ", constants::initial_window_width_, constants::initial_window_height_, SDL_WINDOW_RESIZABLE | /*SDL_WINDOW_MAXIMIZED |*/ SDL_WINDOW_OPENGL)) == nullptr)
	{
		SDL_Log("(SDL_CreateWindow) %s\n", SDL_GetError());
	}

	set_hints();
	set_opengl_context();
	set_swap_interval();
	set_icon();
}

Window::Window(Window&& window)
	: window_(window.window_), context_(window.context_), window_icon_(std::move(window.window_icon_))
{
	window.window_ = nullptr;
}

Window& Window::operator=(Window&& window)
{
	if(this == &window)
	{
		return *this;
	}
	
	destroy();

	window_ = window.window_;
	context_ = window.context_;
	window_icon_ = std::move(window.window_icon_);
	window.window_ = nullptr;
	return *this;
}

Window::~Window()
{
	destroy();
}

SDL_Window* Window::fetch() const
{
	return window_;
}

void Window::destroy()
{
	if(window_ != nullptr)
	{
		if(!SDL_GL_DestroyContext(context_))
		{
			SDL_Log("(SDL_GL_DestroyContext) %s\n", SDL_GetError());
		}
		SDL_DestroyWindow(window_);
		window_ = nullptr;
	}
}

void Window::set_opengl_attribute(SDL_GLAttr attr, int value) const
{
	if(!SDL_GL_SetAttribute(attr, value))
	{
		SDL_Log("(SDL_GL_SetAttribute) %s\n", SDL_GetError());
	}
}

void Window::set_opengl_attributes() const
{
	set_opengl_attribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE); //utiliser le profil "Core" d'OpenGL
	set_opengl_attribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);							//utiliser la version majeure "4" d'OpenGL
	set_opengl_attribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);							//utiliser la version mineure "5" d'OpenGL (=> version 4.5)
	set_opengl_attribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);			//activer le mode de debug d'OpenGL

	set_opengl_attribute(SDL_GL_DOUBLEBUFFER, 1); //activer le double buffering
	set_opengl_attribute(SDL_GL_STEREO, 0);       //désactiver le stéréo 3D

	set_opengl_attribute(SDL_GL_RED_SIZE, 8);     //taille minimale en bits pour le canal rouge dans le color buffer
	set_opengl_attribute(SDL_GL_GREEN_SIZE, 8);   //taille minimale en bits pour le canal bleu dans le color buffer
	set_opengl_attribute(SDL_GL_BLUE_SIZE, 8);    //taille minimale en bits pour le canal vert dans le color buffer
	set_opengl_attribute(SDL_GL_ALPHA_SIZE, 8);   //taille minimale en bits pour le canal alpha dans le color buffer
	set_opengl_attribute(SDL_GL_DEPTH_SIZE, 16);  //taille minimale en bits d'une entrée dans le depth buffer du framebuffer par défaut
	set_opengl_attribute(SDL_GL_STENCIL_SIZE, 0); //taille minimale en bits d'une entrée dans le stencil buffer du framebuffer par défaut
}

void Window::set_hints() const
{
	//TODO : voir si je garde
	/*if(!SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_CURSOR_VISIBLE, "1"))
	{
		SDL_Log("(SDL_SetHint) %s\n", SDL_GetError());
	}*/
	if(!SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_MODE_CENTER, "0"))
	{
		SDL_Log("(SDL_SetHint) %s\n", SDL_GetError());
	}
}

void Window::set_opengl_context()
{
	if((context_ = SDL_GL_CreateContext(window_)) == nullptr)
	{
		SDL_Log("(SDL_GL_CreateContext) %s\n", SDL_GetError());
	}

	if(!SDL_GL_MakeCurrent(window_, context_))
	{
		SDL_Log("(SDL_GL_MakeCurrent) %s\n", SDL_GetError());
	}

	//Initialisation de GLEW directement après que le contexte d'OpenGL ait été créé
	glewExperimental = GL_TRUE;
	if(GLenum error = glewInit(); error != GLEW_OK)
	{
		logging::log("glewInit() returned the error '" + utils::get_string_from_unsigned_char_ptr(glewGetErrorString(error)) + "'!", logging::Severity::CRITICAL);
		exit(EXIT_FAILURE);
	}
	logging::log("Using the version '" + utils::get_string_from_unsigned_char_ptr(glewGetString(GLEW_VERSION)) + "' of GLEW", logging::Severity::DEBUG);
}

void Window::set_swap_interval() const
{
	if(!SDL_GL_SetSwapInterval(1)) //nombre de FPS ne dépasse pas le taux de rafraîchissement de l'écran
	{
		SDL_Log("(SDL_GL_SetSwapInterval) %s\n", SDL_GetError());
	}
}

void Window::set_icon()
{
	window_icon_.load_png(constants::window_icon_path_);
	if(!SDL_SetWindowIcon(window_, window_icon_.fetch()))
	{
		SDL_Log("(SDL_SetWindowIcon) %s\n", SDL_GetError());
	}
}

void Window::swap_buffers() const
{
	if(!SDL_GL_SwapWindow(window_))
	{
		SDL_Log("(SDL_GL_SwapWindow) %s\n", SDL_GetError());
	}
}

void Window::get_size(int* w, int* h) const
{
	if(!SDL_GetWindowSize(window_, w, h))
	{
		SDL_Log("(SDL_GetWindowSize) %s\n", SDL_GetError());
	}
}

const SDL_GLContext& Window::get_context() const
{
	return context_;
}

void Window::update_fps(unsigned int fps) const
{
	set_title("DreamGame, FPS: " + std::to_string(fps));
}

void Window::set_title(std::string_view title) const
{
	if(!SDL_SetWindowTitle(window_, title.data()))
	{
		SDL_Log("(SDL_SetWindowTitle) %s\n", SDL_GetError());
	}
}

void Window::set_relative_mouse_mode(bool enabled) const
{
	/*if(!SDL_SetWindowRelativeMouseMode(window_, enabled)) //TODO : à décommenter
	{
		SDL_Log("(SDL_SetWindowRelativeMouseMode) %s\n", SDL_GetError());
	}*/
}

}