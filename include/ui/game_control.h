#ifndef GAME_CONTROL_H
#define GAME_CONTROL_H

#include "core/board.h"
#include "core/tile.h"
#include "core/player.h"
#include "core/game.h"
#include "core/game_params.h"

int get_segment_at_coords(Tile *tile, int mini_x, int mini_y);
void handle_meeple_placement(Player *player, Board *board, Game *g, int target_x, int target_y, Tile *tile, int cam_x, int cam_y, Settings s);
void draw_end_game_screen(Game *g);
void play_carcassonne_game(Game *g, Settings s);
void play_cli(Settings s);

#endif
