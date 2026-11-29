#include "sdl_drawing.h"
#include "constants.h"
#include <math.h>
#include <stdio.h>

/* Points de connexion sur le bord réel (pour les routes) */
static const float CP_X_BORD[13] = {
    0.25f, 0.50f, 0.75f,   // N_LEFT, N_MID, N_RIGHT
    1.00f, 1.00f, 1.00f,   // E_TOP,  E_MID,  E_BOT
    0.75f, 0.50f, 0.25f,   // S_RIGHT, S_MID, S_LEFT
    0.00f, 0.00f, 0.00f,   // W_BOT,  W_MID,  W_TOP
    0.50f                  // CENTER
};
static const float CP_Y_BORD[13] = {
    0.00f, 0.00f, 0.00f,   // N_LEFT, N_MID, N_RIGHT
    0.25f, 0.50f, 0.75f,   // E_TOP,  E_MID,  E_BOT
    1.00f, 1.00f, 1.00f,   // S_RIGHT, S_MID, S_LEFT
    0.75f, 0.50f, 0.25f,   // W_BOT,  W_MID,  W_TOP
    0.50f                  // CENTER
};

/* Points de connexion ramenés à l'intérieur (pour les prés et les villes) */
static const float CP_X_IN[13] = {
    0.25f, 0.50f, 0.75f,   // N_LEFT, N_MID, N_RIGHT
    0.75f, 0.75f, 0.75f,   // E_TOP,  E_MID,  E_BOT
    0.75f, 0.50f, 0.25f,   // S_RIGHT, S_MID, S_LEFT
    0.25f, 0.25f, 0.25f,   // W_BOT,  W_MID,  W_TOP
    0.50f                  // CENTER
};
static const float CP_Y_IN[13] = {
    0.25f, 0.25f, 0.25f,   // N_LEFT, N_MID, N_RIGHT
    0.25f, 0.50f, 0.75f,   // E_TOP,  E_MID,  E_BOT
    0.75f, 0.75f, 0.75f,   // S_RIGHT, S_MID, S_LEFT
    0.75f, 0.50f, 0.25f,   // W_BOT,  W_MID,  W_TOP
    0.50f                  // CENTER
};

static void seg_barycenter(const float cx[13], const float cy[13],
                            const Segment *seg, float *px, float *py) {
    float sx = 0.0f, sy = 0.0f;
    int cnt = 0;
    for (int i = 0; i < 13; i++) {
        if (seg->connections & (1 << i)) {
            sx += cx[i];
            sy += cy[i];
            cnt++;
        }
    }
    *px = cnt > 0 ? sx / cnt : 0.5f;
    *py = cnt > 0 ? sy / cnt : 0.5f;
}

void compute_tile_positions(const Tile *t, float *rxs, float *rys) {
    int n = t->segmentCount;

    for (int s = 0; s < n; s++) {
        switch (t->segments[s].type) {
        case ROAD:
            /* Route : sur le bord où elle passe */
            seg_barycenter(CP_X_BORD, CP_Y_BORD, &t->segments[s], &rxs[s], &rys[s]);
            break;
        case ABBEY:
            /* Abbaye : au centre */
            rxs[s] = 0.5f;
            rys[s] = 0.5f;
            break;
        default:
            /* Pré ou ville : barycentre intérieur */
            seg_barycenter(CP_X_IN, CP_Y_IN, &t->segments[s], &rxs[s], &rys[s]);
            break;
        }
    }

    /* Pousser les prés/villes trop proches d'une route ou d'une abbaye */
    const float MIN_DIST = 0.22f;
    for (int s = 0; s < n; s++) {
        if (t->segments[s].type != FIELD && t->segments[s].type != CITY)
            continue;
        for (int r = 0; r < n; r++) {
            if (t->segments[r].type != ROAD && t->segments[r].type != ABBEY)
                continue;
            float dx = rxs[s] - rxs[r];
            float dy = rys[s] - rys[r];
            float d = sqrtf(dx * dx + dy * dy);
            if (d >= MIN_DIST)
                continue;
            if (d < 0.001f) { dx = 0.1f; dy = 0.0f; d = 0.1f; }
            float push = (MIN_DIST - d) / d;
            rxs[s] += push * dx;
            rys[s] += push * dy;
            if (rxs[s] < 0.06f) rxs[s] = 0.06f;
            if (rxs[s] > 0.94f) rxs[s] = 0.94f;
            if (rys[s] < 0.06f) rys[s] = 0.06f;
            if (rys[s] > 0.94f) rys[s] = 0.94f;
        }
    }
}


static const SDL_Color PLAYER_COLORS[5] = {
    {210, 50, 50, 255},  // Rouge
    {50, 120, 210, 255}, // Bleu
    {60, 180, 60, 255},  // Vert
    {220, 185, 20, 255}, // Jaune
    {60, 60, 60, 255}    // Noir
};
static const SDL_Color PLAYER_DARK[5] = {{140, 30, 30, 255},
                                         {30, 80, 160, 255},
                                         {30, 120, 30, 255},
                                         {160, 130, 10, 255},
                                         {30, 30, 30, 255}};
static const char *PLAYER_NAMES[5] = {"Joueur Rouge", "Joueur Bleu",
                                      "Joueur Vert", "Joueur Jaune",
                                      "Joueur Noir"};

static void draw_text(SDLContext *c, TTF_Font *f, const char *txt,
                      SDL_Color col, int x, int y) {
  if (!f || !txt)
    return;
  SDL_Surface *surf = TTF_RenderUTF8_Blended(f, txt, col);
  if (!surf)
    return;
  SDL_Texture *tex = SDL_CreateTextureFromSurface(c->renderer, surf);
  if (tex) {
    SDL_Rect r = {x, y, surf->w, surf->h};
    SDL_RenderCopy(c->renderer, tex, NULL, &r);
    SDL_DestroyTexture(tex);
  }
  SDL_FreeSurface(surf);
}

static void draw_text_centered(SDLContext *c, TTF_Font *f, const char *txt,
                               SDL_Color col, int x, int y, int w) {
  if (!f || !txt)
    return;
  int tw, th;
  TTF_SizeUTF8(f, txt, &tw, &th);
  draw_text(c, f, txt, col, x + (w - tw) / 2, y);
}

// World screen
SDL_Point WorldToScreen(SDLContext *c, float worldX, float worldY) {
  SDL_Point p;
  p.x = (int)((worldX - c->cam_x) * c->zoom);
  p.y = (int)((worldY - c->cam_y) * c->zoom) + PANEL_TOP;
  return p;
}

SDL_Point ScreenToWorld(SDLContext *c, int sx, int sy) {
  SDL_Point p;
  p.x = (int)((float)sx / c->zoom + c->cam_x);
  p.y = (int)((float)(sy - PANEL_TOP) / c->zoom + c->cam_y);
  return p;
}

void rendu_tuile(SDLContext *c, int idtuile, int x, int y, int rotation,
                 int size) {
  SDL_Rect dest = {x, y, size, size};
  double angle = rotation * 90.0;
  SDL_RenderCopyEx(c->renderer, c->tileTextures[idtuile], NULL, &dest, angle,
                   NULL, SDL_FLIP_NONE);
}

void rendu_plateau(SDLContext *c, Game *g) {
  SDL_Rect clip = {0, PANEL_TOP, c->win_w, c->win_h - PANEL_TOP - PANEL_BOT};
  SDL_RenderSetClipRect(c->renderer, &clip);
  for (int y = g->board.min_y; y <= g->board.max_y; y++) {
    for (int x = g->board.min_x; x <= g->board.max_x; x++) {
      Tile *t = g->board.grid[y * g->board.size + x];
      if (!t)
        continue;
      float wx = (x - g->board.size / 2.0f) * TILE_SIZE;
      float wy = (y - g->board.size / 2.0f) * TILE_SIZE;
      SDL_Point p = WorldToScreen(c, wx, wy);
      int sz = (int)(TILE_SIZE * c->zoom);
      rendu_tuile(c, t->id, p.x, p.y, t->rotation, sz);
    }
  }
  SDL_RenderSetClipRect(c->renderer, NULL);
}

void rendu_meeples(SDLContext *c, Game *g) {
  SDL_Rect clip = {0, PANEL_TOP, c->win_w, c->win_h - PANEL_TOP - PANEL_BOT};
  SDL_RenderSetClipRect(c->renderer, &clip);
  for (int y = g->board.min_y; y <= g->board.max_y; y++) {
    for (int x = g->board.min_x; x <= g->board.max_x; x++) {
      Tile *t = g->board.grid[y * g->board.size + x];
      if (!t)
        continue;
      float rxs[TILE_MAX_SEGMENTS], rys[TILE_MAX_SEGMENTS];
      compute_tile_positions(t, rxs, rys);
      for (int s = 0; s < t->segmentCount; s++) {
        int owner = t->segments[s].ownerId;
        if (owner < 0)
          continue;
        float wx = (x - g->board.size / 2.0f) * TILE_SIZE;
        float wy = (y - g->board.size / 2.0f) * TILE_SIZE;
        SDL_Point p = WorldToScreen(c, wx, wy);
        int sz = (int)(TILE_SIZE * c->zoom);
        int mw = (int)(18 * c->zoom);
        int mh = (int)(24 * c->zoom);
        int mx = p.x + (int)(rxs[s] * sz) - mw / 2;
        int my = p.y + (int)(rys[s] * sz) - mh / 2;
        SDL_Color col = PLAYER_COLORS[owner];
        SDL_SetRenderDrawColor(c->renderer, col.r, col.g, col.b, 255);
        SDL_Rect body = {mx, my + mh / 4, mw, mh * 3 / 4};
        SDL_RenderFillRect(c->renderer, &body);
        SDL_Rect head = {mx + mw / 4, my, mw / 2, mh / 3};
        SDL_RenderFillRect(c->renderer, &head);
        SDL_SetRenderDrawColor(c->renderer, 255, 255, 255, 160);
        SDL_RenderDrawRect(c->renderer, &body);
        SDL_RenderDrawRect(c->renderer, &head);
      }
    }
  }
  SDL_RenderSetClipRect(c->renderer, NULL);
}

void rendu_cases_valides(SDLContext *c, Game *g, Tile *t) {
  SDL_Rect clip = {0, PANEL_TOP, c->win_w, c->win_h - PANEL_TOP - PANEL_BOT};
  SDL_RenderSetClipRect(c->renderer, &clip);
  SDL_SetRenderDrawBlendMode(c->renderer, SDL_BLENDMODE_BLEND);
  for (int y = g->board.min_y - 1; y <= g->board.max_y + 1; y++) {
    for (int x = g->board.min_x - 1; x <= g->board.max_x + 1; x++) {
      if (!canPlaceTile(&g->board, t, x, y))
        continue;
      float wx = (x - g->board.size / 2.0f) * TILE_SIZE;
      float wy = (y - g->board.size / 2.0f) * TILE_SIZE;
      SDL_Point p = WorldToScreen(c, wx, wy);
      int sz = (int)(TILE_SIZE * c->zoom);
      SDL_Rect r = {p.x, p.y, sz, sz};
      SDL_SetRenderDrawColor(c->renderer, 80, 220, 80, 50);
      SDL_RenderFillRect(c->renderer, &r);
      SDL_SetRenderDrawColor(c->renderer, 80, 220, 80, 220);
      SDL_RenderDrawRect(c->renderer, &r);
    }
  }
  SDL_RenderSetClipRect(c->renderer, NULL);
}

void rendu_hover_case(SDLContext *c, Game *g, Tile *t, int hx, int hy,
                      int cur_player) {
  if (!canPlaceTile(&g->board, t, hx, hy))
    return;
  SDL_Rect clip = {0, PANEL_TOP, c->win_w, c->win_h - PANEL_TOP - PANEL_BOT};
  SDL_RenderSetClipRect(c->renderer, &clip);
  float wx = (hx - g->board.size / 2.0f) * TILE_SIZE;
  float wy = (hy - g->board.size / 2.0f) * TILE_SIZE;
  SDL_Point p = WorldToScreen(c, wx, wy);
  int sz = (int)(TILE_SIZE * c->zoom);
  rendu_tuile(c, t->id, p.x, p.y, t->rotation, sz);
  SDL_Color col = PLAYER_COLORS[cur_player];
  SDL_SetRenderDrawBlendMode(c->renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(c->renderer, col.r, col.g, col.b, 70);
  SDL_Rect r = {p.x, p.y, sz, sz};
  SDL_RenderFillRect(c->renderer, &r);
  SDL_SetRenderDrawColor(c->renderer, col.r, col.g, col.b, 255);
  SDL_RenderDrawRect(c->renderer, &r);
  r.x++;
  r.y++;
  r.w -= 2;
  r.h -= 2;
  SDL_RenderDrawRect(c->renderer, &r);
  SDL_RenderSetClipRect(c->renderer, NULL);
}

void rendu_selection_segments(SDLContext *c, Game *g, Tile *t, int tx, int ty,
                              int hovered_seg) {
  SDL_Rect clip = {0, PANEL_TOP, c->win_w, c->win_h - PANEL_TOP - PANEL_BOT};
  SDL_RenderSetClipRect(c->renderer, &clip);
  float wx = (tx - g->board.size / 2.0f) * TILE_SIZE;
  float wy = (ty - g->board.size / 2.0f) * TILE_SIZE;
  SDL_Point p = WorldToScreen(c, wx, wy);
  int sz = (int)(TILE_SIZE * c->zoom);
  SDL_Color col = PLAYER_COLORS[g->currentPlayer];
  SDL_SetRenderDrawBlendMode(c->renderer, SDL_BLENDMODE_BLEND);

  // Calculer une fois toutes les positions séparées
  float rxs[TILE_MAX_SEGMENTS], rys[TILE_MAX_SEGMENTS];
  compute_tile_positions(t, rxs, rys);

  for (int s = 0; s < t->segmentCount; s++) {
    if (!canPlaceMeeple(&g->board, tx, ty, s))
      continue;
    int bx = p.x + (int)(rxs[s] * sz) - (int)(14 * c->zoom);
    int by = p.y + (int)(rys[s] * sz) - (int)(14 * c->zoom);
    int bw = (int)(28 * c->zoom);
    int bh = (int)(28 * c->zoom);
    SDL_Rect br = {bx, by, bw, bh};
    if (s == hovered_seg)
      SDL_SetRenderDrawColor(c->renderer, col.r, col.g, col.b, 230);
    else
      SDL_SetRenderDrawColor(c->renderer, col.r, col.g, col.b, 120);
    SDL_RenderFillRect(c->renderer, &br);
    SDL_SetRenderDrawColor(c->renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(c->renderer, &br);
    char buf[4];
    snprintf(buf, sizeof(buf), "%d", s);
    SDL_Color blanc = {255, 255, 255, 255};
    draw_text(c, c->font_sm, buf, blanc, bx + (int)(7 * c->zoom),
              by + (int)(4 * c->zoom));
  }
  SDL_RenderSetClipRect(c->renderer, NULL);
}

void rendu_bandeau_joueurs(SDLContext *c, Game *g) {
  int nb = g->playerCount;
  int col_w = c->win_w / nb;
  int rh = PANEL_TOP / 3;
  SDL_Color blanc = {255, 255, 255, 255};

  for (int i = 0; i < nb; i++) {
    int x0 = i * col_w;
    SDL_Color base = PLAYER_COLORS[i];
    SDL_Color dark = PLAYER_DARK[i];
    SDL_Color darker = {(Uint8)(dark.r * 6 / 10), (Uint8)(dark.g * 6 / 10),
                        (Uint8)(dark.b * 6 / 10), 255};

    // Nom
    SDL_Rect r1 = {x0, 0, col_w, rh};
    SDL_SetRenderDrawColor(c->renderer, base.r, base.g, base.b, 255);
    SDL_RenderFillRect(c->renderer, &r1);
    draw_text_centered(c, c->font_sm, PLAYER_NAMES[i], blanc, x0, 4, col_w);

    // Score
    SDL_Rect r2 = {x0, rh, col_w, rh};
    SDL_SetRenderDrawColor(c->renderer, dark.r, dark.g, dark.b, 255);
    SDL_RenderFillRect(c->renderer, &r2);
    char buf[32];
    snprintf(buf, sizeof(buf), "Score: %d", g->players[i].score);
    draw_text_centered(c, c->font_sm, buf, blanc, x0, rh + 4, col_w);

    // Les meeples
    SDL_Rect r3 = {x0, 2 * rh, col_w, rh};
    SDL_SetRenderDrawColor(c->renderer, darker.r, darker.g, darker.b, 255);
    SDL_RenderFillRect(c->renderer, &r3);
    snprintf(buf, sizeof(buf), "Meeples: %d", g->players[i].meepleCount);
    draw_text_centered(c, c->font_sm, buf, blanc, x0, 2 * rh + 4, col_w);

    if (i > 0) {
      SDL_SetRenderDrawColor(c->renderer, 0, 0, 0, 80);
      SDL_RenderDrawLine(c->renderer, x0, 0, x0, PANEL_TOP);
    }

    if (i == g->currentPlayer) {
      SDL_SetRenderDrawBlendMode(c->renderer, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(c->renderer, 255, 255, 255, 40);
      SDL_Rect hl = {x0, 0, col_w, PANEL_TOP};
      SDL_RenderFillRect(c->renderer, &hl);
      SDL_SetRenderDrawColor(c->renderer, 255, 255, 255, 200);
      SDL_Rect border = {x0 + 1, 1, col_w - 2, PANEL_TOP - 2};
      SDL_RenderDrawRect(c->renderer, &border);
    }
  }
  SDL_SetRenderDrawColor(c->renderer, 70, 50, 20, 255);
  SDL_RenderDrawLine(c->renderer, 0, PANEL_TOP - 1, c->win_w, PANEL_TOP - 1);
  SDL_RenderDrawLine(c->renderer, 0, PANEL_TOP, c->win_w, PANEL_TOP);
}

void rendu_barre_info(SDLContext *c, Game *g, GameState state,
                      Tile *currentTile, int cur_player) {
  int y0 = c->win_h - PANEL_BOT;

  SDL_SetRenderDrawColor(c->renderer, 235, 225, 200, 255);
  SDL_Rect fond = {0, y0, c->win_w, PANEL_BOT};
  SDL_RenderFillRect(c->renderer, &fond);
  SDL_SetRenderDrawColor(c->renderer, 70, 50, 20, 255);
  SDL_RenderDrawLine(c->renderer, 0, y0, c->win_w, y0);
  SDL_RenderDrawLine(c->renderer, 0, y0 + 1, c->win_w, y0 + 1);

  SDL_Color dark = {50, 35, 15, 255};
  SDL_Color player_col = PLAYER_COLORS[cur_player];
  int tiles_left = TILE_COUNT - g->nextTileIndex;

  int px = 12, py = y0 + 8;
  for (int k = 4; k >= 0; k--) {
    SDL_Rect tr = {px + k * 2, py + k * 2, 42, 42};
    Uint8 shade = (Uint8)(190 - k * 15);
    SDL_SetRenderDrawColor(c->renderer, shade, (Uint8)(shade * 3 / 4),
                           (Uint8)(shade / 2), 255);
    SDL_RenderFillRect(c->renderer, &tr);
    SDL_SetRenderDrawColor(c->renderer, 70, 50, 20, 255);
    SDL_RenderDrawRect(c->renderer, &tr);
  }
  char buf[128];
  snprintf(buf, sizeof(buf), "%d", tiles_left);
  draw_text(c, c->font, buf, dark, px + 56, py + 6);

  int msg_x = 140;
  int msg_w = c->win_w - msg_x - (currentTile ? (PANEL_BOT + 10) : 10);

  switch (state) {
  case ETAT_DEBUT_TOUR: {
    snprintf(buf, sizeof(buf), "Au tour de %s !", PLAYER_NAMES[cur_player]);
    draw_text_centered(c, c->font_sm, buf, player_col, msg_x, y0 + 12, msg_w);
    break;
  }
  case ETAT_PLACEMENT: {
    snprintf(buf, sizeof(buf), "Au tour de %s !", PLAYER_NAMES[cur_player]);
    draw_text_centered(c, c->font_sm, buf, player_col, msg_x, y0 + 8, msg_w);
    draw_text_centered(
        c, c->font_sm,
        "Cliquez sur une case valide pour placer  |  R : pivoter", dark, msg_x,
        y0 + 36, msg_w);
    break;
  }
  case ETAT_MEEPLE: {
    snprintf(buf, sizeof(buf), "Au tour de %s !", PLAYER_NAMES[cur_player]);
    draw_text_centered(c, c->font_sm, buf, player_col, msg_x, y0 + 8, msg_w);
    const char *hint =
        g->players[cur_player].meepleCount > 0
            ? "Cliquez sur un segment pour poser un meeple  |  ESPACE : passer"
            : "Plus de meeples !  |  ESPACE : passer";
    draw_text_centered(c, c->font_sm, hint, dark, msg_x, y0 + 36, msg_w);
    break;
  }
  default:
    break;
  }

  if (currentTile && (state == ETAT_PLACEMENT || state == ETAT_PIOCHE ||
                      state == ETAT_DEBUT_TOUR)) {
    int psz = PANEL_BOT - 8;
    int ppx = c->win_w - psz - 4;
    int ppy = y0 + 4;
    SDL_SetRenderDrawColor(c->renderer, 70, 50, 20, 255);
    SDL_Rect frame = {ppx - 2, ppy - 2, psz + 4, psz + 4};
    SDL_RenderDrawRect(c->renderer, &frame);
    rendu_tuile(c, currentTile->id, ppx, ppy, currentTile->rotation, psz);
  }
}

void rendu_fin_partie(SDLContext *c, Game *g) {
  SDL_SetRenderDrawBlendMode(c->renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(c->renderer, 20, 15, 8, 200);
  SDL_Rect fond = {0, 0, c->win_w, c->win_h};
  SDL_RenderFillRect(c->renderer, &fond);

  int winner = 0;
  for (int i = 1; i < g->playerCount; i++)
    if (g->players[i].score > g->players[winner].score)
      winner = i;

  int pw = 520, ph = 90 + g->playerCount * 58 + 50;
  int ppx = (c->win_w - pw) / 2, ppy = (c->win_h - ph) / 2;

  SDL_SetRenderDrawColor(c->renderer, 240, 230, 205, 245);
  SDL_Rect panel = {ppx, ppy, pw, ph};
  SDL_RenderFillRect(c->renderer, &panel);
  SDL_SetRenderDrawColor(c->renderer, 70, 50, 20, 255);
  SDL_RenderDrawRect(c->renderer, &panel);
  panel.x++;
  panel.y++;
  panel.w -= 2;
  panel.h -= 2;
  SDL_RenderDrawRect(c->renderer, &panel);

  SDL_Color titre = {80, 50, 10, 255};
  SDL_Color dark = {40, 30, 10, 255};
  draw_text_centered(c, c->font, "FIN DE PARTIE", titre, ppx, ppy + 12, pw);

  char buf[80];
  snprintf(buf, sizeof(buf), "Vainqueur : %s !", PLAYER_NAMES[winner]);
  draw_text_centered(c, c->font_sm, buf, PLAYER_COLORS[winner], ppx, ppy + 54,
                     pw);

  for (int i = 0; i < g->playerCount; i++) {
    snprintf(buf, sizeof(buf), "%s  —  %d points", PLAYER_NAMES[i],
             g->players[i].score);
    SDL_Color col = (i == winner) ? PLAYER_COLORS[i] : dark;
    draw_text_centered(c, c->font_sm, buf, col, ppx, ppy + 86 + i * 55, pw);
  }
  draw_text_centered(c, c->font_sm, "Appuyez sur ECHAP pour quitter", dark, ppx,
                     ppy + ph - 36, pw);
}
