#ifndef GAME_PARAMS_H
#define GAME_PARAMS_H
#include "constants.h"
typedef struct _Settings{
    int nb_player;
    char* display_mode;
    int seed;
    int nb_ai;
    int max_turns;
    int ai_levels[MAX_PLAYER];
    int ai_depth;
}Settings;

Settings initialize_params(int argc, char* argv[]);

void print_settings(Settings s);

#endif
