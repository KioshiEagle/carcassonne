#include <stdbool.h>
#include "types.h"
#ifndef BOARD_H
#define BOARD_H

struct Tile;

typedef struct Tile Tile;

typedef struct Board{
    Tile** grid;      
    int size;         
    int min_x;
    int max_x;
    int min_y;
    int max_y;
} Board;

Board create_board(void);

void free_board(Board* b);

void set_tile(Board*b,Tile * t,int x, int y);

Tile* get_tile(Board *b,int x,int y);

TerrainType getTerrainAtSide(Tile* tile, unsigned int sideBit);
bool checkEdge(Tile* t1, Tile* t2, unsigned int side1[3], unsigned int side2[3]);
bool canPlaceTile(Board* board, Tile* tile, int x, int y);


#endif
