#include "tile.h"
#include "types.h"
#include <stddef.h>

// 72 tuiles
const int QUANTITIES[24] = {1, 3, 1, 2, 1, 3, 2, 2, 3, 2, 3, 2,
                            1, 5, 3, 4, 3, 3, 4, 2, 9, 8, 4, 1};

const Tile ALL_TILES[24] = {

    [0] =
        {// 0: Ville Complète (4 côtés) + Bouclier
         .id = 1,
         .segmentCount = 1,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 1,
                       .connections = CITY_N | CITY_E | CITY_S | CITY_W}}},

    [1] =
        {// 1: Ville 3 côtés (N, E, S)
         .id = 2,
         .segmentCount = 2,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 0,
                       .connections = CITY_N | CITY_E | CITY_S},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_W }}},

    [2] =
        {// 2: Ville 3 côtés (N, E, S) + Bouclier
         .id = 3,
         .segmentCount = 2,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 1,
                       .connections = CITY_N | CITY_E | CITY_S},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_W }}},

    [3] =
        {// 3: Ville 3 côtés (N, E, S) + Route W + Bouclier
         .id = 4,
         .segmentCount = 4,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 1,
                       .connections = CITY_N | CITY_E | CITY_S},
                      {.type = ROAD, .hasShield = 0, .connections = ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(S_LEFT)},
                        {.type = FIELD,
                        .hasShield = 0,
                        .connections = M_CP(N_LEFT) }}},

    [4] =
        {// 4: Ville 3 côtés (N, E, S) + Route W
         .id =
             5,
         .segmentCount = 4,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 0,
                       .connections = CITY_N | CITY_E | CITY_S},
                      {.type = ROAD, .hasShield = 0, .connections = ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(S_LEFT)},
                        {.type = FIELD,
                        .hasShield = 0,
                        .connections = M_CP(N_LEFT) }}},

    [5] =
        {// 5: Ville 2 côtés adjacents (N, E)
         .id =
             6,
         .segmentCount = 2,
         .rotation = 0,
         .segments =
             {{.type = CITY, .hasShield = 0, .connections = CITY_N | CITY_E},
              {.type = FIELD, .hasShield = 0, .connections = CITY_S | CITY_W}}},

    [6] =
        {// 6: Ville 2 côtés adjacents (N, E) + Bouclier
         .id =
             7,
         .segmentCount = 2,
         .rotation = 0,
         .segments =
             {{.type = CITY, .hasShield = 1, .connections = CITY_N | CITY_E},
              {.type = FIELD, .hasShield = 0, .connections = CITY_S | CITY_W}}},

    [7] =
        {// 13: 2 Villes séparées adjacentes (N et E)
         .id =
             8,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = CITY, .hasShield = 0, .connections = CITY_N},
                      {.type = CITY, .hasShield = 0, .connections = CITY_E},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_S | CITY_W}}},

    [8] =
        {// 7: Ville 2 côtés adjacents (N, E) + Route S-W (Tuile de départ)
         .id =
             9,
         .segmentCount = 4,
         .rotation = 0,
         .segments =
             {{.type = CITY, .hasShield = 0, .connections = CITY_N | CITY_E},
              {.type = ROAD, .hasShield = 0, .connections = ROAD_S | ROAD_W},
              {.type = FIELD,
               .hasShield = 0,
               .connections = M_CP(S_LEFT) | M_CP(W_BOT)},
              {.type = FIELD,
               .hasShield = 0,
               .connections = M_CP(S_RIGHT) | M_CP(W_TOP)}}},

    [9] =
        {// 8: Ville 2 côtés adjacents (N, E) + Route S-W + Bouclier
         .id =
             10,
         .segmentCount = 4,
         .rotation = 0,
         .segments =
             {{.type = CITY, .hasShield = 1, .connections = CITY_N | CITY_E},
              {.type = ROAD, .hasShield = 0, .connections = ROAD_S | ROAD_W},
              {.type = FIELD,
               .hasShield = 0,
               .connections = M_CP(S_LEFT) | M_CP(W_BOT)},
              {.type = FIELD,
               .hasShield = 0,
               .connections = M_CP(S_RIGHT) | M_CP(W_TOP)}}},

    [10] =
        {// 12: 2 Villes séparées opposées (N et S)

         .id = 11,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = CITY, .hasShield = 0, .connections = CITY_N},
                      {.type = CITY, .hasShield = 0, .connections = CITY_S},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_E | CITY_W}}},

    [11] =
        {// 10: Ville 2 côtés opposés reliés (N, S) + Bouclier

         .id = 12,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 1,
                       .connections = CITY_N | CITY_S},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_E}}},

    [12] =
        {// 9: Ville 2 côtés opposés reliés (N, S) (Tube)
         .id = 13,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = CITY,
                       .hasShield = 0,
                       .connections = CITY_N | CITY_S},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_E}}},

    [13] =
        {// 11: Ville 1 côté (N)
         .id = 14,
         .segmentCount = 2,
         .rotation = 0,
         .segments = {{.type = CITY, .hasShield = 0, .connections = CITY_N},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_E | CITY_S | CITY_W}}},

    [14] =
        {// 15: Ville N + Route virage S-W
         .id = 15,
         .segmentCount = 4,
         .rotation = 0,
         .segments = {{.type = CITY, .hasShield = 0, .connections = CITY_N},
                      {.type = ROAD,
                       .hasShield = 0,
                       .connections = ROAD_S | ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_E | M_CP(W_TOP) | M_CP(S_RIGHT)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(S_LEFT) | M_CP(W_BOT)}}},

    [15] =
        {// 14: Ville N + Route droite W-E
         .id = 16,
         .segmentCount = 4,
         .rotation = 0,
         .segments = {{.type = CITY, .hasShield = 0, .connections = CITY_N},
                      {.type = ROAD,
                       .hasShield = 0,
                       .connections = ROAD_E | ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(W_TOP) | M_CP(E_TOP)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_S | M_CP(W_BOT) | M_CP(E_BOT)}}},

    [16] =
        {// 16: Ville N + Route virage S-E
         .id = 17,
         .segmentCount = 4,
         .rotation = 0,
         .segments = {{.type = CITY, .hasShield = 0, .connections = CITY_N},
                      {.type = ROAD,
                       .hasShield = 0,
                       .connections = ROAD_S | ROAD_E},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_W | M_CP(E_TOP) | M_CP(S_LEFT)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(S_RIGHT) | M_CP(E_BOT)}}},

    [17] =
        {// 17: Ville N + Route en T (S, E, W)
         .id = 18,
         .segmentCount = 7,
         .rotation = 0,
         .segments =
             {{.type = CITY, .hasShield = 0, .connections = CITY_N},
              {.type = ROAD, .hasShield = 0, .connections = ROAD_S},
              {.type = ROAD, .hasShield = 0, .connections = ROAD_E},
              {.type = ROAD, .hasShield = 0, .connections = ROAD_W},
              {.type = FIELD, .hasShield = 0, .connections = M_CP(W_TOP) | M_CP(E_TOP)},
              {.type = FIELD,
               .hasShield = 0,
               .connections = M_CP(E_BOT) | M_CP(S_RIGHT)},
              {.type = FIELD,
               .hasShield = 0,
               .connections = M_CP(S_LEFT) | M_CP(W_BOT)}}},

    [18] =
        {// 18: Abbaye (sans route)
         .id = 19,
         .segmentCount = 2,
         .rotation = 0,
         .segments = {{.type = ABBEY,
                       .hasShield = 0,
                       .connections = M_CP(CENTER)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_N | CITY_E | CITY_S | CITY_W}}},

    [19] =
        {// 19: Abbaye + Route W
         .id = 20,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = ABBEY,
                       .hasShield = 0,
                       .connections = M_CP(CENTER)},
                      {.type = ROAD, .hasShield = 0, .connections = ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_N | CITY_E | CITY_S | M_CP(W_TOP) |
                                      M_CP(W_BOT)}}},

    [20] =
        {// 23: Route virage S-W
         .id = 21,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = ROAD,
                       .hasShield = 0,
                       .connections = ROAD_S | ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections =
                           CITY_N | CITY_E | M_CP(W_TOP) | M_CP(S_RIGHT)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(W_BOT) | M_CP(S_LEFT)}}},

    [21] =
        {// 22: Route droite W-E
         .id = 22,
         .segmentCount = 3,
         .rotation = 0,
         .segments = {{.type = ROAD,
                       .hasShield = 0,
                       .connections = ROAD_E | ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_N | M_CP(W_TOP) | M_CP(E_TOP)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_S | M_CP(W_BOT) | M_CP(E_BOT)}}},

    [22] =
        {// 21: Croisement 3 Routes (T)
         .id = 23,
         .segmentCount = 6,
         .rotation = 0,
         .segments = {{.type = ROAD, .hasShield = 0, .connections = ROAD_E},
                      {.type = ROAD, .hasShield = 0, .connections = ROAD_S},
                      {.type = ROAD, .hasShield = 0, .connections = ROAD_W},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = CITY_N | M_CP(E_TOP) | M_CP(W_TOP)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(E_BOT) | M_CP(S_RIGHT)},
                      {.type = FIELD,
                       .hasShield = 0,
                       .connections = M_CP(S_LEFT) | M_CP(W_BOT)}}},

    [23] = {// 20: Croisement 4 Routes
            .id = 24,
            .segmentCount = 8,
            .rotation = 0,
            .segments = {{.type = ROAD, .hasShield = 0, .connections = ROAD_N},
                         {.type = ROAD, .hasShield = 0, .connections = ROAD_E},
                         {.type = ROAD, .hasShield = 0, .connections = ROAD_S},
                         {.type = ROAD, .hasShield = 0, .connections = ROAD_W},
                         {.type = FIELD,
                          .hasShield = 0,
                          .connections = M_CP(N_LEFT) | M_CP(W_TOP)},
                         {.type = FIELD,
                          .hasShield = 0,
                          .connections = M_CP(N_RIGHT) | M_CP(E_TOP)},
                         {.type = FIELD,
                          .hasShield = 0,
                          .connections = M_CP(E_BOT) | M_CP(S_RIGHT)},
                         {.type = FIELD,
                          .hasShield = 0,
                          .connections = M_CP(S_LEFT) | M_CP(W_BOT)}}}};


