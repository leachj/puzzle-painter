#pragma once
#include "block.h"

class OneWay :
    public Block
{
public:
    OneWay(int);
    void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
public:
    ~OneWay(void);
private:
    int id;
	int rotation;
};