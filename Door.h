#pragma once
#include "block.h"

class Door :
    public Block
{
public:
    Door(int);
    void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
public:
    ~Door(void);
private:
    int id;
};
