#include "Enemy.h"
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
#include <ctime> 
#include <libmd3/convert.h>
#include <libmd3/mesh.h>
#include <libmd3/structure.h>
#include <libmd3/loader.h>
#include "MD3Loader.h"
#include "SoundPlayer.h"
#include "SDL_mixer.h"

Mix_Chunk *enemySample = 0;

libmd3_file * enemyModel = 0;

Enemy::Enemy(int i)
{
    id = i;
	srand((unsigned)time(0)); 
	lastDirection = -1;
	if(enemyModel == 0)
	{
		enemyModel = libmd3_file_load("models/enemy.md3");
	}
    if(enemySample == 0)
	{
		enemySample = Mix_LoadWAV("sounds/enemy.wav");
	}
}

Enemy::~Enemy(void)
{
}

void Enemy::render(void)
{
	glPushMatrix();
	glTranslatef(0.5,0.5,0);
	//glScalef(0.05,0.05,0.05);
	MD3Loader::draw_md3_file(enemyModel);
/**
    glPushMatrix();
    glTranslatef(0.25,0.25,0);
    glScalef(0.5,0.5,0.5);

    static const float front_vertices[] = {
        0.f, 0.f, 1.f,
        1.f, 0.f, 1.f,
        1.f, 1.f, 1.f,
        0.f, 1.f, 1.f,
    };

	glNormal3f(0, 0, 1);
    glVertexPointer(3, GL_FLOAT, 0, front_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float left_vertices[] = {
        0.f, 0.f, 0.f,
        0.f, 0.f, 1.f,
        0.f, 1.f, 1.f,
        0.f, 1.f, 0.f,
    };
	glNormal3f(-1, 0, 0);
    glVertexPointer(3, GL_FLOAT, 0, left_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float right_vertices[] = {
        1.f, 0.f, 1.f,
        1.f, 0.f, 0.f,
        1.f, 1.f, 0.f,
        1.f, 1.f, 1.f,
    };
	glNormal3f(1, 0, 0);
    glVertexPointer(3, GL_FLOAT, 0, right_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float top_vertices[] = {
        0.f, 1.f, 1.f,
        1.f, 1.f, 1.f,
        1.f, 1.f, 0.f,
        0.f, 1.f, 0.f,
    };
	glNormal3f(0, 1, 0);
    glVertexPointer(3, GL_FLOAT, 0, top_vertices);
    glDrawArrays(GL_QUADS, 0, 4);

    static const float bottom_vertices[] = {
        0.f, 0.f, 0.f,
        1.f, 0.f, 0.f,
        1.f, 0.f, 1.f,
        0.f, 0.f, 1.f,
    };
	glNormal3f(0, -1, 0);
    glVertexPointer(3, GL_FLOAT, 0, bottom_vertices);
    glDrawArrays(GL_QUADS, 0, 4);
	**/
    glPopMatrix();
}
void Enemy::tick(void)
{
	Position oldPos = getPosition(this);
	PlayerProperties * pProps = getPlayerState();
	Position newPos;
	int direction;
	int tries = 0;

	if((id == 0 && (ticks % 10) == 0) || (id == 1 && (ticks % 5) == 0) || (id == 2) || (id == 3 && (ticks % 10) == 0) || (id == 4 && (ticks % 5) == 0) ||id == 5)
	{
		bool moveOk = false;
		do
		{
			newPos.x = oldPos.x;
			newPos.y = oldPos.y;
			if((id == 3 || id == 4 || id==5) && lastDirection != -1)
			{
				direction = lastDirection;
			}
			else
			{
				direction = (rand()%4);
			}
			switch(direction)
			{
			case 0:
				newPos.x = (oldPos.x + 1);
				break;  
			case 1:
				newPos.x = (oldPos.x - 1);
				break;
			case 2:
				newPos.y = (oldPos.y + 1);
				break;
			case 3:
				newPos.y = (oldPos.y - 1);
				break;
			}
	        
			moveOk = movePosition(oldPos, newPos);
			if(!moveOk)
			{
				lastDirection = -1;
			}
			else
			{
				lastDirection = direction;
			}

			if(pProps->x == newPos.x && pProps->y == newPos.y && moveOk && pProps->alive)
			{
				SoundPlayer::playSound(enemySample);
				pProps->alive = false;
			}
			tries ++;

		}
		while(!moveOk && tries < 6);
	}
	ticks ++;
}

bool Enemy::collide(void)
{
    PlayerProperties * props = getPlayerState();
	if(props->alive)
	{
		SoundPlayer::playSound(enemySample);
		props->alive = false;
	}
    return true;

}

int Enemy::getId(void)
{
    return 30 + id;
}

int Enemy::getNumber()
{
	return 6;
}
