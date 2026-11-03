#include <SDL/SDL.h>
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

void map_render(const Map *map, SDL_Surface *ecran) {
    int tileSize = 40; // Chaque case fait 40x40 pixels

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            SDL_Rect rect;
            rect.x = x * tileSize;
            rect.y = y * tileSize;
            rect.w = tileSize - 1; // -1 pour laisser une fine bordure entre les cases
            rect.h = tileSize - 1;

            Uint32 couleur;

            switch (map->grid[y][x]) {
                case TILE_ENTRY:
                    couleur = SDL_MapRGB(ecran->format, 0, 255, 0); // Vert
                    break;
                case TILE_EXIT:
                    couleur = SDL_MapRGB(ecran->format, 255, 0, 0); // Rouge
                    break;
                case TILE_PATH:
                    couleur = SDL_MapRGB(ecran->format, 200, 160, 100); // Marron clair
                    break;
                case TILE_EMPTY:
                default:
                    couleur = SDL_MapRGB(ecran->format, 50, 50, 50); // Gris foncé
                    break;
            }

            SDL_FillRect(ecran, &rect, couleur);
        }
    }
}