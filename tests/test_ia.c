#include <stdio.h>
#include <assert.h>
#include "game.h"
#include "tile.h"
#include "player.h"
#include "board.h"
#include <stdlib.h>

void test_get_all_legal_moves(void) {
    printf("test_get_all_legal_moves\n");
    Game *g = initGame(2);
    
    Tile *t_start = createTileFromType(13);
    set_tile(&g->board, t_start, 50, 50);

    Tile *t_new = createTileFromType(13);

    Move moves[100];
    int count = get_all_legal_moves(g, t_new, moves, 100);
    
    assert(count == 30);

    destroy_game(g);
    destroyTile(t_start);
    destroyTile(t_new);


    printf("test_get_all_legal_moves ok\n");
}

void test_copy_game_state(void) {
    printf("test_copy_game_state\n");
    Game *g = initGame(2);
    
    Tile *t_start = drawTile(g);
    set_tile(&g->board, t_start, 50, 50);
    g->players[0].score = 10;
    
    Game *copy = copy_game_state(g);
    assert(copy != NULL);
    assert(copy->players[0].score == 10);
    assert(get_tile(&copy->board, 50, 50) != NULL);
    
    copy->players[0].score = 20;
    Tile *t_new = drawTile(copy);
    set_tile(&copy->board, t_new, 51, 50);

    assert(g->players[0].score == 10);
    assert(get_tile(&g->board, 51, 50) == NULL);

    destroy_game(g);
    destroy_game(copy);

    printf("test_copy_game_state ok\n");
}

int main(void) {
    printf("IA Tests\n");
    test_get_all_legal_moves();
    test_copy_game_state();
    printf("All IA Tests ok\n");
    return 0;
}
