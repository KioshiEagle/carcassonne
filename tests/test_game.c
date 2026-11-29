#include <stdio.h>
#include <assert.h>
#include "game.h"
#include "tile.h"
#include "player.h"

void test_init_game(void) {
    printf("test_init_game\n");
    Game *g = initGame(2);
    assert(g != NULL);
    assert(g->playerCount == 2);
    assert(g->currentPlayer == 0);
    assert(g->nextTileIndex == 0);
    destroy_game(g);
    printf("test_init_game ok\n");
}

void test_draw_tile(void) {
    printf("test_draw_tile\n");
    Game *g = initGame(2);
    
    Tile* t = drawTile(g);
    assert(t != NULL);
    assert(g->nextTileIndex == 1);
    
    destroy_game(g);
    printf("test_draw_tile ok\n");
}

void test_explore_and_complete_city(void) {
    printf("test_explore_and_complete_city\n");
    Game *g = initGame(2);
    
    Tile *t1 = createTileFromType(13);
    set_tile(&g->board, t1, 50, 50);
    t1->segments[0].ownerId = 0;
    g->players[0].meepleCount--;

    Tile *t2 = createTileFromType(13);
    rotateTile(t2);
    rotateTile(t2);
    set_tile(&g->board, t2, 50, 49);

    int pts = checkCompletedZones(g, 50, 49);
    assert(pts == 4);
    assert(g->players[0].score == 4);
    assert(g->players[0].meepleCount == MEEPLE_COUNT);
    assert(t1->segments[0].ownerId == -1);

    destroy_game(g);
    destroyTile(t1);
    destroyTile(t2);
    printf("test_explore_and_complete_city ok\n");
}

void test_abbey_completion(void) {
    printf("test_abbey_completion\n");
    Game *g = initGame(2);
    
    Tile *t_abbey = createTileFromType(18);
    set_tile(&g->board, t_abbey, 50, 50);
    t_abbey->segments[0].ownerId = 1;
    g->players[1].meepleCount--;

    Tile* neighbors[8];
    int n_idx = 0;

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            Tile *t = createTileFromType(13);
            set_tile(&g->board, t, 50 + dx, 50 + dy);
            neighbors[n_idx++] = t;
        }
    }

    int pts = checkAbbeysAround(g, 50, 50);
    assert(pts == 9);
    assert(g->players[1].score == 9);
    assert(g->players[1].meepleCount == MEEPLE_COUNT);

    destroy_game(g);
    destroyTile(t_abbey);
    for(int i=0; i<8; i++) destroyTile(neighbors[i]);
    printf("test_abbey_completion ok\n");
}

void test_explore_and_complete_road(void) {
    printf("test_explore_and_complete_road\n");
    Game *g = initGame(2);
    
    Tile *t1 = createTileFromType(22);
    set_tile(&g->board, t1, 50, 50);

    Tile *t2 = createTileFromType(21);
    set_tile(&g->board, t2, 51, 50);
    
    t2->segments[0].ownerId = 0;
    g->players[0].meepleCount--;

    Tile *t3 = createTileFromType(22);
    rotateTile(t3);
    rotateTile(t3);
    set_tile(&g->board, t3, 52, 50);

    int pts = checkCompletedZones(g, 52, 50);
    assert(pts == 3);
    assert(g->players[0].score == 3);
    assert(g->players[0].meepleCount == MEEPLE_COUNT);
    assert(t2->segments[0].ownerId == -1);

    destroy_game(g);
    destroyTile(t1);
    destroyTile(t2);
    destroyTile(t3);
    printf("test_explore_and_complete_road ok\n");
}

void test_field_scoring(void) {
    printf("test_field_scoring\n");
    Game *g = initGame(2);
    
    Tile *t1 = createTileFromType(13);
    set_tile(&g->board, t1, 50, 50);
    
    Tile *t2 = createTileFromType(13);
    rotateTile(t2);
    rotateTile(t2);
    set_tile(&g->board, t2, 50, 49);
    
    checkCompletedZones(g, 50, 49);

    t1->segments[1].ownerId = 1;
    g->players[1].meepleCount--;

    calculateFinalScores(g);

    assert(g->players[1].score == 3);

    destroy_game(g);
    destroyTile(t1);
    destroyTile(t2);
    printf("test_field_scoring ok\n");
}

int main(void) {
    printf("Game Tests\n");
    test_init_game();
    test_draw_tile();
    test_explore_and_complete_city();
    test_abbey_completion();
    test_explore_and_complete_road();
    test_field_scoring();
    printf("All Game Tests ok\n");
    return 0;
}
