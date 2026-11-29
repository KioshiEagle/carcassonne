
#include <stdio.h>
#include <string.h>

#include "constants.h"
#include "core/board.h"
#include "ui/debug_display.h"
#include "core/game.h"
#include "core/game_params.h"
#include "ia/ia.h"
#include "ui/sdl_display.h"
#include "core/player.h"
#include "core/tile.h"
#include "core/types.h"

// Type de Terrain en ASCII 
char t_char(TerrainType t) {
    if (t == CITY) return 'C';
    if (t == ROAD) return '+';
    if (t == FIELD) return '.';
    if (t == ABBEY) return 'A';
    return ' ';
}

// Fonctions d'affichage pour le mode debug
void print_board(Board *b) {
    printf("\n================ PLATEAU DE JEU ================\n");
        //Le bord NORD des tuiles
    for (int y = b->min_y - 1; y <= b->max_y + 1; y++) {
        printf("      "); 
        for (int x = b->min_x - 1; x <= b->max_x + 1; x++) {
            Tile *t = get_tile(b, x, y);
            if (t){
                printf("  %c  ", t_char(getTerrainAtSide(t, N_MID)));
            }else{
                printf("     ");
            }   
        }
        printf("\n");

        //Le bord OUEST, l'ID au centre, le bord EST
        printf(" Y=%-3d", y);
        for (int x = b->min_x - 1; x <= b->max_x + 1; x++) {
            Tile *t = get_tile(b, x, y);
            if (t) {
                // cherche si meeple
                int isMeeple = -1;
                for (int s = 0; s < t->segmentCount; s++) {
                    if (t->segments[s].ownerId != -1) {
                        isMeeple = t->segments[s].ownerId;
                        break;
                    }
                }

                char w_char = t_char(getTerrainAtSide(t, W_MID));
                char e_char = t_char(getTerrainAtSide(t, E_MID));

                // affiche au centre
                if (isMeeple != -1) {
                    // Si MEEPLE : M + id joueur
                    printf(" %cM%d%c", w_char, isMeeple, e_char);
                } 
                // 12 (bit du centre si pas d'erreur)
                else if (getTerrainAtSide(t, 12) == ABBEY) { 
                    // si abbaye => A
                    printf(" %c A%c", w_char, e_char);
                } 
                else {
                    // sinon id tuile
                    printf(" %c%02d%c", w_char, t->id + 1, e_char);
                }
            } else {
                printf("  .  "); 
            }
        }
        printf("\n");

        //Le bord SUD des tuiles
        printf("      ");
        for (int x = b->min_x - 1; x <= b->max_x + 1; x++) {
            Tile *t = get_tile(b, x, y);
            if (t){
                printf("  %c  ", t_char(getTerrainAtSide(t, S_MID)));
            }else{   
                printf("     ");
            }
        }
        printf("\n");
    }
    
    //L'axe des X en bas
    printf("\n   X= ");
    for (int x = b->min_x - 1; x <= b->max_x + 1; x++) {
        printf(" %3d ", x);
    }
    printf("\n================================================\n");
}


void print_current_tile(Tile *t) {
    printf("\n--- TUILE PIOCHEE : ID %d ---\n", t->id + 1);
    printf("      %c  \n", t_char(getTerrainAtSide(t, N_MID)));
    printf("    %c %02d %c\n", 
        t_char(getTerrainAtSide(t, W_MID)), 
        t->id + 1, 
        t_char(getTerrainAtSide(t, E_MID)));
    printf("      %c  \n", t_char(getTerrainAtSide(t, S_MID)));
    printf("Legende : C=Ville, +=Route, .=Pre, A=Abbaye\n");
    printf("-----------------------------\n");
}



void print_tile_segments_debug(Tile *t) {
    printf("--- ZONES DE PLACEMENT (ID %d) ---\n", t->id + 1);
    for (int i = 0; i < t->segmentCount; i++) {
        char *typeName;
        switch(t->segments[i].type) {
            case CITY:  typeName = "Ville"; break;
            case ROAD:  typeName = "Route"; break;
            case FIELD: typeName = "Pré"; break;
            case ABBEY: typeName = "Abbaye"; break;
            default:    typeName = "Inconnu";
        }
        printf("Segment %d : %s ", i, typeName);
        
        printf("(Connexions: ");
        if (t->segments[i].connections & CITY_N) printf("Nord ");
        if (t->segments[i].connections & CITY_S) printf("Sud ");
        if (t->segments[i].connections & CITY_E) printf("Est ");
        if (t->segments[i].connections & CITY_W) printf("Ouest ");
        printf(")\n");
    }
}

// Fonction de jeu en mode debug 
void play_debug(Settings s) {
  Game* g = initGame(s.nb_player);

  if (g == NULL) {
    printf("Erreur lors de l'initialisation de la partie");
    return;
  }

  Tile* startTile = createTileFromType(14);
  set_tile(&(g->board), startTile, BOARD_SIZE / 2, BOARD_SIZE / 2);

  int playing = 1;
  while (playing && g->nextTileIndex < TILE_COUNT &&
         (s.max_turns == -1 || g->nbTurns < s.max_turns * s.nb_player)) {
    printf("\n--- TOUR DU JOUEUR %d ---\n", g->currentPlayer);
    g->nbTurns++;
    Tile* currentTile = drawTile(g);

    if (currentTile == NULL) {
      break;
    }
    print_board(&(g->board));
    print_current_tile(currentTile);

    int placed = 0;
    if (g->currentPlayer >= g->playerCount - s.nb_ai) {
      // Joueur IA
      Move m = get_ai_move(g, currentTile, s);
      if (m.x == -1) {
        destroyTile(currentTile);
        g->stack[g->nextTileIndex - 1] = NULL;
        // tuile non plaçable, on skip
      } else {
        // appliquer rotation
        while (currentTile->rotation != m.rotation) rotateTile(currentTile);
        set_tile(&(g->board), currentTile, m.x, m.y);
        if (m.meepleSegmentIdx != -1) {
          placeMeeple(&g->players[g->currentPlayer], &g->board, m.x, m.y,
                      m.meepleSegmentIdx);
        }
        checkCompletedZones(g, m.x, m.y);
        g->currentPlayer = (g->currentPlayer + 1) % s.nb_player;
        
      }
      placed = 1;
    } else {
      while (!placed) {
        Move testMoves[1];
        if (get_all_legal_moves(g, currentTile, testMoves, 1) == 0) {
          printf(
              ">> Cette tuile ne peut pas être placée, elle est défaussée.\n");
          destroyTile(currentTile);
          g->stack[g->nextTileIndex - 1] = NULL;
          g->currentPlayer = (g->currentPlayer + 1) % s.nb_player;
         

          placed = 1;
          break;
        }
        int x, y, rot;
        printf("\nEntrez (X Y Rotation), ou tapez '-1 -1 -1' pour quitter : ");

        if (scanf("%d %d %d", &x, &y, &rot) == 3) {
          // quitter
          if (x == -1 && y == -1 && rot == -1) {
            playing = 0;
            break;
          }

          int original_rotation = currentTile->rotation;
          unsigned int original_segments[TILE_MAX_SEGMENTS];
          for (int i = 0; i < currentTile->segmentCount; i++) {
            original_segments[i] = currentTile->segments[i].connections;
          }

          // applique la rotation
          for (int r = 0; r < rot; r++) {
            rotateTile(currentTile);
          }

          // tente le placement

          if (canPlaceTile(&(g->board), currentTile, x, y)) {
            set_tile(&(g->board), currentTile, x, y);

            printf(">> Tuile placée avec succès !\n");

            // Placement meeple
            if (g->players[g->currentPlayer].meepleCount > 0) {
              int meeple_done = 0;
              while (!meeple_done) {
                int segIdx;
                print_tile_segments_debug(currentTile);
                printf(
                    "Voulez-vous poser un Meeple ? (0-%d pour le segment, -1 "
                    "pour passer) : ",
                    currentTile->segmentCount - 1);

                int res = scanf("%d", &segIdx);

                int c;
                while ((c = getchar()) != '\n' && c != EOF) {
                }

                if (res == 1) {
                  if (segIdx == -1) {
                    printf(">> Vous passez votre tour pour le Meeple.\n");
                    meeple_done = 1;
                  } else if (segIdx >= 0 &&
                             segIdx < currentTile->segmentCount) {
                    if (canPlaceMeeple(&(g->board), x, y, segIdx)) {
                      placeMeeple(&(g->players[g->currentPlayer]), &(g->board),
                                  x, y, segIdx);
                      printf(">> Meeple posé sur le segment %d !\n", segIdx);
                      meeple_done = 1;
                    } else {
                      printf(
                          ">> Impossible : ce territoire est déjà occupé ! "
                          "Choisissez un autre segment ou tapez -1.\n");
                    }
                  } else {
                    printf(
                        ">> Numéro de segment invalide. Veuillez réessayer.\n");
                  }
                } else {
                  printf(">> Erreur de saisie. Veuillez entrer un nombre.\n");
                }
              }
            }

            int points = checkCompletedZones(g, x, y);
            if (points > 0) {
              printf(">> Zone complétée ! Points %d\n", points);
            }

            g->currentPlayer = (g->currentPlayer + 1) % s.nb_player;
           
            placed = 1;
          } else {
            printf(
                ">> Placement invalide ! Les bords ne correspondent pas ou la "
                "case n'est pas adjacente.\n");

            // Remet la tuile état origine
            currentTile->rotation = original_rotation;
            for (int i = 0; i < currentTile->segmentCount; i++) {
              currentTile->segments[i].connections = original_segments[i];
            }
          }
        } else {
          // Au cas où il y a du texte autre
          int c;
          while ((c = getchar()) != '\n' && c != EOF) {
          }
          printf(">> Erreur de saisie : Veuillez entrer trois nombres.\n");
        }
      }
      if (!placed && playing == 0) {
        destroyTile(currentTile);
      }
    }
  }
  calculateFinalScores(g);

  printf("\n--- FIN DE LA PARTIE ! ---\n");
  printf("\n--- SCORES FINAUX ---\n");

  for (int i = 0; i < s.nb_player; i++) {
    printf("Joueur %d : %d points\n", i, g->players[i].score);
  }

  int scoreMax = -1;
  int winner = -1;

  for (int i = 0; i < s.nb_player; i++) {
    if (g->players[i].score > scoreMax) {
      scoreMax = g->players[i].score;
      winner = i;
    }
  }
  printf(">> Gagnant : Joueur %d avec %d points \n", winner, scoreMax);

  free_board(&g->board);

  for (int i = g->nextTileIndex; i < TILE_COUNT; i++) {
    destroyTile(g->stack[i]);
  }
  free(g);
}


