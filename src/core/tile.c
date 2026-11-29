#include "tile.h"
#include "types.h"
#include "constants.h"
#include <stdlib.h>


Tile* createTileFromType(int typeId){
    Tile* tile = (Tile*)malloc(sizeof(Tile));
    if (tile == NULL) {
        return NULL;
    }
    
    tile->id = typeId;
    tile->rotation = 0;
    tile->segmentCount = ALL_TILES[typeId].segmentCount;
    for (int i = 0; i < tile->segmentCount; i++) {
        tile->segments[i] = ALL_TILES[typeId].segments[i];
        tile->segments[i].ownerId = -1;
    }
    return tile;
}


unsigned int rotateConnections(unsigned int connections) {
    unsigned int rotated = 0;
    for (int i = 0; i < 12; i++) {
        if (connections & (1 << i)) {
            rotated |= (1 << ((i + 3) % 12));
        }
    }
    if (connections & (1 << 12)) {
        rotated |= (1 << 12);
    }
    return rotated;
}

void rotateTile(Tile* tile) {
    tile->rotation = (tile->rotation + 1) % 4;
    for (int i = 0; i < tile->segmentCount; i++) {
        tile->segments[i].connections = rotateConnections(tile->segments[i].connections);
    }
}

void destroyTile(Tile* tile) {
    free(tile);
}

