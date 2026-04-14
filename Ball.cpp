#include "Ball.h"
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
#include <cmath>
#include <libmd3/convert.h>
#include <libmd3/mesh.h>
#include <libmd3/structure.h>
#include <libmd3/loader.h>
#include "MD3Loader.h"
#include "SDL_mixer.h"
#include "SoundPlayer.h"

libmd3_file * model = 0;
Mix_Chunk *ballSample;

Ball::Ball(int i)
{
	id = i;
	if(model == 0)
	{
		model = libmd3_file_load("models/boulder.md3");
        ballSample=Mix_LoadWAV("sounds/ball.wav");
	}
}

Ball::~Ball(void)
{
}

int Ball::getNumber()
{
	return 1;
}

void Ball::render(void)
{

	glPushMatrix();
	glTranslatef(0.5,0.5,0);
	//glScalef(0.5,0.5,0.5);
	/**
	int i, j;
	int lats = 20;
	int longs = 20;

	for(i = 0; i <= lats; i++) 
	{
		double lat0 = M_PI * (-0.5 + (double) (i - 1) / lats);
        double z0  = sin(lat0);
        double zr0 =  cos(lat0);
    
        double lat1 = M_PI * (-0.5 + (double) i / lats);
        double z1 = sin(lat1);
        double zr1 = cos(lat1);
    
        glBegin(GL_QUAD_STRIP);
        for(j = 0; j <= longs; j++) 
		{
            double lng = 2 * M_PI * (double) (j - 1) / longs;
            double x = cos(lng);
            double y = sin(lng);
    
            glNormal3f(x * zr0, y * zr0, z0);
            glVertex3f(x * zr0, y * zr0, z0);
            glNormal3f(x * zr1, y * zr1, z1);
            glVertex3f(x * zr1, y * zr1, z1);
        }
        glEnd();
    }**/

	MD3Loader::draw_md3_file(model);

    glColor3f(1,1,1);
	glPopMatrix();
}
void Ball::tick(void)
{

}

bool Ball::collide(void)
{
    PlayerProperties * props = getPlayerState();
	Position oldPos = getPosition(this);
	Position newPos;

	newPos.x = oldPos.x;
	newPos.y = oldPos.y;

	int difx = oldPos.x - props->x;
	int dify = oldPos.y - props->y;

	if(difx == 1)
	{
		newPos.x++;
	}
	else if(difx == -1)
	{
		newPos.x--;
	}
	else if(dify == 1)
	{
		newPos.y++;
	}
	else if(dify == -1)
	{
		newPos.y--;
	}

	bool ok;
	ok = movePosition(oldPos, newPos);

	if(ok)
	{
        SoundPlayer::playSound(ballSample);
		return false;
	}
	else
	{
		return true;
	}

}

int Ball::getId(void)
{
    return 40 + id;
}