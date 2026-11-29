#include <stdio.h>
#include <assert.h>
#include "tile.h"
#include "types.h"
#include "constants.h"

void print_tile_segments(const Tile* tile) {
    printf("Tile ID: %d, Rotation: %d, Segments: %d\n", tile->id, tile->rotation, tile->segmentCount);
    for (int i = 0; i < tile->segmentCount; i++) {
        printf("  Segment %d: Type %d, Connections: 0x%X\n", i, tile->segments[i].type, tile->segments[i].connections);
    }
}

void test_rotate_tile_id_11(void) {
    printf("test_rotate_tile_id_11\n");
    Tile* tile = createTileFromType(13);
    assert(tile != NULL);
    assert(tile->id == 13);
    assert(tile->rotation == 0);
    assert(tile->segmentCount == 2);

    assert(tile->segments[0].type == CITY);
    assert(tile->segments[0].connections == CITY_N);

    assert(tile->segments[1].type == FIELD);
    assert(tile->segments[1].connections == (CITY_E | CITY_S | CITY_W));

    rotateTile(tile);
    assert(tile->rotation == 1);
    assert(tile->segments[0].connections == CITY_E);
    assert(tile->segments[1].connections == (CITY_S | CITY_W | CITY_N));

    rotateTile(tile);
    assert(tile->rotation == 2);
    assert(tile->segments[0].connections == CITY_S);
    assert(tile->segments[1].connections == (CITY_W | CITY_N | CITY_E));

    rotateTile(tile);
    assert(tile->rotation == 3);
    assert(tile->segments[0].connections == CITY_W);
    assert(tile->segments[1].connections == (CITY_N | CITY_E | CITY_S));

    rotateTile(tile);
    assert(tile->rotation == 0);
    assert(tile->segments[0].connections == CITY_N);
    assert(tile->segments[1].connections == (CITY_E | CITY_S | CITY_W));

    destroyTile(tile);
    printf("test_rotate_tile_id_11 ok\n");
}

void test_rotate_tile_id_19(void) {
    printf("test_rotate_tile_id_19\n");
    Tile* tile = createTileFromType(19);
    assert(tile != NULL);
    assert(tile->id == 19);
    assert(tile->rotation == 0);
    assert(tile->segmentCount == 3);

    assert(tile->segments[0].type == ABBEY);
    assert(tile->segments[0].connections == M_CP(CENTER));

    assert(tile->segments[1].type == ROAD);
    assert(tile->segments[1].connections == ROAD_W);

    rotateTile(tile);
    assert(tile->rotation == 1);
    assert(tile->segments[0].connections == M_CP(CENTER));
    assert(tile->segments[1].connections == ROAD_N);

    rotateTile(tile);
    assert(tile->rotation == 2);
    assert(tile->segments[0].connections == M_CP(CENTER));
    assert(tile->segments[1].connections == ROAD_E);

    rotateTile(tile);
    assert(tile->rotation == 3);
    assert(tile->segments[0].connections == M_CP(CENTER));
    assert(tile->segments[1].connections == ROAD_S);

    rotateTile(tile);
    assert(tile->rotation == 0);
    assert(tile->segments[0].connections == M_CP(CENTER));
    assert(tile->segments[1].connections == ROAD_W);

    destroyTile(tile);
    printf("test_rotate_tile_id_19 ok\n");
}

void test_rotate_tile_id_16(void) {
    printf("Running test_rotate_tile_id_16 (detailed 4 rotations)...\n");
    Tile* tile = createTileFromType(16);
    assert(tile != NULL);
    assert(tile->rotation == 0);
    assert(tile->segmentCount == 4);

    assert(tile->segments[0].type == CITY);
    assert(tile->segments[0].connections == CITY_N);

    assert(tile->segments[1].type == ROAD);
    assert(tile->segments[1].connections == (ROAD_S | ROAD_E));

    assert(tile->segments[2].type == FIELD);
    assert(tile->segments[2].connections == (CITY_W | M_CP(E_TOP) | M_CP(S_LEFT)));

    assert(tile->segments[3].type == FIELD);
    assert(tile->segments[3].connections == (M_CP(S_RIGHT) | M_CP(E_BOT)));

    rotateTile(tile);
    assert(tile->rotation == 1);
    assert(tile->segments[0].connections == CITY_E);
    assert(tile->segments[1].connections == (ROAD_W | ROAD_S));
    assert(tile->segments[2].connections == (CITY_N | M_CP(S_RIGHT) | M_CP(W_TOP)));
    assert(tile->segments[3].connections == (M_CP(W_BOT) | M_CP(S_LEFT)));

    rotateTile(tile);
    assert(tile->rotation == 2);
    assert(tile->segments[0].connections == CITY_S);
    assert(tile->segments[1].connections == (ROAD_N | ROAD_W));
    assert(tile->segments[2].connections == (CITY_E | M_CP(W_BOT) | M_CP(N_RIGHT)));
    assert(tile->segments[3].connections == (M_CP(N_LEFT) | M_CP(W_TOP)));

    rotateTile(tile);
    assert(tile->rotation == 3);
    assert(tile->segments[0].connections == CITY_W);
    assert(tile->segments[1].connections == (ROAD_E | ROAD_N));
    assert(tile->segments[2].connections == (CITY_S | M_CP(N_LEFT) | M_CP(E_BOT)));
    assert(tile->segments[3].connections == (M_CP(E_TOP) | M_CP(N_RIGHT)));

    rotateTile(tile);
    assert(tile->rotation == 0);
    assert(tile->segments[0].connections == CITY_N);
    assert(tile->segments[1].connections == (ROAD_S | ROAD_E));
    assert(tile->segments[2].connections == (CITY_W | M_CP(E_TOP) | M_CP(S_LEFT)));
    assert(tile->segments[3].connections == (M_CP(S_RIGHT) | M_CP(E_BOT)));

    destroyTile(tile);
    printf("test_rotate_tile_id_16 ok\n");
}

void test_rotate_tile_id_16_loop(void) {
    printf("Running test_rotate_tile_id_16_loop\n");
    Tile* tile = createTileFromType(16);
    assert(tile != NULL);
    assert(tile->rotation == 0);
    assert(tile->segmentCount == 4);

    unsigned int initial_connections[4];
    for (int i = 0; i < tile->segmentCount; i++) {
        initial_connections[i] = tile->segments[i].connections;
    }

    for (int r = 1; r <= 20; r++) {
        rotateTile(tile);
        assert(tile->rotation == r % 4);

        if (r % 4 == 0) {
            for (int i = 0; i < tile->segmentCount; i++) {
                assert(tile->segments[i].connections == initial_connections[i]);
            }
        }
    }

    destroyTile(tile);
    printf("test_rotate_tile_id_16_loop ok\n");
}

int main(void) {
    printf("Tile Rotation Tests\n");
    test_rotate_tile_id_11();
    test_rotate_tile_id_19();
    test_rotate_tile_id_16();
    test_rotate_tile_id_16_loop();
    printf("All Tile Rotation Tests Ok\n");
    return 0;
}
