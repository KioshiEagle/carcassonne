#include "core/player.h"
#include <stdlib.h>
#include "core/tile.h"
#include "core/constants.h"

/*Player* initPlayers(int count, char **colors) {
    Player *players = malloc(sizeof(Player)*count);
    if (players == NULL){
        return NULL;
    }

    for (int i = 0; i < count; i ++){
        players[i].id  = i;
        players[i].score = 0;
        players[i].meepleCount = MEEPLE_COUNT;
    }
    return players;
}*/

void addPoints(Player *p, int points){
    if (points >= 0){
        p -> score += points;
    }
}


bool cityHasMeeple(Board *b, int x, int y, int segIdx, bool *visited) {
    Tile *t = get_tile(b, x, y);
    if (!t) {
        return false;
    }
    int idx = (y * b->size + x) * TILE_MAX_SEGMENTS + segIdx;
    if (visited[idx]){
        return false;
    }

    visited[idx] = true;
 
    if (t->segments[segIdx].ownerId != -1)
        return true;
 
    Segment seg = t->segments[segIdx];
 
    //NORD
    if (seg.connections & CITY_N) {
        Tile *nb = get_tile(b, x, y - 1);
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == CITY && (nb->segments[i].connections & CITY_S)){
                        if (cityHasMeeple(b, x, y-1, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
    //SUD
    if (seg.connections & CITY_S) {
        Tile *nb = get_tile(b, x, y + 1);
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == CITY && (nb->segments[i].connections & CITY_N)){
                        if (cityHasMeeple(b, x, y+1, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
    //EST
    if (seg.connections & CITY_E) {
        Tile *nb = get_tile(b, x+1, y );
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == CITY && (nb->segments[i].connections & CITY_W)){
                        if (cityHasMeeple(b, x+1, y, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
    //WEST
    if (seg.connections & CITY_W) {
        Tile *nb = get_tile(b, x-1, y );
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == CITY && (nb->segments[i].connections & CITY_E)){
                        if (cityHasMeeple(b, x-1, y, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
 
    return false;
}



bool roadHasMeeple(Board *b, int x, int y, int segIdx, bool *visited) {
    Tile *t = get_tile(b, x, y);
    if (!t) {
        return false;
    }
    int idx = (y * b->size + x) * TILE_MAX_SEGMENTS + segIdx;
    if (visited[idx]){
        return false;
    }

    visited[idx] = true;
 
    if (t->segments[segIdx].ownerId != -1)
        return true;
 
    Segment seg = t->segments[segIdx];
 
    //NORD
    if (seg.connections & (1 << N_MID)) {
        Tile *nb = get_tile(b, x, y - 1);
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == ROAD && (nb->segments[i].connections & (1<<S_MID))){
                        if (roadHasMeeple(b, x, y-1, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
    //SUD
    if (seg.connections & (1<<S_MID)) {
        Tile *nb = get_tile(b, x, y + 1);
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == ROAD && (nb->segments[i].connections & (1<<N_MID))){
                        if (roadHasMeeple(b, x, y+1, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
    //EST
    if (seg.connections & (1 << E_MID)) {
        Tile *nb = get_tile(b, x+1, y );
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == ROAD && (nb->segments[i].connections & (1 << W_MID))){
                        if (roadHasMeeple(b, x+1, y, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
    //WEST
    if (seg.connections & (1 << W_MID)) {
        Tile *nb = get_tile(b, x-1, y );
        if (nb){
            for (int i = 0; i < nb->segmentCount; i++){

                if (nb->segments[i].type == ROAD && (nb->segments[i].connections & (1 << E_MID))){
                        if (roadHasMeeple(b, x-1, y, i, visited)) {
                            return true;
                        }
                }
            }
        }
    }
 
    return false;
}


bool fieldHasMeeple(Board *b, int x, int y, int segIdx, bool *visitedField) {
    Tile *t = get_tile(b, x, y);
    if (!t){
        return false;
    }

    int idx = (y * b->size + x) * TILE_MAX_SEGMENTS + segIdx;
    if (visitedField[idx]){
        return false;
    
    }
    visitedField[idx] = true;

    if (t->segments[segIdx].ownerId != -1){
        return true;
    }

    Segment currentSegment = t->segments[segIdx];
    int dx[12] = { 0,  0,  0,   1,   1,   1,   0,   0,   0,  -1,  -1,  -1};
    int dy[12] = {-1, -1, -1,   0,   0,   0,   1,   1,   1,   0,   0,   0};
    ConnectionPoint oppositeCons[12] = {8, 7, 6, 11, 10, 9, 2, 1, 0, 5, 4, 3};

    for (int i = 0; i < 12; i++){
        if (currentSegment.connections & (1 << i)){
            int nx = x + dx[i];
            int ny = y + dy[i];
            Tile* close = get_tile(b, nx, ny);
            
            if (close != NULL) {
                ConnectionPoint opp = oppositeCons[i];
                for (int j = 0; j < close->segmentCount; j++){
                    if (close->segments[j].type == FIELD && (close->segments[j].connections & (1 << opp))){
                        if (fieldHasMeeple(b, nx, ny, j, visitedField)){
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}


int canPlaceMeeple(Board *b, int x, int y, int segmentIndex){
    Tile *t = get_tile(b,x,y);
    if (t == NULL || segmentIndex < 0 || segmentIndex >= t -> segmentCount){
        return -1;
    }
    TerrainType type = t->segments[segmentIndex].type;
    if (type == ABBEY) {
        if(t->segments[segmentIndex].ownerId == -1){
            return 1;
        }
        return 0;
    }

    
    
    bool *visited = calloc(b->size * b-> size * TILE_MAX_SEGMENTS, sizeof(bool));
    if (!visited){
        return 0;
    }
    bool hasMeeple = false;
    if (type == CITY){
        hasMeeple = cityHasMeeple(b, x, y, segmentIndex, visited);
    }else if (type == ROAD){
        hasMeeple = roadHasMeeple(b,x,y,segmentIndex,visited);
    }else if (type == FIELD){
        hasMeeple = fieldHasMeeple(b, x, y, segmentIndex, visited); 
    }
    
    free(visited);
    if (hasMeeple){
        return 0;
    }else{
        return 1;
    }
}


void placeMeeple(Player *p, Board *b, int x, int y, int segmentIndex){
    if (p -> meepleCount > 0 ){
        Tile *t = get_tile(b,x,y); 
        if (t != NULL){
            t -> segments[segmentIndex].ownerId = p -> id;
            p -> meepleCount --;
        }
    }
}


void returnMeeplesFromZone(Board *b, Position *zonePositions, int count, Player *players, TerrainType type) {
    
    for (int i = 0; i < count; i++) {
        Tile *t = get_tile(b, zonePositions[i].x, zonePositions[i].y);
        
        if (t != NULL) {
            for (int s = 0; s < t->segmentCount; s++) {
                if (t->segments[s].type != type) {
                    continue;
                }
                int idPlayer = t->segments[s].ownerId;
                
                if (idPlayer != -1) {
                    players[idPlayer].meepleCount++;
                    
                    t->segments[s].ownerId = -1;
                }
            }
        }
    }
}

