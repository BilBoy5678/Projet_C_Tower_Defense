#include <stddef.h>
#include <math.h>
#include "tower/tower.h"

void tower_init(Tower *t, int x, int y, const TowerType *type) {
    t->x = x;
    t->y = y;
    t->type = type;
    t->portee = type->portee;
    t->degats = type->degats;
    t->cadence = type->cadence;
    t->behavior = type->behavior;
    t->recharge = 0.0f;
}

void tower_update(Tower *t, Enemy *ennemis, int nb_ennemis,
                  Projectile *projectiles, int nb_projectiles, float dt) {
    t->recharge -= dt;
    if (t->recharge > 0)
        return;

    if (t->behavior(t, ennemis, nb_ennemis, projectiles, nb_projectiles))
        t->recharge = 1.0f / t->cadence;   // attaque faite : on recharge, ici on calcule la recharge en focntion du nombre de tirs par seconde
    else
        t->recharge = 0;                   // rien fait : prête à l'image suivante
}