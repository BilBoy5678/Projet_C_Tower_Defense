#include "map.h"

void map_init(Map *map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map->grid[y][x] = TILE_EMPTY;
        }
    }

    Waypoint turns[] = {
        {0, 2},
        {4, 2},
        {4, 9},
        {11, 9},
        {11, 4},
        {15, 4}
    };
    int num_turns = 6;

    map->waypoint_count = num_turns;
    for (int i = 0; i < num_turns; i++) {
        map->waypoints[i] = turns[i];
    }

    for (int i = 0; i < num_turns - 1; i++) {
        int x1 = turns[i].x;
        int y1 = turns[i].y;
        int x2 = turns[i + 1].x;
        int y2 = turns[i + 1].y;

        while (x1 != x2 || y1 != y2) {
            map->grid[y1][x1] = TILE_PATH;
            if (x1 < x2) x1++;
            else if (x1 > x2) x1--;
            else if (y1 < y2) y1++;
            else if (y1 > y2) y1--;
        }
    }

    map->grid[turns[0].y][turns[0].x] = TILE_ENTRY;
    map->grid[turns[num_turns - 1].y][turns[num_turns - 1].x] = TILE_EXIT;
}

void map_render(const Map *map, SDL_Surface *ecran) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            SDL_Rect rect;
            rect.x = x * TILE_SIZE;
            rect.y = y * TILE_SIZE;
            rect.w = TILE_SIZE - 1;
            rect.h = TILE_SIZE - 1;

            Uint32 couleur;
            switch (map->grid[y][x]) {
                case TILE_ENTRY:
                    couleur = SDL_MapRGB(ecran->format, 0, 220, 0);
                    break;
                case TILE_EXIT:
                    couleur = SDL_MapRGB(ecran->format, 220, 0, 0);
                    break;
                case TILE_PATH:
                    couleur = SDL_MapRGB(ecran->format, 190, 150, 100);
                    break;
                case TILE_TURRET:
                    couleur = SDL_MapRGB(ecran->format, 50, 130, 230);
                    break;
                case TILE_EMPTY:
                default:
                    couleur = SDL_MapRGB(ecran->format, 45, 45, 45);
                    break;
            }

            SDL_FillRect(ecran, &rect, couleur);
        }
    }
}

void map_pixel_to_grid(int pixel_x, int pixel_y, int *grid_x, int *grid_y) {
    *grid_x = pixel_x / TILE_SIZE;
    *grid_y = pixel_y / TILE_SIZE;
}

int map_can_build(const Map *map, int grid_x, int grid_y) {
    if (grid_x < 0 || grid_x >= MAP_WIDTH || grid_y < 0 || grid_y >= MAP_HEIGHT) {
        return 0;
    }
    return (map->grid[grid_y][grid_x] == TILE_EMPTY);
}

int map_place_turret(Map *map, int grid_x, int grid_y) {
    if (map_can_build(map, grid_x, grid_y)) {
        map->grid[grid_y][grid_x] = TILE_TURRET;
        return 1;
    }
    return 0;
}