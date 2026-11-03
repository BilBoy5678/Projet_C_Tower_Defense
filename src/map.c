#include "map.h"

void map_init(Map *map) {
    
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map->grid[y][x] = TILE_EMPTY;
        }
    }

    
    map->grid[5][0] = TILE_ENTRY; 
    for (int x = 1; x < MAP_WIDTH - 1; x++) {
        map->grid[5][x] = TILE_PATH; 
    }
    map->grid[5][MAP_WIDTH - 1] = TILE_EXIT; 
}