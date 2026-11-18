#ifndef MAP_H
#define MAP_H

#include <SDL/SDL.h>
#include "map/enemy.h"

#define MAP_WIDTH 16
#define MAP_HEIGHT 12
#define TILE_SIZE 50
#define MAX_WAYPOINTS 64

typedef enum {
    TILE_EMPTY,
    TILE_PATH,
    TILE_ENTRY,
    TILE_EXIT,
    TILE_TURRET
} TileType;

typedef struct {
    int x;
    int y;
} Waypoint;

typedef struct {
    TileType grid[MAP_HEIGHT][MAP_WIDTH];
    Waypoint waypoints[MAX_WAYPOINTS];
    int waypoint_count;
} Map;

void map_init(Map *map);
void map_render(const Map *map, SDL_Surface *ecran);
int map_can_build(const Map *map, int grid_x, int grid_y);
int map_place_turret(Map *map, int grid_x, int grid_y);
void map_pixel_to_grid(int pixel_x, int pixel_y, int *grid_x, int *grid_y);

#endif