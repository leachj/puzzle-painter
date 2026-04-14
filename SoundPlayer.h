#pragma once
#include <SDL_mixer.h>

class SoundPlayer
{
public:
    SoundPlayer(void);
    static void playMusic(const char *);
    static void stopMusic();
    static void playSound(Mix_Chunk *);
	static bool musicPlaying();
public:
    ~SoundPlayer(void);
};
