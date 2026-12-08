// Affichage de la carte et conversion des clics.
// Le chargement d'un niveau est dans level.c, le chemin et le déplacement dans pathfinding.c.

#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "map.h"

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
                    couleur = SDL_MapRGB(ecran->format, 0, 200, 0);
                    break;
                case TILE_EXIT:
                    couleur = SDL_MapRGB(ecran->format, 220, 0, 0);
                    break;
                case TILE_WALL:
                    couleur = SDL_MapRGB(ecran->format, 110, 110, 125);
                    break;
                case TILE_TURRET:
                    couleur = SDL_MapRGB(ecran->format, 60, 60, 70);   // la tour elle-même est dessinée par main.c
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

// Petits points blancs le long du chemin que suivent les ennemis en ce moment
void map_render_path(const Map *map, const int dist[][MAP_WIDTH], SDL_Surface *ecran) {
    static const int DX[4] = { 1, -1, 0, 0 };
    static const int DY[4] = { 0, 0, 1, -1 };

    int x = map->entry.x;
    int y = map->entry.y;
    if (dist[y][x] < 0)
        return;

    while (dist[y][x] > 0) {
        int suivant_x = x, suivant_y = y;
        for (int d = 0; d < 4; d++) {
            int nx = x + DX[d];
            int ny = y + DY[d];
            if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT)
                continue;
            if (dist[ny][nx] == dist[y][x] - 1) {
                suivant_x = nx;
                suivant_y = ny;
                break;
            }
        }
        if (suivant_x == x && suivant_y == y)
            break;
        x = suivant_x;
        y = suivant_y;
        if (dist[y][x] > 0)
            filledCircleRGBA(ecran, x * TILE_SIZE + TILE_SIZE / 2, y * TILE_SIZE + TILE_SIZE / 2,
                             4, 255, 255, 255, 70);
    }
}

void map_pixel_to_grid(int pixel_x, int pixel_y, int *grid_x, int *grid_y) {
    *grid_x = pixel_x / TILE_SIZE;
    *grid_y = pixel_y / TILE_SIZE;
}

// Libère la case d'une tour vendue (l'appelant recalcule ensuite le chemin)
void map_remove_turret(Map *map, int grid_x, int grid_y) {
    if (grid_x < 0 || grid_x >= MAP_WIDTH || grid_y < 0 || grid_y >= MAP_HEIGHT)
        return;
    if (map->grid[grid_y][grid_x] == TILE_TURRET)
        map->grid[grid_y][grid_x] = TILE_EMPTY;
}
