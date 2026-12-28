#pragma once

#include "surface.h"

namespace sdl
{

class Window
{
	public:
		Window(); 
		Window(const Window&) = delete;
		Window(Window&& window);
		Window& operator=(const Window&) = delete;
		Window& operator=(Window&& window);
		~Window(); 

		SDL_Window* fetch() const;
		void swap_buffers() const;
		void get_size(int* w, int* h) const;
		const SDL_GLContext& get_context() const;
		void update_fps(unsigned int fps) const;
		void set_relative_mouse_mode(bool enabled) const;

	private:
		void set_opengl_attribute(SDL_GLAttr attr, int value) const;
		void set_opengl_attributes() const;
		void set_hints() const;
		void set_opengl_context();
		void set_swap_interval() const;
		void set_icon();
		void set_title(std::string_view title) const;
		void destroy();

		SDL_Window* window_;
		SDL_GLContext context_;
		sdl::Surface window_icon_;
};

}

