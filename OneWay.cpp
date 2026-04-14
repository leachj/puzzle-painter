#include "OneWay.h"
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
#include <libmd3/convert.h>
#include <libmd3/mesh.h>
#include <libmd3/structure.h>
#include <libmd3/loader.h>
#include "MD3Loader.h"
#include <ctime> 
#include "SDL_mixer.h"
#include "SoundPlayer.h";

libmd3_file * BlackHolemodel = 0;
Mix_Chunk * BlackHoleSample = 0;

int OneWaytexture = -1;

OneWay::OneWay(int i)
{
    id = i;
	rotation = 0;
	if(OneWaytexture == -1 && id < 4)
	{
		OneWaytexture = Textures::load_texture("models/oneway.jpg");
	}
	if(BlackHolemodel == 0 && id == 4)
	{
		BlackHolemodel = libmd3_file_load("models/blackhole.md3");
        BlackHoleSample = Mix_LoadWAV("sounds/blackhole.wav");
	}
	srand((unsigned)time(0)); 
}

OneWay::~OneWay(void)
{

}

void OneWay::render(void)
{
	glPushMatrix();
	if(id < 4)
	{
		glTranslatef(0.5,0.5,0);
		glRotatef(90 * id,0,0,1);
		glTranslatef(-0.5,-0.5,0);

		glBindTexture(GL_TEXTURE_2D, OneWaytexture);
		glEnable(GL_TEXTURE_2D);

		static const float texturePoints[] = {
			0.f, 0.f, 0.f,
			1.f, 0.f, 0.f,
			1.f, 1.f, 0.f,
			0.f, 1.f, 0.f,
		};
	   

	   static const float bottom_vertices[] = {
			0.f, 0.f, 0.f,
			1.f, 0.f, 0.f,
			1.f, 1.f, 0.f,
			0.f, 1.f, 0.f,
		};
		glNormal3f(0, 0, 1);
		glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
		glTexCoordPointer( 3,   GL_FLOAT, 0,  texturePoints);
		glDrawArrays(GL_QUADS, 0, 4);
		glDisable(GL_TEXTURE_2D);
		glColor3f(1,1,1);
	}
	else if(id ==4)
	{
		glTranslatef(0.5,0.5,0);
		glScalef(0.75,0.75,0.75);
		glRotatef(rotation,0,0,1);
		MD3Loader::draw_md3_file(BlackHolemodel);
		glColor3f(1,1,1);
	}

	glPopMatrix();
}

void OneWay::tick(void)
{

	if(id == 4)
	{
		rotation = (rotation + 2) % 360;
	}
}

bool OneWay::collide(void)
{
	Position oldPos;
	Position blockPos;
	blockPos = getPosition(this);
    PlayerProperties * props = getPlayerState();
	oldPos.x = props->x;
	oldPos.y = props->y;
	Position newPos;
	newPos.x = oldPos.x;
	newPos.y = oldPos.y;

	if(id == 0 && oldPos.x != (blockPos.x + 1))
	{
		(newPos.x)++;
		newPos.y = blockPos.y;
	}
	else if(id == 1 && oldPos.y != (blockPos.y + 1))
	{
		(newPos.y)++;
		newPos.x = blockPos.x;
	}
	else if(id == 2 && oldPos.x != (blockPos.x - 1))
	{
		(newPos.x)--;
		newPos.y = blockPos.y;
	}
	else if(id == 3 && oldPos.y != (blockPos.y - 1))
	{
		(newPos.y)--;
		newPos.x = blockPos.x;
	}
	else if(id == 4)
	{
		// move to a random location
		do
		{
			int x = (rand()%grid_width);
			int y = (rand()%grid_height);
			newPos.x = x;
			newPos.y = y;
		}
		while(!movePlayer(newPos));
	}
	else
	{
		return true;
	}
	
	movePlayer(newPos);
    SoundPlayer::playSound(BlackHoleSample);

    return true;

}

int OneWay::getId(void)
{
    return 50 + id;
}

int OneWay::getNumber()
{
	return 5;
}
