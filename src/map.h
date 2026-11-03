#ifndef MAP_H
#define MAP_H


#define MAP_WIDTH 16
#define MAP_HEIGHT 12


typedef enum {
    TILE_EMPTY,    
    TILE_PATH,     
    TILE_ENTRY,    
    TILE_EXIT      
} TileType;


typedef struct {
    TileType grid[MAP_HEIGHT][MAP_WIDTH];
} Map;


void map_init(Map *map);

#endif