#pragma once
#include "block.h"

class Coin :
	public Block
{
public:
	Coin(int);
	~Coin(void);
	void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
private:
	int id;
	int rotation;
};
