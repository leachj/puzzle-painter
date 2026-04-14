#include "Block.h"

typedef struct player_properties {
    float r;
    float g;
    float b;
    int x;
    int y;
	int coins;
    bool alive;
	bool goal;
} PlayerProperties;

typedef struct positon {
    int x;
    int y;
} Position;

PlayerProperties* getPlayerState(void);
Position getPosition(Block *);
bool movePosition(Position oldPos, Position newPos);
void removeBlock(Position oldPos);
bool blockAt(Position pos);
bool movePlayer(Position newPos);

static const int grid_width = 20;
static const int grid_height = 20;
