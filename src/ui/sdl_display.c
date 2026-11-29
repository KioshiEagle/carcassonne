#include "sdl_display.h"
#include "constants.h"
#include "core/player.h"
#include "core/tile.h"
#include "ia/ia.h"
#include "sdl_drawing.h"
#include "ui/debug_display.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int load_tiles(SDLContext *c) {
  const char *base_path = "assets/tuiles/Base_Game_C1_Tile_";
  char path[64];
  for (int i = 0; i < NB_TILE_TYPES; i++) {
    snprintf(path, sizeof(path), "%s%d.jpg", base_path, i + 1);
    c->tileTextures[i] = IMG_LoadTexture(c->renderer, path);
    if (c->tileTextures[i] == NULL) {
      printf("ERREUR Image non trouvee: %s\n", path);
      return 1;
    }
  }
  return 0;
}

SDLContext *sdl_init(void) {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("SDL_Init erreur: %s\n", SDL_GetError());
    return NULL;
  }
  IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);
  if (TTF_Init() != 0) {
    printf("TTF_Init erreur: %s\n", TTF_GetError());
    IMG_Quit();
    SDL_Quit();
    return NULL;
  }

  SDLContext *context = malloc(sizeof(SDLContext));
  if (!context)
    return NULL;

  context->window = SDL_CreateWindow("Carcassonne", SDL_WINDOWPOS_CENTERED,
                                     SDL_WINDOWPOS_CENTERED, WINDOW_W, WINDOW_H,
                                     SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
  if (!context->window) {
    printf("Window erreur: %s\n", SDL_GetError());
    free(context);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return NULL;
  }

  context->renderer =
      SDL_CreateRenderer(context->window, -1,
                         SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!context->renderer) {
    printf("Renderer erreur: %s\n", SDL_GetError());
    SDL_DestroyWindow(context->window);
    free(context);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return NULL;
  }

  load_tiles(context);

  context->font = TTF_OpenFont("assets/lobster.ttf", 36);
  if (!context->font)
    printf("Font erreur: %s\n", TTF_GetError());

  context->font_sm = TTF_OpenFont("assets/lobster.ttf", 24);
  if (!context->font_sm)
    printf("Font_sm erreur: %s\n", TTF_GetError());

  context->zoom = 1.0f;
  context->win_w = WINDOW_W;
  context->win_h = WINDOW_H;
  context->cam_x = WINDOW_W / 2.0f - TILE_SIZE * 1.5f;
  context->cam_y =
      PANEL_TOP + (WINDOW_H - PANEL_TOP - PANEL_BOT) / 2.0f - TILE_SIZE * 1.5f;
  return context;
}

void sdl_destroy(SDLContext *c) {
  if (c == NULL)
    return;
  for (int i = 0; i < NB_TILE_TYPES; i++) {
    if (c->tileTextures[i])
      SDL_DestroyTexture(c->tileTextures[i]);
  }
  if (c->font_sm)
    TTF_CloseFont(c->font_sm);
  if (c->font)
    TTF_CloseFont(c->font);
  if (c->renderer)
    SDL_DestroyRenderer(c->renderer);
  if (c->window)
    SDL_DestroyWindow(c->window);
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();
}

void play_sdl(Settings s) {
  Game *g = initGame(s.nb_player);

  if (g == NULL) {
    printf("Erreur lors de l'initialisation de la partie");
    return;
  }
  SDLContext *c = sdl_init();
  if (!c)
    return;

  SDL_Event event;
  int playing = 1;
  c->zoom = 1.0f;
  c->cam_x = -(c->win_w / 2.0f);
  c->cam_y = -((c->win_h - PANEL_TOP - PANEL_BOT) / 2.0f);

  Tile *startTile = drawTile(g);
  set_tile(&g->board, startTile, BOARD_SIZE / 2, BOARD_SIZE / 2);

  GameState currentState = ETAT_DEBUT_TOUR;
  Tile *currentTile = NULL;
  Uint32 message_end_time = SDL_GetTicks() + 2000;
  int placed_x = -1, placed_y = -1;
  int hovered_seg = -1;
  int hover_gx = -1;
  int hover_gy = -1;
  int dragging = 0;
  int fin_de_tour = 0;

  while (playing) {
    SDL_GetWindowSize(c->window, &c->win_w, &c->win_h);

    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);

    if (currentState == ETAT_PLACEMENT && currentTile) {
      SDL_Point w = ScreenToWorld(c, mouse_x, mouse_y);
      hover_gx = (int)floorf((float)w.x / TILE_SIZE + g->board.size / 2.0f);
      hover_gy = (int)floorf((float)w.y / TILE_SIZE + g->board.size / 2.0f);
    }

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        playing = 0;
        /* Libère la tuile en cours si on quitte pendant le placement */
        if (currentTile) {
          destroyTile(currentTile);
          currentTile = NULL;
        }
      }

      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE &&
            currentState == ETAT_FIN_PARTIE)
          playing = 0;
        if (event.key.keysym.sym == SDLK_r && currentState == ETAT_PLACEMENT &&
            currentTile)
          rotateTile(currentTile);
        if (event.key.keysym.sym == SDLK_SPACE && currentState == ETAT_MEEPLE) {
          printf(">> Vous passez votre tour pour le Meeple.\n");
          int points = checkCompletedZones(g, placed_x, placed_y);
          if (points > 0)
            printf(">> Zone complétée ! Points %d\n", points);
          fin_de_tour = 1;
        }
      }

      if (event.type == SDL_MOUSEBUTTONDOWN) {
        if (event.button.button == SDL_BUTTON_RIGHT)
          dragging = 1;

        if (event.button.button == SDL_BUTTON_LEFT) {
          if (currentState == ETAT_PLACEMENT && currentTile) {
            if (canPlaceTile(&g->board, currentTile, hover_gx, hover_gy)) {
              set_tile(&g->board, currentTile, hover_gx, hover_gy);
              printf(">> Tuile placée avec succès en (%d, %d) !\n", hover_gx,
                     hover_gy);
              print_tile_segments_debug(currentTile);
              placed_x = hover_gx;
              placed_y = hover_gy;
              currentState = ETAT_MEEPLE;
              hovered_seg = -1;
            }
          } else if (currentState == ETAT_MEEPLE) {
            float wx = (placed_x - g->board.size / 2.0f) * TILE_SIZE;
            float wy = (placed_y - g->board.size / 2.0f) * TILE_SIZE;
            SDL_Point p = WorldToScreen(c, wx, wy);
            int sz = (int)(TILE_SIZE * c->zoom);
            Tile *pt = get_tile(&g->board, placed_x, placed_y);
            int clicked_seg = -1;
            float rxs[TILE_MAX_SEGMENTS], rys[TILE_MAX_SEGMENTS];
            compute_tile_positions(pt, rxs, rys);
            for (int seg = 0; seg < pt->segmentCount; seg++) {
              if (!canPlaceMeeple(&g->board, placed_x, placed_y, seg))
                continue;
              int bx = p.x + (int)(rxs[seg] * sz) - (int)(14 * c->zoom);
              int by = p.y + (int)(rys[seg] * sz) - (int)(14 * c->zoom);
              int bw = (int)(28 * c->zoom);
              int bh = (int)(28 * c->zoom);
              if (mouse_x >= bx && mouse_x <= bx + bw && mouse_y >= by &&
                  mouse_y <= by + bh) {
                clicked_seg = seg;
                break;
              }
            }
            if (clicked_seg != -1 &&
                g->players[g->currentPlayer].meepleCount > 0) {
              placeMeeple(&g->players[g->currentPlayer], &g->board, placed_x,
                          placed_y, clicked_seg);
              printf(">> Meeple posé sur le segment %d !\n", clicked_seg);
              int points = checkCompletedZones(g, placed_x, placed_y);
              if (points > 0)
                printf(">> Zone complétée ! Points %d\n", points);
              fin_de_tour = 1;
            }
          }
        }
      }

      if (event.type == SDL_MOUSEBUTTONUP &&
          event.button.button == SDL_BUTTON_RIGHT)
        dragging = 0;

      if (event.type == SDL_MOUSEMOTION) {
        if (dragging) {
          c->cam_x -= event.motion.xrel / c->zoom;
          c->cam_y -= event.motion.yrel / c->zoom;
        }
        if (currentState == ETAT_MEEPLE) {
          Tile *pt = get_tile(&g->board, placed_x, placed_y);
          float wx = (placed_x - g->board.size / 2.0f) * TILE_SIZE;
          float wy = (placed_y - g->board.size / 2.0f) * TILE_SIZE;
          SDL_Point p = WorldToScreen(c, wx, wy);
          int sz = (int)(TILE_SIZE * c->zoom);
          hovered_seg = -1;
          float rxs_h[TILE_MAX_SEGMENTS], rys_h[TILE_MAX_SEGMENTS];
          compute_tile_positions(pt, rxs_h, rys_h);
          for (int seg = 0; seg < pt->segmentCount; seg++) {
            if (!canPlaceMeeple(&g->board, placed_x, placed_y, seg))
              continue;
            int bx = p.x + (int)(rxs_h[seg] * sz) - (int)(14 * c->zoom);
            int by = p.y + (int)(rys_h[seg] * sz) - (int)(14 * c->zoom);
            int bw = (int)(28 * c->zoom);
            int bh = (int)(28 * c->zoom);
            if (mouse_x >= bx && mouse_x <= bx + bw && mouse_y >= by &&
                mouse_y <= by + bh) {
              hovered_seg = seg;
              break;
            }
          }
        }
      }

      if (event.type == SDL_MOUSEWHEEL) {
        /* Position monde sous la souris avant le zoom */
        float worldx = (float)mouse_x / c->zoom + c->cam_x;
        float worldy = (float)(mouse_y - PANEL_TOP) / c->zoom + c->cam_y;
        if (event.wheel.y > 0)
          c->zoom *= 1.1f;
        else if (event.wheel.y < 0)
          c->zoom /= 1.1f;
        if (c->zoom < 0.15f)
          c->zoom = 0.15f;
        if (c->zoom > 6.0f)
          c->zoom = 6.0f;
        c->cam_x = worldx - (float)mouse_x / c->zoom;
        c->cam_y = worldy - (float)(mouse_y - PANEL_TOP) / c->zoom;
      }
    }

    if (fin_de_tour) {
      fin_de_tour = 0;
      g->currentPlayer = (g->currentPlayer + 1) % s.nb_player;
      g->nbTurns++;
      if (g->nextTileIndex >= TILE_COUNT ||
          (s.max_turns != -1 && g->nbTurns >= s.max_turns * s.nb_player)) {
        calculateFinalScores(g);
        currentState = ETAT_FIN_PARTIE;
      } else {
        message_end_time = SDL_GetTicks() + 2000;
        currentState = ETAT_DEBUT_TOUR;
      }
    }

    switch (currentState) {
    case ETAT_DEBUT_TOUR:
      if (SDL_GetTicks() >= message_end_time)
        currentState = ETAT_PIOCHE;
      break;
    case ETAT_PIOCHE:
      if (g->currentPlayer >= g->playerCount - s.nb_ai) {
        currentTile = drawTile(g);
        if (!currentTile) {
          calculateFinalScores(g);
          currentState = ETAT_FIN_PARTIE;
          break;
        }
        printf("\n--- TOUR DU JOUEUR %d (IA) ---\n", g->currentPlayer);
        print_current_tile(currentTile);
        Move m = get_ai_move(g, currentTile, s);
        if (m.x == -1) {
          printf(
              ">> Cette tuile ne peut pas être placée, elle est défaussée.\n");
          destroyTile(currentTile);
          g->stack[g->nextTileIndex - 1] = NULL;
          currentTile = NULL;
        } else {
          while (currentTile->rotation != m.rotation)
            rotateTile(currentTile);
          set_tile(&g->board, currentTile, m.x, m.y);
          printf(">> Tuile placée avec succès par l'IA en (%d, %d) !\n", m.x,
                 m.y);
          if (m.meepleSegmentIdx != -1) {
            placeMeeple(&g->players[g->currentPlayer], &g->board, m.x, m.y,
                        m.meepleSegmentIdx);
            printf(">> Meeple posé sur le segment %d par l'IA !\n",
                   m.meepleSegmentIdx);
          }
          int points = checkCompletedZones(g, m.x, m.y);
          if (points > 0)
            printf(">> Zone complétée ! Points %d\n", points);
        }
        fin_de_tour = 1;
      } else {
        currentTile = drawTile(g);
        if (!currentTile) {
          calculateFinalScores(g);
          currentState = ETAT_FIN_PARTIE;
          break;
        }
        printf("\n--- TOUR DU JOUEUR %d ---\n", g->currentPlayer);
        print_current_tile(currentTile);
        Move test[1];
        if (get_all_legal_moves(g, currentTile, test, 1) == 0) {
          printf(
              ">> Cette tuile ne peut pas être placée, elle est défaussée.\n");
          destroyTile(currentTile);
          g->stack[g->nextTileIndex - 1] = NULL;
          currentTile = NULL;
          fin_de_tour = 1;
        } else {
          currentState = ETAT_PLACEMENT;
        }
      }
      break;
    default:
      break;
    }

    SDL_SetRenderDrawColor(c->renderer, 95, 125, 75, 255);
    SDL_RenderClear(c->renderer);

    rendu_plateau(c, g);
    rendu_meeples(c, g);

    if (currentState == ETAT_PLACEMENT && currentTile) {
      rendu_cases_valides(c, g, currentTile);
      rendu_hover_case(c, g, currentTile, hover_gx, hover_gy, g->currentPlayer);
    }
    if (currentState == ETAT_MEEPLE) {
      Tile *pt = get_tile(&g->board, placed_x, placed_y);
      if (pt)
        rendu_selection_segments(c, g, pt, placed_x, placed_y, hovered_seg);
    }
    if (currentState == ETAT_FIN_PARTIE)
      rendu_fin_partie(c, g);

    rendu_bandeau_joueurs(c, g);
    rendu_barre_info(c, g, currentState, currentTile, g->currentPlayer);

    SDL_RenderPresent(c->renderer);
  }

  sdl_destroy(c);
  free(c);
  destroy_game(g);
}
