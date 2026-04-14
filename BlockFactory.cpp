#include "BlockFactory.h"
#include "Block.h"
#include "Wall.h"
#include "Painter.h"
#include "Door.h"
#include "Enemy.h"
#include "Goal.h"
#include "Ball.h"
#include "OneWay.h"
#include "Coin.h"

BlockFactory::BlockFactory(void)
{
}

BlockFactory::~BlockFactory(void)
{
}

Block * BlockFactory::getBlock(int type)
{
    Block * b = 0;
	if(type < 10 && type < Wall::getNumber())
    {
		b = new Wall(type);
    }
    if(type >= 10 && type < (Painter::getNumber() + 10))
    {
        b = new Painter(type- 10);
    }
    if(type >= 20 && type < (Door::getNumber() + 20))
    {
        b = new Door(type- 20);
    }
    if(type >= 30 && type < (Enemy::getNumber() + 30))
    {
        b = new Enemy(type- 30);
    }
	if(type >= 40 && type < (Ball::getNumber() + 40))
    {
        b = new Ball(type- 40);
    }
	if(type >= 50 && type < (OneWay::getNumber() + 50))
    {
        b = new OneWay(type- 50);
    }
	if(type >= 60 && type < (Coin::getNumber() + 60))
    {
        b = new Coin(type- 60);
    }
    if(type == 100)
    {
        b = new Goal();
    }
    return b;
}
