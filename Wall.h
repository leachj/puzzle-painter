#pragma once
#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif
#include "block.h"
#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif

class Wall :
    public Block
{
public:
    Wall(int);
	static int getNumber();
    void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
public:
    ~Wall(void);
private:
    GLuint texture;
    int id;
};
