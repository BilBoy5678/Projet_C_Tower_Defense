#ifndef MAP_H
#define MAP_H

#include "map/enemy.h"

struct SDL_Surface;   // déclaré ici pour ne pas obliger les fichiers sans affichage à inclure SDL

#define MAP_WIDTH 16
#define MAP_HEIGHT 12
#define TILE_SIZE 50

// Résultats de map_try_place
#define PLACE_OK        1    // la tour est posée
#define PLACE_INVALIDE  0    // case non constructible (mur, entrée, sortie, déjà une tour...)
#define PLACE_BLOQUE   -1    // refusé : la pose boucherait complètement le chemin

typedef enum {
    TILE_EMPTY,    // case libre : les ennemis passent, le joueur peut construire
    TILE_WALL,     // mur du niveau : infranchissable, non constructible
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

// Distance (en cases) de chaque case jusqu'à la sortie, -1 si la sortie est inatteignable.
// Tous les ennemis utilisent ce même tableau : ils descendent la distance case après case.
typedef int DistField[MAP_HEIGHT][MAP_WIDTH];

// ---------- map.c : affichage et clics ----------
void map_render(const Map *map, struct SDL_Surface *ecran);
void map_render_path(const Map *map, const int dist[][MAP_WIDTH], struct SDL_Surface *ecran);
void map_pixel_to_grid(int pixel_x, int pixel_y, int *grid_x, int *grid_y);
void map_remove_turret(Map *map, int grid_x, int grid_y);

// ---------- pathfinding.c : plus court chemin ----------

// Parcours en largeur (BFS) depuis la sortie. Remplit dist.
// Renvoie 1 si l'entrée peut atteindre la sortie, 0 sinon.
int path_compute(const Map *map, DistField dist);

// Pose une tour sur la case (x, y) si c'est possible ET si le chemin reste ouvert
// (pour l'entrée et pour chaque ennemi vivant). Met alors dist à jour.
// Renvoie PLACE_OK, PLACE_INVALIDE ou PLACE_BLOQUE. Ne touche pas à l'argent.
int map_try_place(Map *map, int x, int y, const Enemy *ennemis, int nb_ennemis, DistField dist);

// Fait avancer un ennemi vers la sortie (vitesse du type, ralentissement de Billy inclus).
// Renvoie 1 quand l'ennemi atteint la sortie : il est alors vivant = 0 avec pv > 0.
int map_move_enemy(Enemy *e, float dt, DistField dist);

#endif
