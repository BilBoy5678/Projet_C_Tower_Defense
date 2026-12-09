#ifndef MAP_H
#define MAP_H

#include "map/enemy.h"

struct SDL_Surface;   

#define MAP_WIDTH 16
#define MAP_HEIGHT 12
#define TILE_SIZE 50

// Résultats de map_try_place
#define PLACE_OK        1    // la tour est posée
#define PLACE_INVALIDE  0    // case non constructible 
#define PLACE_BLOQUE   -1    // refusé 

typedef enum {
    TILE_EMPTY,    // case libre 
    TILE_WALL,     // mur du niveau 
    TILE_ENTRY,    // entrée des ennemis
    TILE_EXIT,     // sortie des ennemis
    TILE_TURRET    // une tour est posée : infranchissable
} TileType;

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    TileType grid[MAP_HEIGHT][MAP_WIDTH];
    Cell entry;
    Cell exit;
} Map;

typedef int DistField[MAP_HEIGHT][MAP_WIDTH];

// ---------- map.c : affichage et clics ----------
void map_render(const Map *map, struct SDL_Surface *ecran);
void map_render_path(const Map *map, const int dist[][MAP_WIDTH], struct SDL_Surface *ecran);
void map_pixel_to_grid(int pixel_x, int pixel_y, int *grid_x, int *grid_y);
void map_remove_turret(Map *map, int grid_x, int grid_y);


int path_compute(const Map *map, DistField dist);

int map_try_place(Map *map, int x, int y, const Enemy *ennemis, int nb_ennemis, DistField dist);

int map_move_enemy(Enemy *e, float dt, DistField dist);

#endif
