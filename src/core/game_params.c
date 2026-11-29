#include "core/game_params.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include "constants.h"

static void print_help(void) {
  printf("Usage : ");
  printf("\nOptions :\n");
  printf("  -m, --mode MODE       Mode d'affichage : cli ou sdl  (défaut : "
         "sdl)\n");
  printf(
      "  -p, --players N       Nombre de joueurs [%d..%d]     (défaut : %d)\n",
      MIN_PLAYER, MAX_PLAYER, DEFAULT_NB_PLAYER);
  printf(
      "  -a, --ai N            Nombre de joueurs IA [0..N]    (défaut : %d)\n",
      DEFAULT_NB_AI);
  printf("  -s, --seed N          Graine aléatoire               (défaut : "
         "aléatoire)\n");
  printf("  -t, --max-turns N     Limite de tours (0 = infini)   (défaut : "
         "infini)\n");
  printf("  -l, --levels L1 ...   Niveau de chaque IA : 0 aléatoire, 1 glouton,\n"
         "                        2 max^n                       (défaut : %d)\n",
         DEFAULT_AI_LEVEL);
  printf("  -d, --depth N         Profondeur de recherche max^n  (défaut : %d)\n",
         DEFAULT_AI_DEPTH);
  printf("  -h, --help            Affiche cette aide et quitte\n");
  printf("\nExemples :\n");
  printf(" --mode sdl --players 3 --ai 1 --seed 42\n");
  printf("-m cli -p 2 -t 20\n");
}

Settings initialize_params(int argc, char* argv[]){
    Settings s;
    s.display_mode = DEFAULT_DISPLAY_MODE;
    s.max_turns = DEFAULT_MAX_TURNS;
    s.nb_ai = DEFAULT_NB_AI;
    s.nb_player = DEFAULT_NB_PLAYER;
    s.ai_depth = DEFAULT_AI_DEPTH;
    for (int i = 0; i < MAX_PLAYER; i++) {
        s.ai_levels[i] = DEFAULT_AI_LEVEL;
    }
    srand(time(NULL));
    int seed = rand();
    s.seed = seed;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_help();
            exit(0);
        }
    }
    for (int i = 1; i < argc; i+=2) {
        char* arg = argv[i];
        if (i + 1 >= argc) {
            printf("Valeur manquante pour l'argument %s\n", arg);
            exit(-1);
        }
        char* value = argv[i+1];
        if(strcmp(arg, "--mode") == 0 || strcmp(arg, "-m") == 0){
            if(strcmp(value,"sdl")==0|| strcmp(value,"cli")==0 || strcmp(value, "debug") == 0){
                s.display_mode = value;
            }else{
                printf("Le mode de jeu rentré est invalide, doit être cli,sdl ou debug\n");
                exit(-1);
            }
            continue;
        }
        char* endptr;
        long int lv;
        lv = strtol(value,&endptr,10);
        if(endptr == value || *endptr!='\0'){
            printf("Erreur de format pour l'argument de %s, vous avez rentrer %s\n",arg,value);
            exit(-1);
        }
        int v = (int)lv;

        if(strcmp(arg, "--players") == 0 || strcmp(arg, "--player") == 0 || strcmp(arg, "-p") == 0){
            if(MIN_PLAYER<=v && v<=MAX_PLAYER){
                s.nb_player = v;
            }else{
                printf("Le nombre de joueurs rentrés est incorrect, doit être entre 2 et 5, rentrer : %d\n",v);
                exit(-1);
            }
            continue;
        }
        if(strcmp(arg, "--seed") == 0 || strcmp(arg, "-s") == 0){
            s.seed=v;
            continue;
        }
        if(strcmp(arg, "--ai") == 0 || strcmp(arg, "-a") == 0){
            if(MIN_AI<=v && v<=s.nb_player){
                s.nb_ai = v;
            }else{
                printf("Le nombre d'IA rentrés est incorrect, doit être entre 0 et %d (le nombre de joueurs), rentrer : %d\n",s.nb_player,v);
                exit(-1);
            }
            continue;
        }
        if(strcmp(arg, "--max-turns") == 0 || strcmp(arg, "-t") == 0){
            if(v>0){
            s.max_turns=v;
            }else{
                printf("Le nombre de tours rentrés est incorrect, il doit être strictement supérieur à 0, rentrer: %d\n",v);
                exit(-1);
            }
            continue;
        }
        if (strcmp(arg, "--levels") == 0 || strcmp(arg, "-l") == 0) {
            
            if (s.nb_ai == 0) {
                printf("Il n'y a pas d'IA spécifiées.\n");
                exit(-1);
            }
            
        
            for (int j = 0; j < s.nb_ai; j++) {
                if (i + 1 + j < argc) {
                    s.ai_levels[j] = atoi(argv[i + 1 + j]);
                } else {
                    printf("Pas assez de niveaux spécifiés pour les %d IA.\n", s.nb_ai);
                    exit(-1);
                }
            }
            i += (s.nb_ai - 1); // On avance l'index principal pour sauter ces nombres
            continue;
        }
        if (strcmp(arg, "--depth") == 0 || strcmp(arg, "-d") == 0) {
            if (v > 0) {
                s.ai_depth = v;
            } else {
                printf("Profondeur invalide\n");
                exit(-1);
            }
            continue;
        }
        printf("L'argument rentré est inconnu..., vous avez rentré :%s\n",arg);
        exit(-1);
        
    }
    if (s.nb_ai > s.nb_player) {
        printf("Le nombre d'IA (%d) dépasse le nombre de joueurs (%d)\n", s.nb_ai, s.nb_player);
        exit(-1);
    }
    return s;
}

void print_settings(Settings s) {
    printf("\n--- GAME SETTINGS ---\n");
    printf("Display Mode : %s\n", s.display_mode);
    printf("Players      : %d\n", s.nb_player);
    printf("AI Opponents : %d\n", s.nb_ai);
    printf("Seed         : %d\n", s.seed);
    
    // Cas particulier : si max_turns est -1, on affiche "Infinite"
    if (s.max_turns == -1) {
        printf("Max Turns    : Infinite\n");
    } else {
        printf("Max Turns    : %d\n", s.max_turns);
    }
    printf("---------------------\n\n");
}
