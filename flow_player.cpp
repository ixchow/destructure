#include <Basis/Screen.hpp>
#include "Player.hpp"

#include <Graphics/Graphics.hpp>

#include <SDL.h>

#include <Basis/Error.hpp>

#include <string>
#include <iostream>

#include <opencv2/videoio.hpp>

using std::string;
using std::cout;
using std::cerr;
using std::endl;

cv::VideoCapture *capture = NULL;
bool flip_frame = false;

int main(int argc, char **argv) {
	if (argc == 1 || (argc == 2 && string(argv[1]).size() == 1)) {
		capture = new cv::VideoCapture( argc == 2 ? argv[1][0] - '0' : 0, cv::CAP_ANY ); //could also be CAP_V4L
		if (argc == 2 && argv[1][0] != '0') {
			flip_frame = true;
		}
	} else if (argc == 2) {
		capture = new cv::VideoCapture( argv[1], cv::CAP_ANY ); //not clear how this would work but ... okay
		flip_frame = true;
	}
	if (!capture || !capture->isOpened()) {
		cerr << "Could not initialize capturing..." << endl;
		return -1;
	}


	if (SDL_Init(SDL_INIT_TIMER) != 0) {
		LOG_ERROR("Could not initialize sdl: " << SDL_GetError());
		return 1;
	}

	Graphics::screen_x = 1920;
	Graphics::screen_y = 1080;
	Graphics::fullscreen = false;

	if (!Graphics::init(Graphics::NEED_ACCUM)) {
		LOG_ERROR("Could not initialize graphics, not continuing.");
		exit(1);
	}
	{ //report accum buffer:
		std::cout << "OpenGL Version " << glGetString(GL_VERSION) << std::endl; //DEBUG
		GLint bits;
		glGetIntegerv(GL_ACCUM_RED_BITS, &bits);
		std::cout << "Accum red bits: " << bits << std::endl;
		glGetIntegerv(GL_ACCUM_GREEN_BITS, &bits);
		std::cout << "Accum green bits: " << bits << std::endl;
		glGetIntegerv(GL_ACCUM_BLUE_BITS, &bits);
		std::cout << "Accum blue bits: " << bits << std::endl;
		glGetIntegerv(GL_ACCUM_ALPHA_BITS, &bits);
		std::cout << "Accum alpha bits: " << bits << std::endl;
		glGetIntegerv(GL_RED_BITS, &bits);
		std::cout << "Red bits: " << bits << std::endl;
		glGetIntegerv(GL_GREEN_BITS, &bits);
		std::cout << "Green bits: " << bits << std::endl;
		glGetIntegerv(GL_BLUE_BITS, &bits);
		std::cout << "Blue bits: " << bits << std::endl;
		glGetIntegerv(GL_ALPHA_BITS, &bits);
		std::cout << "Alpha bits: " << bits << std::endl;

	}

	//Some quick basic GL state:
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glScalef(1.0f / Graphics::aspectf(), 1.0f, 1.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_LINE_SMOOTH);
	glEnable(GL_POINT_SMOOTH);
	Graphics::gl_errors("init C");

	//glAccum(GL_LOAD, 0.0f);
	Graphics::gl_errors("init glAccum");

	//we'll draw our own cursor, thank you.
	SDL_ShowCursor(SDL_DISABLE);
	//if (argc > 2) {
	//	SDL_WM_GrabInput(SDL_GRAB_ON);
	//}
	
	SDL_EnableUNICODE(1);

	srand(time(0));

	{
		Player player;
		start_screen(&player);
	}
	Graphics::deinit();

	SDL_Quit();
	return 0;
}
