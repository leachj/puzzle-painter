#pragma once
#include "Block.h"

class Goal :
    public Block
{
public:
    Goal(void);
    void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
public:
    ~Goal(void);
};
