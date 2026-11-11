#include <stddef.h>
#include <math.h>
#include "tower/tower.h"

void tower_init(Tower *t, int x, int y) {
    t->x = x;
    t->y = y;
    t->portee = 3.0f;
    t->degats = 10;
    t->cadence = 1.0f;
    t->recharge = 0.0f;
}

/* Renvoie l'ennemi vivant le plus proche à portée, ou NULL s'il n'y en a pas. */
static Enemy *find_target(Tower *t, Enemy *ennemis, int nb_ennemis) {
    Enemy *cible = NULL;
    float plus_proche = t->portee;

    for (int i = 0; i < nb_ennemis; i++) {
        if (!ennemis[i].vivant)
            continue;

        float dx = ennemis[i].x - t->x;
        float dy = ennemis[i].y - t->y;
        float distance = sqrtf(dx * dx + dy * dy);

        if (distance <= plus_proche) {
            plus_proche = distance;
            cible = &ennemis[i];
        }
    }
    return cible;
}

void tower_update(Tower *t, Enemy *ennemis, int nb_ennemis,Projectile *projectiles, int nb_projectiles, float dt) {
    t->recharge -= dt;
    if (t->recharge > 0)
        return;

    Enemy *cible = find_target(t, ennemis, nb_ennemis);
    if (cible == NULL) {
        t->recharge = 0;   /* prête à tirer dès qu'un ennemi arrive */
        return;
    }

    if (projectile_spawn(projectiles, nb_projectiles, t->x, t->y, t->degats, cible))
        t->recharge = 1.0f / t->cadence;
}