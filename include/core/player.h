#ifndef PLAYER_H
#define PLAYER_H

#include "board.h"
#include "types.h"

typedef struct Meeple{
    int playerId;
    int tileX, tileY;
    int segmentIndex;
} Meeple;

typedef struct Player{
    int id;
    int score;
    int meepleCount;

} Player;

Player* initPlayers(int count, char **colors);
void addPoints(Player *p, int points);

int canPlaceMeeple(Board *b, int x, int y, int segmentIdx);
void placeMeeple(Player *p, Board *b, int x, int y, int segmentIdx);
void returnMeeplesFromZone(Board *b, Position *zonePositions, int count, Player *players, TerrainType type);

#endif
