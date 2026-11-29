#ifndef TYPES_H
#define TYPES_H

typedef enum { EMPTY=0, FIELD, ROAD, CITY, ABBEY } TerrainType;

typedef enum ConnectionPoint{
    N_LEFT = 0, N_MID = 1, N_RIGHT = 2,
    E_TOP = 3,  E_MID = 4, E_BOT = 5,
    S_RIGHT = 6,S_MID = 7, S_LEFT = 8,
    W_BOT = 9,  W_MID = 10, W_TOP = 11,
    CENTER = 12
} ConnectionPoint;

typedef struct { int x, y; } Position;

#endif
