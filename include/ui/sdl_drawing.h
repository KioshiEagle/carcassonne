#ifndef SDL_DRAWING_H
#define SDL_DRAWING_H

#include "game.h"
#include "sdl_display.h"
#include "tile.h"
#include <stdbool.h>

typedef enum {
  ETAT_DEBUT_TOUR,
  ETAT_PIOCHE,
  ETAT_PLACEMENT,
  ETAT_MEEPLE,
  ETAT_SCORE_TOUR,
  ETAT_FIN_PARTIE
} GameState;

SDL_Point WorldToScreen(SDLContext *c, float worldX, float worldY);
SDL_Point ScreenToWorld(SDLContext *c, int sx, int sy);

void rendu_tuile(SDLContext *c, int idtuile, int x, int y, int rotation,
                 int size);
void rendu_plateau(SDLContext *c, Game *g);
void rendu_meeples(SDLContext *c, Game *g);
void rendu_cases_valides(SDLContext *c, Game *g, Tile *t);
void rendu_hover_case(SDLContext *c, Game *g, Tile *t, int hx, int hy,
                      int cur_player);
void rendu_selection_segments(SDLContext *c, Game *g, Tile *t, int tx, int ty,
                              int hovered_seg);
void rendu_bandeau_joueurs(SDLContext *c, Game *g);
void rendu_barre_info(SDLContext *c, Game *g, GameState state,
                      Tile *currentTile, int cur_player);
void rendu_fin_partie(SDLContext *c, Game *g);

void compute_tile_positions(const Tile *t, float *rxs, float *rys);

#endif
