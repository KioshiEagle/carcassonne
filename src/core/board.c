#include "core/board.h"
#include "core/constants.h"
#include <stdlib.h>
#include <stdbool.h>
#include "core/types.h"
#include "core/tile.h"




Board create_board(void){
    Board b;
    b.size = BOARD_SIZE;

    b.grid = calloc(BOARD_SIZE*BOARD_SIZE,sizeof(Tile*));

    if(b.grid==NULL){
        exit(-3);
    }

    b.min_x = BOARD_SIZE/2;
    b.min_y = BOARD_SIZE/2;
    b.max_x = BOARD_SIZE/2;
    b.max_y = BOARD_SIZE/2;

    return b;
}

void free_board(Board* b){

    for (int i  = 0 ; i < b->size * b->size; i ++){
        if (b -> grid[i] != NULL){
            destroyTile(b->grid[i]);
        }
    }
    free(b->grid);
}

void set_tile(Board*b,Tile * t, int x, int y){
    if (x < 0 || x >= b->size || y < 0 || y >= b->size) {
        exit(-3);
        return;
    }
    if(x>b->max_x){
        b->max_x=x;
    }
    if(y>b->max_y){
        b->max_y=y;
    }
    if(x<b->min_x){
        b->min_x=x;
    }
    if(y<b->min_y){
        b->min_y=y;
    }
    b->grid[y*b->size+x] = t;
}

Tile* get_tile(Board *b,int x,int y){
    if (x < 0 || x >= b->size || y < 0 || y >= b->size) {
        return NULL;
    }
    return b->grid[y*b->size+x];
}   

TerrainType getTerrainAtSide(Tile* tile, unsigned int sideIndex){
    for (int i = 0; i < tile -> segmentCount; i++){
        if (tile -> segments[i].connections & M_CP(sideIndex)){
            return tile->segments[i].type;
        }
    }
    return EMPTY;
}

bool checkEdge(Tile* t1, Tile* t2, unsigned int side1[3], unsigned int side2[3]){
    for (int i = 0 ; i < 3; i ++){
        if (getTerrainAtSide(t1,side1[i])!= getTerrainAtSide(t2,side2[i])){
            return false;
        }
    }
    return true;
}




bool canPlaceTile(Board* board, Tile* tile, int x, int y){
    if (get_tile(board, x, y) != NULL){
        return false;
    }

    bool hasNeighbor = false; 

    Tile* north = get_tile(board, x , y-1); 
    unsigned int northIndex[3] = {N_LEFT, N_MID, N_RIGHT};
    unsigned int southIndex[3] = {S_LEFT, S_MID, S_RIGHT};

    if (north != NULL){
        hasNeighbor = true;
        if (!checkEdge(tile,north,northIndex, southIndex)){
            return false;
        }
    }

    Tile* south = get_tile(board, x, y +1);

    if (south != NULL){
        hasNeighbor = true;
        if (!checkEdge(tile, south, southIndex, northIndex)){
            return false;
        }
    }

    Tile* east = get_tile(board, x + 1,y);

    unsigned int eastIndex[3] = {E_BOT, E_MID, E_TOP};
    unsigned int westIndex[3] = {W_BOT, W_MID, W_TOP};

    if (east != NULL){
        hasNeighbor = true;
        if (!checkEdge(tile, east, eastIndex, westIndex)){
            return false;
        }
    }

    Tile* west = get_tile(board, x - 1,y);

    if (west != NULL){
        hasNeighbor = true; 
        if (!checkEdge(tile, west, westIndex, eastIndex )){
            return false;
        }
    }

        
    

    return hasNeighbor;

}


