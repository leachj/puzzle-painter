#pragma once
#include "Block.h"

class BlockFactory
{
public:
    BlockFactory(void);
    Block * getBlock(int);
public:
    ~BlockFactory(void);
};
