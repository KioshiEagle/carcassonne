#include "ia/maxn.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include "core/board.h"

static void evaluate_state(Game *g, int *scores){
    Game *copy = copy_game_state(g);
    if (copy != NULL){
        calculateFinalScores(copy);
        for (int i = 0; i < copy->playerCount; i++){
            scores[i] = copy->players[i].score;
        }
        destroy_game(copy);
    } 
    else{
        for (int i = 0; i < g->playerCount; i++){
            scores[i] = g->players[i].score;
        }
    }
}

static int score_move(Game *g, Move m){
    int score = 0;

    int neighbors = 0;
    if (get_tile(&g->board, m.x - 1, m.y) != NULL) neighbors++;
    if (get_tile(&g->board, m.x + 1, m.y) != NULL) neighbors++;
    if (get_tile(&g->board, m.x, m.y - 1) != NULL) neighbors++;
    if (get_tile(&g->board, m.x, m.y + 1) != NULL) neighbors++;
    
    score += neighbors * 10;
    
    if (m.meepleSegmentIdx != -1){
        score += 15;
    }
    


    return score;
}

static void sort_moves(Game *g, Move *moves, int count) {
    int scores[2048];
    for (int i = 0; i < count; i++){
        scores[i] = score_move(g, moves[i]);
    }

    for (int i = 1; i < count; i++){
        Move k_move = moves[i];
        int k_score = scores[i];
        int j = i - 1;
        
        while (j >= 0 && scores[j] < k_score){
            moves[j + 1] = moves[j];
            scores[j + 1] = scores[j];
            j--;
        }
        moves[j + 1] = k_move;
        scores[j + 1] = k_score;
    }


}

static int paranoid_alpha_beta_recursive(Game *g, int depth, int r_player, int alpha, int beta){
    if (depth == 0 || g->nextTileIndex >= TILE_COUNT){
        int scores[MAX_PLAYER];
        evaluate_state(g, scores);
        return scores[r_player];
    }

    Tile *t = drawTile(g);
    if (t == NULL){
        int scores[MAX_PLAYER];
        evaluate_state(g, scores);

        return scores[r_player];
    }

    Move moves[2048];
    int count = get_all_legal_moves(g, t, moves, 2048);

    if (count == 0){
        g->currentPlayer = (g->currentPlayer + 1) % g->playerCount;
        return paranoid_alpha_beta_recursive(g, depth, r_player, alpha, beta);
    }

    sort_moves(g, moves, count);

    int current_player = g->currentPlayer;

    if (current_player == r_player) {

        int best_val = -1234567;
        for (int i = 0; i < count; i++){
            Game *next_state = copy_game_state(g);
            if (!next_state) continue;

            apply_move(next_state, moves[i]);

            int val = paranoid_alpha_beta_recursive(next_state, depth - 1, r_player, alpha, beta);

            destroy_game(next_state);

            if (val > best_val) best_val = val;
            if (best_val > alpha) alpha = best_val;
            if (beta <= alpha) break;
        }

        return best_val;
    } 
    else{
        int best_val = 1234567;

        for (int i = 0; i < count; i++){
            Game *next_state = copy_game_state(g);
            if (!next_state) continue;

            apply_move(next_state, moves[i]);

            int val = paranoid_alpha_beta_recursive(next_state, depth - 1, r_player, alpha, beta);

            destroy_game(next_state);

            if (val < best_val) best_val = val;
            if (best_val < beta) beta = best_val;
            if (beta <= alpha) break;
        }

        
        return best_val;
    }
}

Move get_maxn_move(Game *g, Tile *t, int depth){
    Move moves[2048];
    int count = get_all_legal_moves(g, t, moves, 2048);

    if (count == 0){
        Move noMove ={-1, -1, 0, -1};
        return noMove;
    }
    
    sort_moves(g, moves, count);
    
    int r_player = g->currentPlayer;
    int bestMoveIdx = 0;
    int maxGain = -1234567;
    int alpha = -1234567;
    int beta = 1234567;
    
    for (int i = 0; i < count; i++){
        Game *next_state = copy_game_state(g);
        if (!next_state) continue;

        apply_move(next_state, moves[i]);
        int val = paranoid_alpha_beta_recursive(next_state, depth - 1, r_player, alpha, beta);
        destroy_game(next_state);
        
        if (val > maxGain){
            maxGain = val;
            bestMoveIdx = i;
        }
        
        if (maxGain > alpha){
            alpha = maxGain;
        }
    }




    
    return moves[bestMoveIdx];
}
