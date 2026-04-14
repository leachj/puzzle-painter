#include "SoundPlayer.h"
#ifdef WIN32
#include <Windows.h>
#define M_PI 3.14159265f
#endif
#include <SDL.h>
#include <SDL_mixer.h>

Mix_Music *music = NULL;

SoundPlayer::SoundPlayer(void)
{



}

SoundPlayer::~SoundPlayer(void)
{
}

void SoundPlayer::playMusic(const char * filename)
{
    Mix_VolumeMusic(MIX_MAX_VOLUME/3);
    music = Mix_LoadMUS(filename);
	Mix_FadeInMusic(music, -1,2000);
}

void SoundPlayer::stopMusic()
{
    Mix_HaltMusic();
	Mix_FreeMusic(music);
	
	music = NULL;
}

void SoundPlayer::playSound(Mix_Chunk *sample)
{
    Mix_PlayChannel(-1, sample, 0);
}

bool SoundPlayer::musicPlaying()
{
	if(Mix_PlayingMusic() == 1)
	{
		return true;
	}
	return false;
}
