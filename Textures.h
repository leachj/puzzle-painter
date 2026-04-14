#pragma once
#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif
#include <SDL.h>
#include <SDL_image.h>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif

class Textures
{
public:
	Textures(void);
	~Textures(void);
	static GLuint load_texture(const char *);
};
