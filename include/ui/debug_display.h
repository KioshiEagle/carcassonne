#include "game_params.h"
#include "board.h"
#include "tile.h"
#include "types.h"
#ifndef debug_display
#define debug_display


// Type de Terrain en ASCII
char t_char(TerrainType t);

// Affiche le plateau
void print_board(Board *b);

// Affiche la tuile qui vient d'être pioche
void print_current_tile(Tile *t);
//Affiche  le segment
void print_tile_segments_debug(Tile *t);
void play_debug(Settings s);
#endif

