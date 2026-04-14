#pragma once
#include "block.h"

class Painter :
    public Block
{
public:
    Painter(int);
    void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
public:
    ~Painter(void);
private:
    int id;
};
