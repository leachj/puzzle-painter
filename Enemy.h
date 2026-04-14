#pragma once
#include "block.h"

class Enemy :
    public Block
{
public:
    Enemy(int);
    void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
public:
    ~Enemy(void);
private:
    int id;
	int ticks;
	int lastDirection;
};
