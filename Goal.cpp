#include "Goal.h"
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
#include "Textures.h"
#include "SoundPlayer.h"
#include <SDL_mixer.h>

int texture = -1;
Mix_Chunk *goalSample;

Goal::Goal(void)
{
	if(texture == -1)
	{
		texture = Textures::load_texture("models/goal.jpg");
        goalSample=Mix_LoadWAV("sounds/goal.wav");
	}
}

Goal::~Goal(void)
{
}

void Goal::render(void)
{

   glColor3f(1,1,1);

   glBindTexture(GL_TEXTURE_2D, texture);

   glEnable(GL_TEXTURE_2D);
   static const float bottom_vertices[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
   static const float texturePoints[] = {
        0.f,1.f, 0.f,
        1.f, 1.f, 0.f,
		1.f, 0.f, 0.f,
		 0.f, 0.f, 0.f,
        
    };

	glNormal3f(0, 0, 1);
	glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
    glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
    glDrawArrays(GL_QUADS, 0, 4);
    glColor3f(1,1,1);
	glDisable(GL_TEXTURE_2D);
}
void Goal::tick(void)
{

}

bool Goal::collide(void)
{
    PlayerProperties * props = getPlayerState();
	props->goal = true;
    SoundPlayer::playSound(goalSample);
    return false;

}

int Goal::getId(void)
{
    return 100;
}

int Goal::getNumber()
{
	return 1;
}
