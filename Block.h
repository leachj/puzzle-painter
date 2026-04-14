#pragma once

class Block
{
public:
    Block(void);
    virtual void render(void) = 0;
    virtual void tick(void) = 0;
    virtual bool collide(void) = 0;
    virtual int getId(void) = 0;
public:
    ~Block(void);
};
