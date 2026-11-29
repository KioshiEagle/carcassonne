#ifndef SDL_DISPLAY_H
#define SDL_DISPLAY_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "game.h"
#include "game_params.h"
#include "constants.h"

#define TILE_SIZE 128
#define WINDOW_W 1280
#define WINDOW_H 800
#define PANEL_TOP 100   // hauteur bandeau joueurs
#define PANEL_BOT 110   // hauteur barre info bas

typedef struct {
    SDL_Window   *window;
    SDL_Renderer *renderer;
    TTF_Font     *font;
    TTF_Font     *font_sm;
    SDL_Texture  *tileTextures[NB_TILE_TYPES];
    float cam_x;
    float cam_y;
    float zoom;
    int win_w;
    int win_h;
} SDLContext;

SDLContext* sdl_init(void);
void sdl_destroy(SDLContext *ctx);
void play_sdl(Settings s);

#endif
