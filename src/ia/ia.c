#include "ia/ia.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include "ia/maxn.h"

Move get_random_move(Game *g, Tile *t){
    Move moves[2048];
    int count = get_all_legal_moves(g, t, moves, 2048);
    
    if (count == 0){
        Move noMove = {-1, -1, 0, -1};
        return noMove;
    }
    
    int randomIndex = rand() % count;
    return moves[randomIndex];
}

Move get_greedy_move(Game *g, Tile *t){
    Move moves[2048];
    int count = get_all_legal_moves(g, t, moves, 2048);
    
    if (count == 0){
        Move noMove = {-1, -1, 0, -1};
        return noMove;
    }
    
    int bestMoveIdx = 0;
    int maxGain = -1;
    int currentPlayerIdx = g->currentPlayer;
    int initialScore = g->players[currentPlayerIdx].score;
    
    for (int i = 0; i < count; i++){
        Game *copy = copy_game_state(g);
        if (copy == NULL) continue;
        
        apply_move(copy, moves[i]);
        
        int currentGain = copy->players[currentPlayerIdx].score - initialScore;
        
        if (currentGain > maxGain){
            maxGain = currentGain;
            bestMoveIdx = i;
        }
        
        destroy_game(copy);
    }
    
    return moves[bestMoveIdx];
}

Move get_ai_move(Game *g, Tile *t, Settings s) {
    int nb_humains = s.nb_player - s.nb_ai;
    int ai_index = g->currentPlayer - nb_humains; // quel IA joue 
    
    
    if (ai_index < 0 || ai_index >= s.nb_ai){
        return get_random_move(g, t);
    }

    int current_ai_level = s.ai_levels[ai_index];

    
    if (current_ai_level == 0){
        return get_random_move(g, t);
    } else if (current_ai_level == 1){
        return get_greedy_move(g, t);
    } else if (current_ai_level == 2){
        return get_maxn_move(g, t, s.ai_depth); 
    } else {
        return get_random_move(g, t);
    }

}

