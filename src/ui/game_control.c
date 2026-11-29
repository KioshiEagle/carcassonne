#include "ui/game_control.h"
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include "ui/ncurses_display.h"
#include "core/tile.h"
#include "core/board.h"
#include "core/player.h"
#include "core/game.h"
#include "ia/maxn.h"
#include "core/game_params.h"
#include "ia/ia.h"

int get_segment_at_coords(Tile *tile, int mini_x, int mini_y) {
    if (tile == NULL || mini_x < 0 || mini_y < 0 || mini_x > 2 || mini_y > 2) return -1;

    if (mini_x == 1 && mini_y == 1) {
        for (int i = 0; i < tile->segmentCount; i++) {
            if (tile->segments[i].type == ABBEY) return i;
            if (tile->segments[i].connections & (1 << CENTER)) return i;
        }
        int n_seg = -1, s_seg = -1, e_seg = -1, w_seg = -1;
        for (int i = 0; i < tile->segmentCount; i++) {
            if (tile->segments[i].type != FIELD) {
                if (tile->segments[i].connections & (1 << N_MID)) n_seg = i;
                if (tile->segments[i].connections & (1 << S_MID)) s_seg = i;
                if (tile->segments[i].connections & (1 << E_MID)) e_seg = i;
                if (tile->segments[i].connections & (1 << W_MID)) w_seg = i;
            }
        }
        if (n_seg != -1 && n_seg == s_seg) return n_seg;
        if (e_seg != -1 && e_seg == w_seg) return e_seg;

        int road_seg = -1, road_count = 0;
        for (int i = 0; i < tile->segmentCount; i++) {
            if (tile->segments[i].type == ROAD) { road_seg = i; road_count++; }
        }
        if (road_count == 1) return road_seg;
        if (road_count > 1) return -2;

        int field_seg = -1, field_count = 0;
        for (int i = 0; i < tile->segmentCount; i++) {
            if (tile->segments[i].type == FIELD) { field_seg = i; field_count++; }
        }
        if (field_count == 1) return field_seg;

        return -1;
    }

    int target_bits[3][3][2] = {
        { {0, 11},  {1, -1},  {2, 3} },
        { {10, -1}, {-1, -1}, {4, -1} },
        { {8, 9},   {7, -1},  {6, 5} }
    };

    int bit1 = target_bits[mini_y][mini_x][0];
    int bit2 = target_bits[mini_y][mini_x][1];
    for (int i = 0; i < tile->segmentCount; i++) {
        if (bit1 != -1 && (tile->segments[i].connections & (1 << bit1))) return i;
        if (bit2 != -1 && (tile->segments[i].connections & (1 << bit2))) return i;
    }
    return -1;
}

void handle_meeple_placement(Player *player, Board *board, Game *g, int target_x, int target_y, Tile *tile, int cam_x, int cam_y, Settings s) {
    if (tile == NULL || player == NULL || player->meepleCount <= 0) return;

    int choix_fait = 0;
    int mini_x = 1;
    int mini_y = 1;
    char error_message[100] = "";
    keypad(stdscr, TRUE);
    while (!choix_fait) {
        erase();
        draw_hud_top(g, s);
        draw_board_ncurses_viewport(board, cam_x, cam_y, NULL);
        draw_hud_right(NULL);

		int screen_tile_x = (target_x - cam_x) * 9;
		int screen_tile_y = (target_y - cam_y) * 3 + 4;
		Tile *real_board_tile = get_tile(board, target_x, target_y);
		int active_segment = -1;
		if (real_board_tile != NULL) {
    		active_segment = get_segment_at_coords(real_board_tile, mini_x, mini_y);
        }
        int point_physique = (mini_y * 3) + mini_x;
        draw_tile_ncurses(screen_tile_y, screen_tile_x, real_board_tile, 0, point_physique);
        int info_row = LINES - 4;
        mvprintw(info_row + 1, 0, "[Flèches] Explorer la tuile | [Entrée] Confirmer le Meeple | [Q] Annuler");

        if (active_segment >= 0) {
            int dispo = canPlaceMeeple(board, target_x, target_y, active_segment);

            char terrain_str[20] = "";
            TerrainType t_type = real_board_tile->segments[active_segment].type;
            if (t_type == CITY) strcpy(terrain_str, "Ville");
            else if (t_type == ROAD) strcpy(terrain_str, "Route");
            else if (t_type == FIELD) strcpy(terrain_str, "Pré");
            else if (t_type == ABBEY) strcpy(terrain_str, "Abbaye");

            if (dispo == 1) {
                mvprintw(info_row + 2, 0, "Segment visé : %s -> [ DISPONIBLE ] ", terrain_str);
            } else {
                mvprintw(info_row + 2, 0, "Segment visé : %s -> [ OCCUPÉ ] ", terrain_str);
            }
        }
        else if (active_segment == -2) {
            mvprintw(info_row + 2, 0, "Segment visé : Intersection -> [ INVALIDE ] (Utilisez les flèches pour cibler une route)");
        }
        else {
            mvprintw(info_row + 2, 0, "Segment visé : -> [ Zone neutre / Vide ] (Bougez avec les flèches)");
        }

        if (strlen(error_message) > 0) {
            mvprintw(info_row + 4, 0, "Erreur : %s", error_message);
        }

        refresh();
        int ch = getch();
        error_message[0] = '\0';
        switch (ch) {
            case KEY_UP:
                if (mini_y > 0) mini_y--;
                break;
            case KEY_DOWN:
                if (mini_y < 2) mini_y++;
                break;
            case KEY_LEFT:
                if (mini_x > 0) mini_x--;
                break;
            case KEY_RIGHT:
                if (mini_x < 2) mini_x++;
                break;
            case '\r':
            case '\n':
            case KEY_ENTER:
                if (active_segment >= 0) {
                    if (canPlaceMeeple(board, target_x, target_y, active_segment) == 1) {
                        placeMeeple(player, board, target_x, target_y, active_segment);
                        choix_fait = 1;
                    } else {
                        strcpy(error_message, "Zone dejà contrôlée par un autre joueur !");
                    }
                } else if (active_segment == -2) {
                    strcpy(error_message, "C'est un carrefour ! Choisissez une branche avec les fleches.");
                } else {
                    strcpy(error_message, "Déplacez le viseur sur un élément de paysage valide.");
                }
                break;

            case 'q':
            case 'Q':
                choix_fait = 1;
                break;
        }
    }
}

void draw_end_game_screen(Game *g) {
    clear();
    calculateFinalScores(g);
    Player *sorted[4];
    for (int i = 0; i < g->playerCount; i++) {
        sorted[i] = &(g->players[i]);
    }
    for (int i = 0; i < g->playerCount - 1; i++) {
        for (int j = i + 1; j < g->playerCount; j++) {
            if (sorted[j]->score > sorted[i]->score) {
                Player *temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }
    char *prefixes[] = {"1er", "2nd", "3ème", "4ème"};
    int hauteur_bloc = 1 + 1 + g->playerCount + 2 + 1;
    int start_y = (LINES - hauteur_bloc) / 2;
    if (start_y < 0) start_y = 0;
	char msg_fin[] = "=== FIN DE LA PARTIE ! ===";
	int x_fin = (COLS - (int)strlen(msg_fin)) / 2;
	mvprintw(start_y, x_fin, "%s", msg_fin);
    int y_leaderboard = start_y + 2;
    for (int i = 0; i < g->playerCount; i++) {
        char ligne[128];
        snprintf(ligne, sizeof(ligne), "%s Joueur %d (%d pts)", prefixes[i], sorted[i]->id + 1, sorted[i]->score);
        int start_x = (COLS - (int)strlen(ligne)) / 2;
        mvprintw(y_leaderboard + i, start_x, "%s", ligne);
    }
    char msg_quitter[] = "Appuyez sur n'importe quelle touche pour quitter.";
    int x_quitter = (COLS - (int)strlen(msg_quitter)) / 2;
    mvprintw(y_leaderboard + g->playerCount + 2, x_quitter, "%s", msg_quitter);

    refresh();
    getch();
}

void play_carcassonne_game(Game *g, Settings s) {
    if (g == NULL) return;
    keypad(stdscr, TRUE);
    int jeu_en_cours = 1;

    int cam_x = g->board.size / 2 - 3;
    int cam_y = g->board.size / 2 - 3;
	g->currentPlayer = 0;

	int start_idx = -1;
    for (int i = g->nextTileIndex; i < TILE_COUNT; i++) {
        if (g->stack[i] != NULL && g->stack[i]->id == 17) {
            start_idx = i;
            break;
        }
    }
	if (start_idx != -1) {
        Tile *temp = g->stack[g->nextTileIndex];
        g->stack[g->nextTileIndex] = g->stack[start_idx];
        g->stack[start_idx] = temp;

        Tile *start_tile = drawTile(g);
        int center = g->board.size / 2;
        set_tile(&(g->board), start_tile, center, center);
    }
	int premier_tour = 1;
	int target_x = g->board.size / 2;
	int target_y = g->board.size / 2 - 1;
	int tuile_defaussee = 0;

    while (jeu_en_cours) {
		Player *current_player = &(g->players[g->currentPlayer]);
        Tile *current_tile = drawTile(g);

        if (current_tile == NULL) {
            jeu_en_cours = 0;
            break;
        }

        if (g->currentPlayer >= (g->playerCount - s.nb_ai)) {
            Move m = get_ai_move(g, current_tile, s);
            if(m.x == -1) {
                destroyTile(current_tile);
                continue;
            } else {
                while (current_tile->rotation != m.rotation) {
                    rotateTile(current_tile);
                }
                set_tile(&(g->board), current_tile, m.x, m.y);
                if (m.meepleSegmentIdx != -1) {
                    placeMeeple(&(g->players[g->currentPlayer]), &(g->board), m.x, m.y, m.meepleSegmentIdx);
                }
                checkCompletedZones(g, m.x, m.y);
                cam_x = m.x - 3;
                cam_y = m.y - 3;
                erase();
                draw_hud_top(g, s);
                draw_board_ncurses_viewport(&(g->board), cam_x, cam_y, NULL);
                draw_hud_right(NULL);
                int msg_row = LINES - 3;
                attron(A_BOLD);
                mvprintw(msg_row, 0, "L'IA (Joueur %d) vient de jouer en [%d, %d].", g->players[g->currentPlayer].id + 1, m.x, m.y);
                attroff(A_BOLD);
                refresh();
                g->currentPlayer = (g->currentPlayer + 1) % g->playerCount;
                g->nbTurns++;
            }
            continue;
        }

        if (!tuile_defaussee) {
            if (premier_tour == 1) {
                int center = g->board.size / 2;
                int trouve = 0;
                int coord_test[4][2] = { {center, center - 1}, {center, center + 1}, {center + 1, center}, {center - 1, center}};
                for (int r = 0; r < 4 && !trouve; r++) {
                    if (r > 0) rotateTile(current_tile);
                    for (int i = 0; i < 4; i++) {
                        if (is_valid_placement(&(g->board), current_tile, coord_test[i][0], coord_test[i][1])) {
                            target_x = coord_test[i][0];
                            target_y = coord_test[i][1];
                            trouve = 1;
                            break;
                        }
            		}
        		}
        		while (current_tile->rotation != 0) rotateTile(current_tile);
        		if (!trouve) target_y = center - 1;
        		premier_tour = 0;
            } else {
                target_x = g->board.size / 2;
                target_y = g->board.size / 2;
            }
            cam_x = target_x - 3;
            cam_y = target_y - 3;
		}
        tuile_defaussee = 0;
        int tour_fin = 0;
        char error_message[100] = "";

        while (!tour_fin) {
            erase();

            draw_hud_top(g, s);
            draw_board_ncurses_viewport(&(g->board), cam_x, cam_y,current_tile);
            draw_hud_right(current_tile);
            int screen_x = (target_x - cam_x) * 9;
            int screen_y = (target_y - cam_y) * 3 + 4;
			int valide = is_valid_placement(&(g->board), current_tile, target_x, target_y);
            draw_tile_ncurses(screen_y, screen_x, NULL, 1, valide);

            int menu_row = LINES - 3;
			mvprintw(2, 0, "[Flèches] Déplacer | [R] Tourner | [Entrée] Poser | [D] Défausser | [Q] Quitter");
			int side_col = COLS - 25;
            mvprintw(12, side_col, "Caméra: [%d, %d]", cam_x, cam_y);
            mvprintw(13, side_col, "Curseur: [%d, %d]", target_x, target_y);

            if (strlen(error_message) > 0) {
                mvprintw(menu_row + 1, 0, "Erreur : %s", error_message);
            }

            refresh();
            int ch = getch();
            error_message[0] = '\0';

            switch (ch) {
                case KEY_UP:
                    if (target_y > 0) {
                        target_y--;
                        if (target_y < cam_y + 1 && cam_y > 0) cam_y--;
                    }
                    break;
                case KEY_DOWN:
                    if (target_y < g->board.size - 1) {
                        target_y++;
                        if (target_y > cam_y + 4) cam_y++;
                    }
                    break;
                case KEY_LEFT:
                    if (target_x > 0) {
                        target_x--;
                        if (target_x < cam_x + 1 && cam_x > 0) cam_x--;
                    }
                    break;
                case KEY_RIGHT:
                    if (target_x < g->board.size - 1) {
                        target_x++;
                        if (target_x > cam_x + 3) cam_x++;
                    }
                    break;
                case 'r':
                case 'R':
                    rotateTile(current_tile);
                    break;
                case '\r':
                case '\n':
                case KEY_ENTER:
                    if (valide) {
                        set_tile(&(g->board), current_tile, target_x, target_y);

                        int repondre = 1;
                        int veut_meeple = 0;
                        while (repondre) {
                            erase();
                            draw_hud_top(g, s);
                            draw_board_ncurses_viewport(&(g->board), cam_x, cam_y, NULL);
                            draw_hud_right(NULL);

                            int msg_row = LINES - 4;
                            mvprintw(msg_row + 1, 0, "Tuile posee avec succes !");
                            mvprintw(msg_row + 2, 0, "Voulez-vous placer un Meeple ? Appuyez sur [O] pour Oui | [N] pour Non : ");
                            refresh();

                            int choix_m = getch();
                            if (choix_m == 'o' || choix_m == 'O' || choix_m == 'y' || choix_m == 'Y') {
                                veut_meeple = 1;
                                repondre = 0;
                            }
                            else if (choix_m == 'n' || choix_m == 'N' || choix_m == '\r' || choix_m == '\n' || choix_m == KEY_ENTER) {
                                veut_meeple = 0;
                                repondre = 0;
                            }
                            else if (choix_m == 'q' || choix_m == 'Q') {
                                veut_meeple = 0;
                                repondre = 0;
                            }
                        }
                        if (veut_meeple) {
                            handle_meeple_placement(current_player, &(g->board), g, target_x, target_y, current_tile, cam_x, cam_y, s);
                        }
                        checkCompletedZones(g, target_x, target_y);
                        tour_fin = 1;
                    } else {
                        strcpy(error_message, "Placement INVALIDE !");
                    }
                    break;

                case 'd':
                case 'D':
                {
                    Move coups_possibles[2048];
                    int nb_coups = get_all_legal_moves(g, current_tile, coups_possibles, 2048);
                    if (nb_coups > 0) {
                        strcpy(error_message, "Cette tuile est jouable ! Vous devez la poser.");
                    } else {
                        destroyTile(current_tile);
                        tuile_defaussee = 1;
                        tour_fin = 1;
                    }
                    break;
                }
                case 'q':
                case 'Q':
                    tour_fin = 1;
                    jeu_en_cours = 0;
                    break;
            }
        }
        if (jeu_en_cours && !tuile_defaussee) {
            g->currentPlayer = (g->currentPlayer + 1) % g->playerCount;
            g->nbTurns++;
        }
    }

    draw_end_game_screen(g);
}

void play_cli(Settings s) {
	setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    start_color();

    init_pair(PAIR_VILLE, COLOR_BLUE,    COLOR_BLACK);
    init_pair(PAIR_PRE,   COLOR_GREEN,   COLOR_BLACK);
    init_pair(PAIR_ROAD,  COLOR_YELLOW,  COLOR_BLACK);
    init_pair(PAIR_ABBEY, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(PAIR_EMPTY, COLOR_WHITE,   COLOR_BLACK);
    init_pair(20, COLOR_GREEN, COLOR_BLACK);

    init_pair(PAIR_P0 + 0, COLOR_RED,     COLOR_BLACK);
    init_pair(PAIR_P0 + 1, COLOR_CYAN,    COLOR_BLACK);
    init_pair(PAIR_P0 + 2, COLOR_YELLOW,  COLOR_BLACK);
    init_pair(PAIR_P0 + 3, COLOR_MAGENTA, COLOR_BLACK);

    Game* g = initGame(s.nb_player);

    if (g == NULL) {
        endwin();
        printf("Erreur lors de l'initialisation de la partie Carcassonne.\n");
        return;
    }

    play_carcassonne_game(g, s);

    /*free_board(&g->board);
    for (int i = g->nextTileIndex; i < TILE_COUNT; i++) {
        if (g->stack[i] != NULL) {
            destroyTile(g->stack[i]);
        }
    }*/
    destroy_game(g);
    endwin();
}
