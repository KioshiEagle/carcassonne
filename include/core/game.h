#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "player.h"
#include "constants.h"
#include <stdbool.h>

typedef struct Game{
    Board board;
    Player players[MAX_PLAYER];
    int currentPlayer;
    Tile *stack[TILE_COUNT];
    int nextTileIndex;
    int nbTurns;
    int playerCount; 
} Game;

typedef struct Move{
    int x;
    int y;
    int rotation;   
    int meepleSegmentIdx;
} Move;

// Initialisation de la partie
void shuffleStack(Game *g);
Game* initGame(int playerCount);
void destroy_game(Game *g);

Tile* drawTile(Game *g);

// Tour de jeu
void processTurn(Game *g, int x, int y, int rotation, int meepleSegmentIdx);
int checkCompletedZones(Game *g, int lastX, int lastY);
void getZoneOwners(Board *b, int x, int y, int segIndx, TerrainType type, bool *visited, int *ownerCount, int playerCount, Position *positions, int *posCount);
int checkAbbeysAround(Game *g, int x, int y);
void calculateFinalScores(Game *g);
// Calcul de score
int calculateCityScore(Board *b, int x, int y, int segmentIdx, int isFinal);
int calculateRoadScore(Board *b, int x, int y, int segmentIdx, int isFinal);
int calculateAbbeyScore(Board *b, int x, int y, int isFinal);
int calculateFieldScore(Board *b, int x, int y, int segmentIdx);

// IA
int get_all_legal_moves(Game *g, Tile *t, Move *moves_array, int max_moves);
Game* copy_game_state(Game *g);
void apply_move(Game *g, Move m);

//verification 
bool isAbbeyCompleted(Board *b, int x, int y);

void exploreRoad(Board *b, int x, int y, int segmentIdx, bool *visitedSeg, bool *visitedTile, int *score, bool *isClosed);
void exploreCity(Board *b, int x, int y, int segmentIdx, bool *visitedSeg, bool *visitedTile, int *tileCount, int *shieldCount, bool *isClosed);
void exploreField(Board *b, int x, int y, int segmentIdx, bool *visitedField, bool *visitedCity, bool *visitedTileCity, int *score);
#endif


