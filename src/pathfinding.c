// Plus court chemin (BFS), pose de tour sans blocage et déplacement des ennemis.

#include <string.h>
#include <math.h>
#include "map.h"

static const int DX[4] = { 1, -1, 0, 0 };
static const int DY[4] = { 0, 0, 1, -1 };

// Une case bloque les ennemis si c'est un mur ou une tour
static int est_bloquee(const Map *map, int x, int y) {
    return map->grid[y][x] == TILE_WALL || map->grid[y][x] == TILE_TURRET;
}

// Case occupée par un ennemi : la case dont le centre est le plus proche
static void case_de(const Enemy *e, int *cx, int *cy) {
    *cx = (int)(e->x + 0.5f);
    *cy = (int)(e->y + 0.5f);
    if (*cx < 0) *cx = 0;
    if (*cx >= MAP_WIDTH) *cx = MAP_WIDTH - 1;
    if (*cy < 0) *cy = 0;
    if (*cy >= MAP_HEIGHT) *cy = MAP_HEIGHT - 1;
}

int path_compute(const Map *map, DistField dist) {
    for (int y = 0; y < MAP_HEIGHT; y++)
        for (int x = 0; x < MAP_WIDTH; x++)
            dist[y][x] = -1;

    Cell file[MAP_WIDTH * MAP_HEIGHT];   // file du parcours en largeur
    int debut = 0, fin = 0;

    file[fin++] = map->exit;
    dist[map->exit.y][map->exit.x] = 0;

    while (debut < fin) {
        Cell c = file[debut++];
        for (int d = 0; d < 4; d++) {
            int nx = c.x + DX[d];
            int ny = c.y + DY[d];
            if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT)
                continue;
            if (dist[ny][nx] != -1 || est_bloquee(map, nx, ny))
                continue;
            dist[ny][nx] = dist[c.y][c.x] + 1;   // une case plus loin de la sortie
            file[fin].x = nx;
            file[fin].y = ny;
            fin++;
        }
    }
    return dist[map->entry.y][map->entry.x] != -1;
}

int map_try_place(Map *map, int x, int y, const Enemy *ennemis, int nb_ennemis, DistField dist) {
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT)
        return PLACE_INVALIDE;
    if (map->grid[y][x] != TILE_EMPTY)
        return PLACE_INVALIDE;

    // On pose la tour pour de bon, on teste, et on l'enlève si le chemin est coupé
    map->grid[y][x] = TILE_TURRET;

    DistField test;
    int ok = path_compute(map, test);

    for (int i = 0; ok && i < nb_ennemis; i++) {
        if (!ennemis[i].vivant)
            continue;
        int cx, cy;
        case_de(&ennemis[i], &cx, &cy);
        if ((cx == x && cy == y) || test[cy][cx] == -1)
            ok = 0;   // la tour écraserait un ennemi, ou un ennemi n'aurait plus de chemin
    }

    if (!ok) {
        map->grid[y][x] = TILE_EMPTY;
        return PLACE_BLOQUE;
    }
    memcpy(dist, test, sizeof(DistField));
    return PLACE_OK;
}

int map_move_enemy(Enemy *e, float dt, DistField dist) {
    if (!e->vivant)
        return 0;

    // Ralentissement posé par la tour de glace (behavior_slow) : on le décompte ici
    float vitesse = e->vitesse;
    if (e->ralenti > 0.0f) {
        vitesse *= FACTEUR_RALENTI;
        e->ralenti -= dt;
        if (e->ralenti < 0.0f)
            e->ralenti = 0.0f;
    }

    int cx, cy;
    case_de(e, &cx, &cy);

    if (dist[cy][cx] == 0) {   // l'ennemi est arrivé sur la sortie
        e->vivant = 0;         // pv reste > 0 : "sorti", pas "tué"
        return 1;
    }
    if (dist[cy][cx] < 0)
        return 0;              // pas de chemin (ne devrait pas arriver : la pose est refusée avant)

    // Case voisine la plus proche de la sortie
    int bx = cx, by = cy, bd = dist[cy][cx];
    for (int d = 0; d < 4; d++) {
        int nx = cx + DX[d];
        int ny = cy + DY[d];
        if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT)
            continue;
        if (dist[ny][nx] >= 0 && dist[ny][nx] < bd) {
            bd = dist[ny][nx];
            bx = nx;
            by = ny;
        }
    }

    float dx = bx - e->x;
    float dy = by - e->y;
    float distance = sqrtf(dx * dx + dy * dy);
    float pas = vitesse * dt;

    if (distance <= pas) {
        e->x = (float)bx;
        e->y = (float)by;
    } else {
        e->x += dx / distance * pas;
        e->y += dy / distance * pas;
    }
    return 0;
}
