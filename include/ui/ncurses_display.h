#ifndef PPII_FISE_PISHIRAUS_NCURSES_DISPLAY_H
#define PPII_FISE_PISHIRAUS_NCURSES_DISPLAY_H

#include "core/types.h"
#include "core/tile.h"
#include "core/board.h"
#include "core/game.h"
#include "core/game_params.h"

#define PAIR_EMPTY   1
#define PAIR_VILLE   2
#define PAIR_PRE     3
#define PAIR_ROAD    4
#define PAIR_ABBEY   5
#define PAIR_P0      6

int get_rotated_point_index(int current_point, int rotation);
void rotate_matrix_3x3(TerrainType grid[3][3]);
void init_visual_grid(Tile* tile, TerrainType out_grid[3][3]);
int is_board_empty(Board *board);
int is_valid_placement(Board *board, Tile *tile, int target_x, int target_y);
void get_route_center(int mask, char* out_text);
void draw_tile_ncurses(int start_y, int start_x, Tile *t, int is_cursor, int hint_valide);
void draw_hud_top(Game *g, Settings s);
void draw_hud_right(Tile *current_tile);
void draw_board_ncurses_viewport(Board *board, int cam_x, int cam_y, Tile *current_tile);

#endif

