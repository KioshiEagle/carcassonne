#ifndef TILE_H
#define TILE_H

#include "types.h"
#include "constants.h"


#define M_CP(x) (1 << (x))

#define CITY_N (M_CP(N_LEFT) | M_CP(N_MID) | M_CP(N_RIGHT))
#define CITY_E (M_CP(E_TOP)  | M_CP(E_MID) | M_CP(E_BOT))
#define CITY_S (M_CP(S_RIGHT)| M_CP(S_MID) | M_CP(S_LEFT))
#define CITY_W (M_CP(W_BOT)  | M_CP(W_MID) | M_CP(W_TOP))

#define ROAD_N M_CP(N_MID)
#define ROAD_E M_CP(E_MID)
#define ROAD_S M_CP(S_MID)
#define ROAD_W M_CP(W_MID)


typedef struct Segment {
    TerrainType type;
    unsigned int connections;
    int hasShield;
    int ownerId;
} Segment;

typedef struct Tile{
    int id;
    Segment segments[TILE_MAX_SEGMENTS]; 
    int segmentCount;
    int rotation;
} Tile;


Tile* createTileFromType(int typeId);
unsigned int rotateConnections(unsigned int connections);
void rotateTile(Tile *tile);  
void destroyTile(Tile *t);
extern const Tile ALL_TILES[24];
extern const int QUANTITIES[24];


#endif

