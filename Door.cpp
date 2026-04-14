#include "Door.h"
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
#include <libmd3/convert.h>
#include <libmd3/mesh.h>
#include <libmd3/structure.h>
#include <libmd3/loader.h>
#include "MD3Loader.h"
#include "SoundPlayer.h"
#include "SDL_mixer.h"

Mix_Chunk *doorSample;

libmd3_file * redDoorModel = 0;
libmd3_file * blueDoorModel = 0;
libmd3_file * greenDoorModel = 0;


Door::Door(int i)
{
    id = i;
	if(redDoorModel == 0)
	{
		redDoorModel = libmd3_file_load("models/reddoor.md3");
	}
    if(blueDoorModel == 0)
	{
		blueDoorModel = libmd3_file_load("models/bluedoor.md3");
	}
    if(greenDoorModel == 0)
	{
		greenDoorModel = libmd3_file_load("models/greendoor.md3");
	}
    doorSample=Mix_LoadWAV("sounds/door.wav");
}

Door::~Door(void)
{
}

int Door::getNumber()
{
	return 3;
}

void Door::render(void)
{

	glPushMatrix();
    glTranslatef(0.5,0.5,0);
    Position oldPos = getPosition(this);
    Position newPos1;
    newPos1.x = oldPos.x;
    newPos1.y = oldPos.y + 1;
    Position newPos2;
    newPos2.x = oldPos.x;
    newPos2.y = oldPos.y - 1;
    if(blockAt(newPos1) && blockAt(newPos2))
    {
        glRotatef(90,0,0,1);
    }
    

	
    //glDisable(GL_COLOR_MATERIAL);
    
    if(id == 0)
    {
        MD3Loader::draw_md3_file(redDoorModel);
    }
    else if(id == 1)
    {
        MD3Loader::draw_md3_file(greenDoorModel);
    }
    else if(id == 2)
    {
        MD3Loader::draw_md3_file(blueDoorModel);
    }
	
	/**
   static const float bottom_vertices[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 0.f, 1.f,
        0.f, 0.f, 1.f,
    };
	glNormal3f(0, -1, 0);
    glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float front_vertices[] = {
        0.f, 1.f, 0.f,
        1.f, 1.f, 0.f,
        1.f, 1.f, 1.f,
        0.f, 1.f, 1.f,
    };
	glNormal3f(0, -1, 0);
    glVertexPointer(3, GL_FLOAT, 0, front_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float back_vertices[] = {
        0.f, 0.f, 1.f,
        1.f, 0.f, 1.f,
        1.f, 1.f, 1.f,
        0.f, 1.f, 1.f,
    };
	glNormal3f(0, -1, 0);
    glVertexPointer(3, GL_FLOAT, 0, back_vertices);
    glDrawArrays(GL_QUADS, 0, 4);
**/
    glColor3f(1,1,1);
    //glEnable(GL_COLOR_MATERIAL);
	glPopMatrix();
}
void Door::tick(void)
{

}

bool Door::collide(void)
{
    PlayerProperties * props = getPlayerState();
    if(id == 0 && props->r == 1 && props->g == 0 && props->b == 0)
    {
        SoundPlayer::playSound(doorSample);
        return false;
    }
    else if(id == 1 && props->r == 0 && props->g == 1 && props->b == 0)
    {
        SoundPlayer::playSound(doorSample);
        return false;
    }
    else if(id == 2 && props->r == 0 && props->g == 0 && props->b == 1)
    {
        SoundPlayer::playSound(doorSample);
        return false;
    }
    return true;

}

int Door::getId(void)
{
    return 20 + id;
}
