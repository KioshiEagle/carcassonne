#include "ui/ncurses_display.h"
#include <ncurses.h>
#include <string.h>
#include "core/tile.h"
#include "core/board.h"
#include "core/types.h"
#include "constants.h"

void init_visual_grid(Tile* tile, TerrainType out_grid[3][3]) {
    if (tile == NULL || out_grid == NULL) return;
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            out_grid[y][x] = FIELD;
        }
    }
    for (int i = 0; i < tile->segmentCount; i++) {
        if (tile->segments[i].type == CITY) {
            unsigned int conn = tile->segments[i].connections;
            if (conn & (1 << N_MID))   { out_grid[0][0] = CITY; out_grid[0][1] = CITY; out_grid[0][2] = CITY; }
            if (conn & (1 << E_MID))   { out_grid[0][2] = CITY; out_grid[1][2] = CITY; out_grid[2][2] = CITY; }
            if (conn & (1 << S_MID))   { out_grid[2][0] = CITY; out_grid[2][1] = CITY; out_grid[2][2] = CITY; }
            if (conn & (1 << W_MID))   { out_grid[0][0] = CITY; out_grid[1][0] = CITY; out_grid[2][0] = CITY; }
        }
    }
    for (int i = 0; i < tile->segmentCount; i++) {
        if (tile->segments[i].type == ROAD) {
            unsigned int conn = tile->segments[i].connections;
            if (conn & (1 << N_MID)) out_grid[0][1] = ROAD;
            if (conn & (1 << E_MID)) out_grid[1][2] = ROAD;
            if (conn & (1 << S_MID)) out_grid[2][1] = ROAD;
            if (conn & (1 << W_MID)) out_grid[1][0] = ROAD;
        }
    }
    int a_un_centre_specifique = 0;
    for (int i = 0; i < tile->segmentCount; i++) {
        if (tile->segments[i].type == ABBEY) {
            out_grid[1][1] = ABBEY;
            a_un_centre_specifique = 1;
        }
        else if (tile->segments[i].type == CITY && (tile->segments[i].connections & (1 << CENTER))) {
            out_grid[1][1] = CITY;
            a_un_centre_specifique = 1;
        }
    }
    if (!a_un_centre_specifique) {
        if (out_grid[0][1] == out_grid[2][1] && out_grid[0][1] != FIELD) {
            out_grid[1][1] = out_grid[0][1];
        }
        else if (out_grid[1][0] == out_grid[1][2] && out_grid[1][0] != FIELD) {
            out_grid[1][1] = out_grid[1][0];
        }
        else if (out_grid[0][1] == ROAD || out_grid[1][2] == ROAD ||
                 out_grid[2][1] == ROAD || out_grid[1][0] == ROAD) {
            out_grid[1][1] = ROAD;
        }
    }
}

int neighbour(Board *board, int target_x, int target_y) {
    if (board == NULL) return 0;
    int has_neighbor = 0;

    if (target_y > 0) {
        if (get_tile(board, target_x, target_y - 1) != NULL) {
            has_neighbor = 1;
        }
    }
    if (target_y < board->size - 1) {
        if (get_tile(board, target_x, target_y + 1) != NULL) {
            has_neighbor = 1;
        }
    }
    if (target_x > 0) {
        if (get_tile(board, target_x - 1, target_y) != NULL) {
            has_neighbor = 1;
        }
    }
    if (target_x < board->size - 1) {
        if (get_tile(board, target_x + 1, target_y) != NULL) {
            has_neighbor = 1;
        }
    }
    return has_neighbor;
}

int is_board_empty(Board *board) {
    if (board == NULL) return 1;
    for (int y = 0; y < board->size; y++) {
        for (int x = 0; x < board->size; x++) {
            if (get_tile(board, x, y) != NULL) {
                return 0;
            }
        }
    }
    return 1;
}

int is_valid_placement(Board *board, Tile *tile, int target_x, int target_y) {
        if (board == NULL || tile == NULL || target_x < 0 || target_x >= board->size || target_y < 0 || target_y >= board->size || get_tile(board, target_x, target_y) != NULL) {
        return 0;
    }

    if (neighbour(board, target_x, target_y) == 0 && !is_board_empty(board)) {
        return 0;
    }

    if (target_y > 0) {
        Tile *neighbor_north = get_tile(board, target_x, target_y - 1);
        if (neighbor_north != NULL) {
            if (getTerrainAtSide(tile, N_MID) != getTerrainAtSide(neighbor_north, S_MID)) {
                return 0;
            }
        }
    }
    if (target_y < board->size - 1) {
        Tile *neighbor_south = get_tile(board, target_x, target_y + 1);
        if (neighbor_south != NULL) {
            if (getTerrainAtSide(tile, S_MID) != getTerrainAtSide(neighbor_south, N_MID)) {
                return 0;
            }
        }
    }
    if (target_x < board->size - 1) {
        Tile *neighbor_east = get_tile(board, target_x + 1, target_y);
        if (neighbor_east != NULL) {
            if (getTerrainAtSide(tile, E_MID) != getTerrainAtSide(neighbor_east, W_MID)) {
                return 0;
            }
        }
    }
    if (target_x > 0) {
        Tile *neighbor_west = get_tile(board, target_x - 1, target_y);
        if (neighbor_west != NULL) {
            if (getTerrainAtSide(tile, W_MID) != getTerrainAtSide(neighbor_west, E_MID)) {
                return 0;
            }
        }
    }

    return 1;
}

void get_route_center(int mask, char* out_text) {
    switch(mask) {
        case  1: strcpy(out_text, " ║ "); break;
        case  2: strcpy(out_text, " ══"); break;
        case  4: strcpy(out_text, " ║ "); break;
        case  8: strcpy(out_text, "══ "); break;
        case  3: strcpy(out_text, " ╚═"); break;
        case  6: strcpy(out_text, " ╔═"); break;
        case 12: strcpy(out_text, "═╗ "); break;
        case  9: strcpy(out_text, "═╝ "); break;
        case  5: strcpy(out_text, " ║ "); break;
        case 10: strcpy(out_text, "═══"); break;
        case  7: strcpy(out_text, " ╠═"); break;
        case 11: strcpy(out_text, "═╩═"); break;
        case 13: strcpy(out_text, "═╣ "); break;
        case 14: strcpy(out_text, "═╦═"); break;
        case 15: strcpy(out_text, "═╬═"); break;
        default: strcpy(out_text, "   "); break;
    }
}

void draw_tile_ncurses(int start_y, int start_x, Tile *tile, int is_cursor, int hint_valide) {
    if (tile == NULL && is_cursor) {
        if (hint_valide == 1) {
            attron(COLOR_PAIR(PAIR_PRE) | A_REVERSE);
            mvprintw(start_y + 0, start_x, "        ");
            mvprintw(start_y + 1, start_x, " [ OK ] ");
            mvprintw(start_y + 2, start_x, "        ");
            attroff(COLOR_PAIR(PAIR_PRE) | A_REVERSE);
        } else {
            attron(COLOR_PAIR(PAIR_P0) | A_REVERSE);
            mvprintw(start_y + 0, start_x, "        ");
            mvprintw(start_y + 1, start_x, " [ NO ] ");
            mvprintw(start_y + 2, start_x, "        ");
            attroff(COLOR_PAIR(PAIR_P0) | A_REVERSE);
        }
        return;
    }

    if (tile == NULL) return;

    TerrainType visual_grid[3][3];
    init_visual_grid(tile, visual_grid);
    int blason_dessine = 0;
    int meeple_deja_affiche[10] = {0};
    int road_mask = 0;
    if (visual_grid[0][1] == ROAD) road_mask |= 1;
    if (visual_grid[1][2] == ROAD) road_mask |= 2;
    if (visual_grid[2][1] == ROAD) road_mask |= 4;
    if (visual_grid[1][0] == ROAD) road_mask |= 8;

    int meeple_x[10], meeple_y[10];
    for (int i = 0; i < 10; i++) { meeple_x[i] = -1; meeple_y[i] = -1; }

    int target_bits[3][3][2] = {
        { {0, 11},  {1, -1},  {2, 3} },
        { {10, -1}, {12, -1}, {4, -1} },
        { {8, 9},   {7, -1},  {6, 5} }
    };

    for (int i = 0; i < tile->segmentCount; i++) {
        if (tile->segments[i].ownerId != -1) {
            if (tile->segments[i].connections & (1 << CENTER)) {
                meeple_x[i] = 1; meeple_y[i] = 1;
            }
            else if (tile->segments[i].type == ROAD) {
                int r_count = 0;
                for (int j = 0; j < tile->segmentCount; j++) if (tile->segments[j].type == ROAD) r_count++;
                if (r_count == 1) {
                    meeple_x[i] = 1; meeple_y[i] = 1;
                }
            }

            if (meeple_x[i] == -1) {
                int found = 0;
                for (int cy = 0; cy < 3 && !found; cy++) {
                    for (int cx = 0; cx < 3 && !found; cx++) {
                        int b1 = target_bits[cy][cx][0];
                        int b2 = target_bits[cy][cx][1];
                        if ((b1 != -1 && (tile->segments[i].connections & (1 << b1))) ||
                            (b2 != -1 && (tile->segments[i].connections & (1 << b2)))) {
                            meeple_x[i] = cx; meeple_y[i] = cy;
                            found = 1;
                        }
                    }
                }
            }
        }
    }

    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            TerrainType current_terrain = visual_grid[y][x];
            int current_point = target_bits[y][x][0];
            int color_pair = PAIR_EMPTY;
            char text[15] = "   ";
            int force_meeple_color_background = 0;

            int bordure_nord  = (x == 1 && y == 0);
            int bordure_est   = (x == 2 && y == 1);
            int bordure_sud   = (x == 1 && y == 2);
            int bordure_ouest = (x == 0 && y == 1);

            int tuile_a_route_nord  = (road_mask & 1);
            int tuile_a_route_est   = (road_mask & 2);
            int tuile_a_route_sud   = (road_mask & 4);
            int tuile_a_route_ouest = (road_mask & 8);

            switch (current_terrain) {
                case CITY:
                    color_pair = PAIR_VILLE;
                    strcpy(text, "███");
                    if (!blason_dessine) {
                        for (int i = 0; i < tile->segmentCount; i++) {
                            if (tile->segments[i].hasShield == 1 && (tile->segments[i].connections & (1 << current_point))) {
                                strcpy(text, " ❖ ");
                                if (tile->segments[i].ownerId != -1) {
                                    force_meeple_color_background = PAIR_P0 + tile->segments[i].ownerId;
                                    meeple_deja_affiche[i] = 1;
                                }
                                blason_dessine = 1;
                                break;
                            }
                        }
                    }
                    break;

                case FIELD:
                    color_pair = PAIR_PRE;
                    strcpy(text, "░░░");
                    if (bordure_nord && tuile_a_route_nord) { color_pair = PAIR_ROAD; strcpy(text, " ║ "); }
                    else if (bordure_est && tuile_a_route_est) { color_pair = PAIR_ROAD; strcpy(text, "═══"); }
                    else if (bordure_sud && tuile_a_route_sud) { color_pair = PAIR_ROAD; strcpy(text, " ║ "); }
                    else if (bordure_ouest && tuile_a_route_ouest) { color_pair = PAIR_ROAD; strcpy(text, "═══"); }
                    break;

                case ABBEY:
                    color_pair = PAIR_ABBEY;
                    if (x == 1 && y == 1) {
                        strcpy(text, " ☗ ");
                        for (int i = 0; i < tile->segmentCount; i++) {
                            if (tile->segments[i].type == ABBEY && tile->segments[i].ownerId != -1) {
                                force_meeple_color_background = PAIR_P0 + tile->segments[i].ownerId;
                                meeple_deja_affiche[i] = 1;
                                break;
                            }
                        }
                    } else strcpy(text, "░░░");
                    break;

                case ROAD:
                    color_pair = PAIR_ROAD;
                    if (x == 1 && y == 1) get_route_center(road_mask, text);
                    else if (bordure_nord) { if (tuile_a_route_nord) strcpy(text, " ║ "); else strcpy(text, "   "); }
                    else if (bordure_est) { if (tuile_a_route_est) strcpy(text, "═══"); else strcpy(text, "   "); }
                    else if (bordure_sud) { if (tuile_a_route_sud) strcpy(text, " ║ "); else strcpy(text, "   "); }
                    else if (bordure_ouest) { if (tuile_a_route_ouest) strcpy(text, "═══"); else strcpy(text, "   "); }
                    break;

                default:
                    color_pair = PAIR_EMPTY;
                    strcpy(text, "   ");
                    break;
            }

            if (current_terrain != ABBEY && !(current_terrain == CITY && strcmp(text, " ❖ ") == 0)) {
                for (int i = 0; i < tile->segmentCount; i++) {
                    if (tile->segments[i].ownerId != -1 && meeple_deja_affiche[i] == 0) {
                        if (meeple_x[i] == x && meeple_y[i] == y) {
                            strcpy(text, " ♟ ");
                            color_pair = PAIR_P0 + tile->segments[i].ownerId;
                            meeple_deja_affiche[i] = 1;
                            break;
                        }
                    }
                }
            }

            int point_physique_ecran = (y * 3) + x;
            int sous_case_survolee = (point_physique_ecran == hint_valide && hint_valide != -1);
            move(start_y + y, start_x + (x * 3));
            if (sous_case_survolee) {
                if (current_terrain == CITY) {
                    attron(COLOR_PAIR(PAIR_EMPTY)); printw("%s", text); attroff(COLOR_PAIR(PAIR_EMPTY));
                } else {
                    attron(COLOR_PAIR(color_pair) | A_REVERSE); printw("%s", text); attroff(COLOR_PAIR(color_pair) | A_REVERSE);
                }
            } else {
                if (force_meeple_color_background != 0) {
                    attron(COLOR_PAIR(force_meeple_color_background) | A_REVERSE);
                    printw("%s", text);
                    attroff(COLOR_PAIR(force_meeple_color_background) | A_REVERSE);
                } else {
                    attron(COLOR_PAIR(color_pair));
                    if (is_cursor) attron(A_REVERSE);
                    printw("%s", text);
                    if (is_cursor) attroff(A_REVERSE);
                    attroff(COLOR_PAIR(color_pair));
                }
            }
        }
    }
}

void draw_hud_top(Game *game, Settings s) {
    if (game == NULL) return;
    attron(A_BOLD);
    mvprintw(0, 0, "=== CARCASSONNE DISPLAY ===");
    attroff(A_BOLD);

    int current_col = 0;
    for (int i = 0; i < game->playerCount; i++) {
        int player_color_pair = PAIR_P0 + game->players[i].id;
        attron(COLOR_PAIR(player_color_pair));

        if (i == game->currentPlayer) {
            attron(A_REVERSE);
        }

        if (i >= (game->playerCount - s.nb_ai)) {
            mvprintw(1, current_col, " J%d (IA): %d pts (%d ♟) ",
                     game->players[i].id + 1,
                     game->players[i].score,
                     game->players[i].meepleCount);
        } else {
            mvprintw(1, current_col, " J%d: %d pts (%d ♟) ",
                     game->players[i].id + 1,
                     game->players[i].score,
                     game->players[i].meepleCount);
        }

        if (i == game->currentPlayer) {
            attroff(A_REVERSE);
        }
        attroff(COLOR_PAIR(player_color_pair));
        current_col += 28;
        mvprintw(1, current_col - 2, "|");
    }
    mvprintw(2, 0, "[Flèches] Déplacer | [R] Tourner | [Entrée] Poser | [D] Défausser | [Q] Quitter");
}

void draw_hud_right(Tile *current_tile) {
    int side_col = COLS - 25;
    mvprintw(5, side_col, ">> TUILE EN MAIN :");
    mvprintw(6, side_col, "╔═════════╗");
    mvprintw(7, side_col, "║         ║");
    mvprintw(8, side_col, "║         ║");
    mvprintw(9, side_col, "║         ║");
    mvprintw(10, side_col, "╚═════════╝");

    if (current_tile != NULL) {
        draw_tile_ncurses(7, side_col + 1, current_tile, 0, -1);
    } else {
        mvprintw(8, side_col + 1, "[Vide]");
    }
}

void draw_board_ncurses_viewport(Board *board, int cam_x, int cam_y, Tile *current_tile) {
    if (board == NULL) return;
    int espace_hauteur_disponible = LINES - 4;
    int espace_largeur_disponible = COLS;
    if (espace_hauteur_disponible < 3) espace_hauteur_disponible = 3;
    if (espace_largeur_disponible < 9) espace_largeur_disponible = 9;

    int view_width  = espace_largeur_disponible / 9 - 3;
    int view_height = espace_hauteur_disponible / 3 - 1;

    for (int v_y = 0; v_y < view_height; v_y++) {
        for (int v_x = 0; v_x < view_width; v_x++) {
            int real_x = cam_x + v_x;
            int real_y = cam_y + v_y;
            if (real_x >= 0 && real_x < board->size && real_y >= 0 && real_y < board->size) {
                Tile *tile = get_tile(board, real_x, real_y);
                int screen_x = v_x * 9;
                int screen_y = v_y * 3 + 4;

                if (tile != NULL) {
                    draw_tile_ncurses(screen_y, screen_x, tile, 0, -1);
                } else {
                    if (current_tile != NULL && is_valid_placement(board, current_tile, real_x, real_y)) {
                        attron(COLOR_PAIR(20) | A_BOLD);
                        mvprintw(screen_y + 1, screen_x + 3, "+");
                        attroff(COLOR_PAIR(20) | A_BOLD);
                    } else {
                        mvprintw(screen_y + 1, screen_x + 3, "·");
                    }
                }
            }
        }
    }
}
