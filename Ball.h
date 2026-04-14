#pragma once
#include "block.h"

class Ball :
	public Block
{
public:
	Ball(int);
	~Ball(void);
	void render(void);
    void tick(void);
    bool collide(void);
    int getId(void);
	static int getNumber();
private:
	int id;
};
