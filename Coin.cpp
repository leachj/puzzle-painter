#include "Coin.h"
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

libmd3_file * coinModel = 0;
Mix_Chunk *coinSample;

Coin::Coin(int i)
{
	id = i;
	rotation = 0;
	if(coinModel == 0)
	{
		coinModel = libmd3_file_load("models/coin.md3");
        coinSample=Mix_LoadWAV("sounds/coin.wav");
	}
}

Coin::~Coin(void)
{
}

int Coin::getNumber()
{
	return 1;
}

void Coin::render(void)
{

	glPushMatrix();
	glTranslatef(0.5,0.5,0);
	glScalef(0.5,0.5,0.5);
	glRotatef(rotation,0,0,1);

	MD3Loader::draw_md3_file(coinModel);

    glColor3f(1,1,1);
	glPopMatrix();
}
void Coin::tick(void)
{
	rotation = (rotation + 4) % 360;
}

bool Coin::collide(void)
{
    PlayerProperties * props = getPlayerState();
	removeBlock(getPosition(this));
	props->coins++;
    SoundPlayer::playSound(coinSample);
	return false;


}

int Coin::getId(void)
{
    return 60 + id;
}