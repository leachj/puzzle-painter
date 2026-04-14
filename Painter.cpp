#include "Painter.h"
#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif
#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif
#include <SDL.h>
#include <SDL_image.h>
#include "framework.h"
#include "SoundPlayer.h"
#include <SDL_mixer.h>

Mix_Chunk *painterSample;

Painter::Painter(int i)
{
    id = i;
    painterSample=Mix_LoadWAV("sounds/painter.wav");
}

Painter::~Painter(void)
{

}

void Painter::render(void)
{

    if(id == 0)
    {
        glColor3f(1.0,0,0);
    }
    else if(id == 1)
    {
        glColor3f(0,1,0);
    }
    else if(id == 2)
    {
        glColor3f(0,0,1);
    }

   static const float bottom_vertices[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
	glNormal3f(0, -1, 0);
    glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
    glDrawArrays(GL_QUADS, 0, 4);
    glColor3f(1,1,1);
}
void Painter::tick(void)
{

}

bool Painter::collide(void)
{
    PlayerProperties * props = getPlayerState();
    if(id == 0)
    {
        props->r = 1;
        props->g = 0;
        props->b = 0;
    }
    else if(id == 1)
    {
        props->r = 0;
        props->g = 1;
        props->b = 0;
    }
    else if(id == 2)
    {
        props->r = 0;
        props->g = 0;
        props->b = 1;
    }

    SoundPlayer::playSound(painterSample);

    return false;

}

int Painter::getId(void)
{
    return 10 + id;
}

int Painter::getNumber()
{
	return 3;
}
