// Définit la structure (Struct) du projectile et appelle les fonction
#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "map/enemy.h"

#define MAX_PROJECTILES 100

typedef struct {
    float x, y;        /* position en cases */
    float vitesse;     /* en cases par seconde */
    int degats;
    Enemy *cible;
    int actif;
} Projectile;

int projectile_spawn(Projectile *projectiles, int nb_max,
                     float x, float y, int degats, Enemy *cible);

void projectile_update(Projectile *projectiles, int nb_max, float dt);

#endif