#include "Graphics.hpp"

#include <iostream>
#include <list>
#include <utility>
#include <assert.h>

using std::cerr;
using std::endl;

using std::list;
using std::pair;
using std::make_pair;

namespace Graphics {

int screen_x = 800;
int screen_y = 600;
bool fullscreen = false;
SDL_Window *window = NULL;

namespace { //private-type variables.
SDL_GLContext context = NULL;
bool sub_inited = false;
bool inited = false;

list< pair< void (*)(void *), void * > > & get_init_funcs() {
	static list< pair< void (*)(void *), void * > > init_funcs;
	return init_funcs;
}
} //end anon namespace

bool init(int flags) {
	
	if (SDL_InitSubSystem(SDL_INIT_VIDEO) == 0) {
		sub_inited = true;

		#define TEST( X ) if ( X != 0 ) std::cerr << "Failed to '" #X "':" << SDL_GetError() << std::endl;
		
		TEST( SDL_GL_SetAttribute( SDL_GL_RED_SIZE, 8) )
		TEST( SDL_GL_SetAttribute( SDL_GL_GREEN_SIZE, 8) )
		TEST( SDL_GL_SetAttribute( SDL_GL_BLUE_SIZE, 8) )
		if (flags & NEED_ACCUM) {
			TEST( SDL_GL_SetAttribute( SDL_GL_ACCUM_RED_SIZE, 16) )
			TEST( SDL_GL_SetAttribute( SDL_GL_ACCUM_GREEN_SIZE, 16) )
			TEST( SDL_GL_SetAttribute( SDL_GL_ACCUM_BLUE_SIZE, 16) )
		}
		//SDL_GL_SetAttribute( SDL_GL_ALPHA_SIZE, 8);
		//SDL_GL_SetAttribute( SDL_GL_BUFFER_SIZE, 32);
		TEST( SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 24) )
		if (flags & NEED_STENCIL) {
			TEST( SDL_GL_SetAttribute( SDL_GL_STENCIL_SIZE, 8) )
		}
		TEST( SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1) )
		if (flags & NEED_VSYNC) {
			#ifdef SDL_GL_SWAP_CONTROL
			TEST( SDL_GL_SetAttribute( SDL_GL_SWAP_CONTROL, 1) )
			#else
			cerr << "Using a version of SDL that doesn't support VSYNC." << endl;
			#endif
		}

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);

		window = SDL_CreateWindow("gfx",
			SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
			screen_x, screen_y,
			(fullscreen ? SDL_WINDOW_FULLSCREEN : 0) | SDL_WINDOW_OPENGL
		);

		if (!window) {
			cerr << "Could not create window surface: " << SDL_GetError() << endl;
		}

		if (window) {
			context = SDL_GL_CreateContext(window);
			if (!context) {
				cerr << "Could not create opengl context: " << SDL_GetError() << endl;
			}
		}

		if (context) {
			inited = true;
		}
	} else {
		cerr << "Could not init video: " << SDL_GetError() << endl;
	}

	if (sub_inited && !inited) {
		deinit();
	}

	if (inited) {
		while (!get_init_funcs().empty()) {
			get_init_funcs().back().first(get_init_funcs().back().second);
			get_init_funcs().pop_back();
		}
	}
	
	return inited;

}

void deinit() {
	if (sub_inited) {
		SDL_QuitSubSystem(SDL_INIT_VIDEO);
		sub_inited = false;
		inited = false;
		window = NULL;
		context = NULL;
	}
}

bool initialized() {
	return inited;
}

void on_init(void (*func)(void *), void *data) {
	assert(!initialized()); //only to be called before init.
	get_init_funcs().push_back(make_pair(func, data));
}

void gl_errors(string const &where) {
	//ported back from kit:
	GLenum err = 0;
	while ((err = glGetError()) != GL_NO_ERROR) {
		#define CHECK( ERR ) \
			if (err == ERR) { \
				std::cerr << "WARNING: gl error '" #ERR "' at " << where << std::endl; \
			} else

		CHECK( GL_INVALID_ENUM )
		CHECK( GL_INVALID_VALUE )
		CHECK( GL_INVALID_OPERATION )
		CHECK( GL_INVALID_FRAMEBUFFER_OPERATION )
		CHECK( GL_OUT_OF_MEMORY )
		CHECK( GL_STACK_UNDERFLOW )
		CHECK( GL_STACK_OVERFLOW )
		{
			std::cerr << "WARNING: gl error '" << err << "'" << std::endl;
		}
		#undef CHECK
	}
}

}
