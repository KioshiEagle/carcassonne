#ifndef IA_H
#define IA_H

#include "game.h"
#include "game_params.h"

Move get_random_move(Game *g, Tile *t);
Move get_greedy_move(Game *g, Tile *t);
Move get_ai_move(Game *g, Tile *t, Settings s);

#endif
