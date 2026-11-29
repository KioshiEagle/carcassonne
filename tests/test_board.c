#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include "board.h"
#include "tile.h"
#include "constants.h"
#include "types.h"

void test_create_board(void) {
    printf("test_create_board\n");
    Board b = create_board();
    assert(b.size == BOARD_SIZE);
    assert(b.grid != NULL);
    assert(b.min_x == BOARD_SIZE / 2);
    free_board(&b);
    printf("test_create_board ok\n");
}

void test_set_get_tile(void) {
    printf("test_set_get_tile\n");
    Board b = create_board();
    Tile* t = createTileFromType(0);
    
    set_tile(&b, t, 10, 10);
    Tile* fetched = get_tile(&b, 10, 10);
    assert(fetched == t);
    

    assert(b.max_x >= 10);
    assert(b.max_y >= 10);
    
    free_board(&b);
    printf("test_set_get_tile ok\n");
}

void test_can_place_tile(void) {
    printf("test_can_place_tile\n");
    Board b = create_board();
    
    Tile* t1 = createTileFromType(0);
    Tile* t2 = createTileFromType(0);
    
    set_tile(&b, t1, 50, 50);
    
    assert(canPlaceTile(&b, t2, 50, 50) == false);
    
    destroyTile(t2);
    free_board(&b);
    printf("test_can_place_tile ok\n");
}

void test_checkEdge(void) {
    printf("test_checkEdge\n");
    Tile* t13 = createTileFromType(13); 
    Tile* t16 = createTileFromType(16); 

    unsigned int n[3] = {N_LEFT, N_MID, N_RIGHT};
    unsigned int s[3] = {S_LEFT, S_MID, S_RIGHT};

    assert(checkEdge(t13, t16, n, s) == false);

    rotateTile(t16);
    rotateTile(t16);
    
    assert(checkEdge(t13, t16, n, s) == true);

    destroyTile(t13);
    destroyTile(t16);
    printf("test_checkEdge ok\n");
}

void test_canPlaceTile_complex(void) {
    printf("test_canPlaceTile_complex\n");
    Board b = create_board();
    Tile* t_center = createTileFromType(13); 
    set_tile(&b, t_center, 50, 50);

    Tile* t_north = createTileFromType(13); 
    
    assert(canPlaceTile(&b, t_north, 50, 49) == false);

    rotateTile(t_north);
    rotateTile(t_north);
    assert(canPlaceTile(&b, t_north, 50, 49) == true);
    set_tile(&b, t_north, 50, 49); 

    Tile* t_east = createTileFromType(16); 
    assert(canPlaceTile(&b, t_east, 51, 50) == true);
    set_tile(&b, t_east, 51, 50);
    
    Tile* t_corner = createTileFromType(13); 
    rotateTile(t_corner);
    rotateTile(t_corner);
    
    assert(canPlaceTile(&b, t_corner, 51, 49) == true);

    destroyTile(t_corner);
    free_board(&b);
    printf("test_canPlaceTile_complex ok\n");
}

int main(void) {
    printf("Board Tests\n");
    test_create_board();
    test_set_get_tile();
    test_can_place_tile();
    test_checkEdge();
    test_canPlaceTile_complex();
    printf("All Board Tests ok\n");
    return 0;
}
