#include "game.h"
#include <stdbool.h>
#include "tile.h"
#include <stdlib.h>
#include "constants.h"

Game* initGame(int playerCount){
    Game *g = malloc(sizeof(Game));
    if (g == NULL) {
        return NULL;
    }
    g->board = create_board();
    for (int i = 0; i < playerCount; i++) {
        g->players[i].id = i;
        g->players[i].score = 0;
        g->players[i].meepleCount = MEEPLE_COUNT;
    }
    g->playerCount   = playerCount;
    g->currentPlayer = 0;
    g->nextTileIndex = 0;
    g->nbTurns = 0;
    for (int i = 0; i < TILE_COUNT; i++) {
        g->stack[i] = NULL;
    }
    int index = 0;
    for (int i = 0; i < NB_TILE_TYPES; i++) {
        for (int j = 0; j < QUANTITIES[i]; j++) {
            if (index < TILE_COUNT){
                g->stack[index] = createTileFromType(i);
                index++;
            }
        }
    }
    shuffleStack(g);
    return g;
}

void destroy_game(Game *g) {
    if (g == NULL) {
        return;
    }

    for (int i = 0; i < TILE_COUNT; i++) {
        if (g->stack[i] != NULL) {
            destroyTile(g->stack[i]);
            g->stack[i] = NULL;
        }
    }
    
    if (g->board.grid != NULL) {
        free(g->board.grid);
        g->board.grid = NULL;
    }
    free(g);
}
//Fisher-Yates
void shuffleStack(Game *g){
    if (g == NULL) {
        return;
    }
        for (int i = TILE_COUNT - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Tile *temp = g->stack[i];
        g->stack[i] = g->stack[j];
        g->stack[j] = temp;
    }
}

Tile* drawTile(Game *g){
    if (g == NULL || g->nextTileIndex >= TILE_COUNT || g->stack[g->nextTileIndex] == NULL) { 
        return NULL;
    }
    
    Tile *tile = g->stack[g->nextTileIndex];
    g->nextTileIndex++;
    return tile;
}


bool isAbbeyCompleted(Board *b, int x, int y){
    for (int dx = -1 ; dx <= 1; dx ++ ){
        for (int dy = -1 ; dy <= 1; dy ++){
            if (get_tile(b, x + dx, y + dy) == NULL){
                return false;
            }
        }
    }
    return true; 
}


int calculateAbbeyScore(Board *b, int x, int y, int isFinal){
    int score =  0;

    for (int dx = -1 ; dx <= 1; dx ++ ){
        for (int dy = -1 ; dy <= 1; dy ++){
            if (get_tile(b, x + dx, y + dy) != NULL){
                score ++;
            }
        }
    }
    if (!isFinal && score < 9){
        return 0;
    }


    return score;
}


int calculateRoadScore(Board *b, int x, int y, int segmentIdx, int isFinal){
    bool *visitedSeg = calloc(b->size * b->size * TILE_MAX_SEGMENTS, sizeof(bool));
    bool *visitedTile = calloc(b->size * b->size, sizeof(bool));
    if (!visitedSeg || !visitedTile) {
         free(visitedSeg); 
         free(visitedTile); 
         return 0; 
    }
    int score = 0;
    bool isClosed = true; 

    exploreRoad(b, x, y, segmentIdx, visitedSeg, visitedTile, &score, &isClosed);

    free(visitedSeg);
    free(visitedTile);

    if (!isFinal && !isClosed){
        return 0;
    }
    return score;

}


void exploreRoad(Board *b, int x, int y, int segmentIdx, bool *visitedSeg, bool *visitedTile, int *score, bool *isClosed) {
    Tile *currentTile = get_tile(b, x, y);

    if (currentTile == NULL) {
        *isClosed = false;
        return;
    }

    int idx = (y * b->size + x) * TILE_MAX_SEGMENTS + segmentIdx;
    if (visitedSeg[idx]){
        return;
    }
    visitedSeg[idx] = true;
    int tileIdx = y * b->size + x;
    if (!visitedTile[tileIdx]) {
        visitedTile[tileIdx] = true;
        (*score)++;
    }

    Segment currentSegment = currentTile->segments[segmentIdx]; 

    // Nord
    if (currentSegment.connections & (1 << N_MID)) {
        Tile *neighbor = get_tile(b, x, y - 1);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & (1 << S_MID)) {
                    exploreRoad(b, x, y - 1, i, visitedSeg,visitedTile, score, isClosed);
                    break;
                }
            }
        }
    }

    // Sud
    if (currentSegment.connections & (1 << S_MID)) {
        Tile *neighbor = get_tile(b, x, y + 1);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & (1 << N_MID)) {
                    exploreRoad(b, x, y + 1, i, visitedSeg,visitedTile, score, isClosed);
                    break;
                }
            }
        }
    }

    // Est
    if (currentSegment.connections & (1 << E_MID)) {
        Tile *neighbor = get_tile(b, x + 1, y);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & (1 << W_MID)) {
                    exploreRoad(b, x + 1, y, i, visitedSeg,visitedTile, score, isClosed);
                    break;
                }
            }
        }
    }

    // Ouest
    if (currentSegment.connections & (1 << W_MID)) {
        Tile *neighbor = get_tile(b, x - 1, y);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & (1 << E_MID)) {
                    exploreRoad(b, x - 1, y, i, visitedSeg,visitedTile, score, isClosed);
                    break;
                }
            }
        }
    }
}


int calculateCityScore(Board *b, int x, int y, int segmentIdx, int isFinal){
    bool *visitedSeg = calloc(b->size * b->size * TILE_MAX_SEGMENTS, sizeof(bool));
    bool *visitedTile = calloc(b->size * b->size, sizeof(bool));
    if (!visitedSeg || !visitedTile) { 
        free(visitedSeg);
        free(visitedTile); 
        return 0; 
    }


    int tileCount = 0;
    int shieldCount = 0;
    bool isClosed = true;

    exploreCity(b, x, y, segmentIdx, visitedSeg, visitedTile, &tileCount, &shieldCount, &isClosed);

    free(visitedSeg);
    free(visitedTile);


    if(!isFinal){
        if(!isClosed){
            return 0;
        }
        return (tileCount*2) + (shieldCount*2);
    }else{
        return tileCount + shieldCount;
    }

}



void exploreCity(Board *b, int x, int y, int segmentIdx, bool *visitedSeg, bool *visitedTile,int *tileCount, int *shieldCount, bool *isClosed) {
    Tile *currentTile = get_tile(b, x, y);

    if (currentTile == NULL) {
        *isClosed = false;
        return;
    }

    int idx = (y * b->size + x) * TILE_MAX_SEGMENTS + segmentIdx;
    if (visitedSeg[idx]){
        return;
    }
    visitedSeg[idx] = true;
    int tileIdx = y * b->size + x;
    if (!visitedTile[tileIdx]) {
        visitedTile[tileIdx] = true;
        (*tileCount)++;

        if (currentTile->segments[segmentIdx].hasShield){
            (*shieldCount)++;
        }
    }

    Segment currentSegment = currentTile->segments[segmentIdx];

    // Nord
    if (currentSegment.connections & CITY_N) {
        Tile *neighbor = get_tile(b, x, y - 1);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & CITY_S) {
                    exploreCity(b, x, y - 1, i, visitedSeg, visitedTile,tileCount, shieldCount, isClosed);
                    break;
                }
            }
        }
    }

    // Sud
    if (currentSegment.connections & CITY_S) {
        Tile *neighbor = get_tile(b, x, y + 1);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & CITY_N) {
                    exploreCity(b, x, y + 1, i, visitedSeg, visitedTile, tileCount, shieldCount, isClosed);
                    break;
                }
            }
        }
    }

    // Est
    if (currentSegment.connections & CITY_E) {
        Tile *neighbor = get_tile(b, x + 1, y);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & CITY_W) {
                    exploreCity(b, x + 1, y, i, visitedSeg, visitedTile, tileCount, shieldCount, isClosed);
                    break;
                }
            }
        }
    }

    // Ouest
    if (currentSegment.connections & CITY_W) {
        Tile *neighbor = get_tile(b, x - 1, y);
        if (neighbor == NULL) {
            *isClosed = false;
        } else {
            for (int i = 0; i < neighbor->segmentCount; i++) {
                if (neighbor->segments[i].connections & CITY_E) {
                    exploreCity(b, x - 1, y, i, visitedSeg, visitedTile, tileCount, shieldCount, isClosed);
                    break;
                }
            }
        }
    }
}


void getZoneOwners(Board *b, int x, int y, int segIndx, TerrainType type, bool *visited, int *ownerCount, int playerCount, Position *positions, int *posCount){
    Tile *t = get_tile(b, x, y);
    if (!t){
        return;
    }

    int indx = (y* b->size + x)* TILE_MAX_SEGMENTS + segIndx;
    if (visited[indx]){
        return;
    }

    visited[indx] = true;


    bool seen = false;
    for (int i = 0; i < *posCount && !seen; i ++){
        seen = (positions[i].x == x && positions[i].y == y);
       
    } 
    if (!seen){
            positions[*posCount].x = x;
            positions[(*posCount) ++].y =y;
    }

    int owner = t -> segments[segIndx].ownerId;
    if (owner >= 0){
        if(owner < playerCount){
            ownerCount[owner] ++;
        }
    }

    Segment seg = t -> segments[segIndx];
    Tile *nb;
    
    //CITY
    if (type == CITY){
        if (seg.connections & CITY_N){
            nb = get_tile(b, x, y-1);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == CITY && (nb -> segments[i].connections & CITY_S)){
                        getZoneOwners(b, x, y-1, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
        if (seg.connections & CITY_S){
            nb = get_tile(b, x, y+1);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == CITY && (nb -> segments[i].connections & CITY_N)){
                        getZoneOwners(b, x, y+1, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
        if (seg.connections & CITY_E){
            nb = get_tile(b, x+1, y);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == CITY && (nb -> segments[i].connections & CITY_W)){
                        getZoneOwners(b, x+1, y, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
        if (seg.connections & CITY_W){
            nb = get_tile(b, x-1, y);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == CITY && (nb -> segments[i].connections & CITY_E)){
                        getZoneOwners(b, x-1, y, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
    }else{//ROAD
        if (seg.connections & (1<<N_MID)){
            nb = get_tile(b, x, y-1);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == ROAD && (nb -> segments[i].connections & (1<<S_MID))){
                        getZoneOwners(b, x, y-1, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
        if (seg.connections & ((1<<S_MID))){
            nb = get_tile(b, x, y+1);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == ROAD && (nb -> segments[i].connections & (1<<N_MID))){
                        getZoneOwners(b, x, y+1, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
        if (seg.connections & (1<<E_MID)){
            nb = get_tile(b, x+1, y);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == ROAD && (nb -> segments[i].connections & ((1<<W_MID)))){
                        getZoneOwners(b, x+1, y, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
        if (seg.connections & (1<<W_MID)){
            nb = get_tile(b, x-1, y);
            if (nb){
                for (int i = 0; i < nb -> segmentCount; i++){
                    if (nb -> segments[i].type == ROAD && (nb -> segments[i].connections & (1<<E_MID))){
                        getZoneOwners(b, x-1, y, i, type, visited, ownerCount, playerCount, positions, posCount);
                        break;
                    }
                }
            }
        }
    }
}

int calculateFieldScore(Board *b, int x, int y, int segmentIdx){
    bool *visitedField = calloc( b->size * b->size * TILE_MAX_SEGMENTS, sizeof(bool));
    bool *visitedCity = calloc( b->size * b->size * TILE_MAX_SEGMENTS, sizeof(bool));
    bool *visitedTileCity = calloc( b->size * b->size, sizeof(bool));
    
    if (visitedField == NULL || visitedCity == NULL || visitedTileCity == NULL){
        if(visitedField) free(visitedField);
        if(visitedCity) free(visitedCity);
        if(visitedTileCity) free(visitedTileCity);
        return 0;
    }
    int score = 0;

    exploreField(b, x, y, segmentIdx, visitedField, visitedCity, visitedTileCity, &score);

    free(visitedField);
    free(visitedCity);
    free(visitedTileCity);

    return score;
}

void exploreField(Board *b, int x, int y, int segmentIdx, bool *visitedField, bool *visitedCity, bool *visitedTileCity, int *score){
    Tile* currentTile = get_tile(b, x, y);
    if (currentTile == NULL) return;

    int fieldIndex = (y * b->size + x) * TILE_MAX_SEGMENTS + segmentIdx;
    if (visitedField[fieldIndex]) return;
    
    visitedField[fieldIndex] = true; 
    Segment currentSegment = currentTile->segments[segmentIdx];
    for (int i = 0; i < currentTile->segmentCount; i++) {
        if (currentTile->segments[i].type == CITY) {
            int citySegmentIdx = (y * b->size + x) * TILE_MAX_SEGMENTS + i;
            if (!visitedCity[citySegmentIdx]) {
                int tileCount = 0;
                int shieldCount = 0;
                bool isClosed = true;
                
                exploreCity(b, x, y, i, visitedCity, visitedTileCity, &tileCount, &shieldCount, &isClosed);
                
                
                if (isClosed) {
                    (*score) += 3;
                }
            }
        }
    }

    int dx[12] = { 0,  0,  0,   1,   1,   1,   0,   0,   0,  -1,  -1,  -1};
    int dy[12] = {-1, -1, -1,   0,   0,   0,   1,   1,   1,   0,   0,   0};
    ConnectionPoint oppositeCons[12] = {8, 7, 6, 11, 10, 9, 2, 1, 0, 5, 4, 3};

    for (int i = 0; i < 12; i++) {
        if (currentSegment.connections & (1 << i)) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            Tile* neighbor = get_tile(b, nx, ny);
            
            if (neighbor != NULL) {
                ConnectionPoint opp = oppositeCons[i];
                for (int j = 0; j < neighbor->segmentCount; j++) {
                    if (neighbor->segments[j].type == FIELD && 
                       (neighbor->segments[j].connections & (1 << opp))) {
                        exploreField(b, nx, ny, j, visitedField, visitedCity, visitedTileCity, score);
                        break;
                    }
                }
            }
        }
    }
}

void calculateFinalScores(Game *g) {
    Board *b = &g->board;
    int size = b->size;
    bool *visited = calloc(size * size * TILE_MAX_SEGMENTS, sizeof(bool));
    if (!visited) return;

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            Tile *t = get_tile(b, x, y);
            if (!t) {
                continue;
            }

            for (int i = 0; i < t->segmentCount; i++) {
                int idx = (y * size + x) * TILE_MAX_SEGMENTS + i;
                if (visited[idx])
                    {
                        continue;
                    }

                int ownerId = t->segments[i].ownerId;
                if (ownerId != -1) {
                    TerrainType type = t->segments[i].type;
                    int score = 0;
                    
                    if (type == ABBEY) {
                        score = calculateAbbeyScore(b, x, y, 1);
                        visited[idx] = true;
                        addPoints(&g->players[ownerId], score);
                    } else if (type == CITY || type == ROAD || type == FIELD) {
                        if (type == CITY){
                            score = calculateCityScore(b, x, y, i, 1);
                        }else if(type == FIELD ){
                            score = calculateFieldScore(b, x, y, i);
                        }else {
                            score = calculateRoadScore(b, x, y, i, 1);
                        }
                        int *ownerCounts = calloc(g->playerCount, sizeof(int));
                        Position *posList = calloc(size * size, sizeof(Position));
                        int pCount = 0;
                        getZoneOwners(b, x, y, i, type, visited, ownerCounts, g->playerCount, posList, &pCount);
                        
                        int maxi = 0;
                        for(int p=0; p<g->playerCount; p++){
                            if(ownerCounts[p] > maxi) {
                                maxi = ownerCounts[p];
                            }
                        }
                        if(maxi > 0) {
                            for(int p=0; p<g->playerCount; p++){
                                if(ownerCounts[p] == maxi) {
                                    addPoints(&g->players[p], score);
                                }
                            }
                        }
                        free(ownerCounts);
                        free(posList);
                    }
                }
            }
        }
    }
    free(visited);
}

int checkAbbeysAround(Game *g, int x, int y) {
    int totalPoints = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx;
            int ny = y + dy;
            Tile *t = get_tile(&g->board, nx, ny);
            if (t != NULL) {
                for (int i = 0; i < t->segmentCount; i++) {
                    if (t->segments[i].type == ABBEY) {
                        if (isAbbeyCompleted(&g->board, nx, ny)) {
                            int owner = t->segments[i].ownerId;
                            if (owner != -1) {
                                addPoints(&g->players[owner], 9);
                                g->players[owner].meepleCount++;
                                t->segments[i].ownerId = -1;
                                totalPoints += 9;
                            }
                        }
                    }
                }
            }
        }
    }
    return totalPoints;
}

int checkCompletedZones(Game *g, int lastX, int lastY){
    int total = 0;
    Tile *t = get_tile(&g -> board, lastX, lastY);
    if (!t){
        return 0;
    }

    bool segmentVisited[TILE_MAX_SEGMENTS] = {false};

    for (int i = 0; i < t->segmentCount; i++){
        TerrainType type = t -> segments[i].type;
        int score = 0;
        if (type == CITY){
            score = calculateCityScore(&g->board, lastX, lastY,i,0);
        }
        if (type == ROAD){
            score = calculateRoadScore(&g->board, lastX, lastY,i, 0);
        }
        if (score == 0){
            continue;
        }
        int   *count = calloc(g->playerCount, sizeof(int));
        Position *positions = calloc(g->board.size * g->board.size, sizeof(Position));
        bool  *visited    = calloc(g->board.size * g->board.size * TILE_MAX_SEGMENTS, sizeof(bool));

        if (!count || !positions || !visited) {
            free(count); 
            free(positions); 
            free(visited);
            continue;
        }
        
        int posCount = 0;
        getZoneOwners(&g->board, lastX, lastY, i, type, visited, count, g->playerCount, positions, &posCount);
        
        for (int s = 0; s < t->segmentCount; s++) {
            int idx = (lastX + lastY * g->board.size) * TILE_MAX_SEGMENTS + s;
            if (visited[idx]) {
                segmentVisited[s] = true;
            }
        }

        int maxCount = 0;
        for (int p = 0; p < g->playerCount; p++){
            if (count[p] > maxCount){
                maxCount = count[p];
            }
        }
        if (maxCount > 0){
            for (int p = 0; p < g ->playerCount; p ++){
                if (count[p] == maxCount){
                    addPoints(&g->players[p], score);
                }
            }
                returnMeeplesFromZone(&g->board, positions, posCount, g->players, type);
                total += score;
        }
        free(visited);
        free(count);
        free(positions);

    }

    total += checkAbbeysAround(g, lastX, lastY);
    return total;

}

Game* copy_game_state(Game *g) {
    if (g == NULL){
        return NULL;
    }

    Game *copy = malloc(sizeof(Game));
    if (copy == NULL){
        return NULL;
    }

    *copy = *g;
    copy->board = create_board();

    for (int i = 0; i < TILE_COUNT; i++){
        if (g->stack[i] != NULL) {
            copy->stack[i] = malloc(sizeof(Tile));
            if (copy->stack[i] == NULL){
                for (int j = 0; j < i; j++){
                    free(copy->stack[j]);
                } 
                free_board(&copy->board);
                free(copy);
                return NULL;
            }
            *(copy->stack[i]) = *(g->stack[i]);
        } else{
            copy->stack[i] = NULL;
        }
    }

    for (int y = g->board.min_y; y <= g->board.max_y; y++){
        for (int x = g->board.min_x; x <= g->board.max_x; x++){
            Tile *old_t = get_tile(&g->board, x, y);
            if (old_t != NULL){
                for (int i = 0; i < TILE_COUNT; i++){
                    if (g->stack[i] == old_t) {
                        copy->board.grid[y * BOARD_SIZE + x] = copy->stack[i];
                        break;
                    }
                }
            }
        }
    }

    return copy;
}

int get_all_legal_moves(Game *g, Tile *t, Move *moves_array, int max_moves){
    if (g == NULL || t == NULL || moves_array == NULL || max_moves <= 0){
        return 0;
    } 
    
    int count = 0;
    int original_rotation = t->rotation;

    for (int y = g->board.min_y - 1; y <= g->board.max_y + 1; y++){
        for (int x = g->board.min_x - 1; x <= g->board.max_x + 1; x++){
            
            for (int r = 0; r < 4; r++){
                if (canPlaceTile(&g->board, t, x, y)){
                    
                    if (count < max_moves) {
                        moves_array[count].x = x;
                        moves_array[count].y = y;
                        moves_array[count].rotation = t->rotation;
                        moves_array[count].meepleSegmentIdx = -1;
                        count++;
                    }

                    if (g->players[g->currentPlayer].meepleCount > 0){
                        g->board.grid[y * g->board.size + x] = t;

                        for (int s = 0; s < t->segmentCount; s++){
                            if (count < max_moves && canPlaceMeeple(&g->board, x, y, s) == 1){
                                moves_array[count].x = x;
                                moves_array[count].y = y;
                                moves_array[count].rotation = t->rotation;
                                moves_array[count].meepleSegmentIdx = s;
                                count++;
                            }
                        }

                        g->board.grid[y * g->board.size + x] = NULL;
                    }
                }
                rotateTile(t);
            }
        }
    }

    while (t->rotation != original_rotation){
        rotateTile(t);
    }

    return count;
}

void apply_move(Game *g, Move m) {
    if (g == NULL || g->nextTileIndex == 0){
        return;
    }

    Tile *t = g->stack[g->nextTileIndex - 1];

    while (t->rotation != m.rotation){
        rotateTile(t);
    }

    set_tile(&g->board, t, m.x, m.y);

    if (m.meepleSegmentIdx != -1){
        placeMeeple(&g->players[g->currentPlayer], &g->board, m.x, m.y, m.meepleSegmentIdx);
    }

    checkCompletedZones(g, m.x, m.y);

    g->currentPlayer = (g->currentPlayer + 1) % g->playerCount;
    g->nbTurns++;
}


