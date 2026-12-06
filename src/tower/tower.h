#ifndef TOWER_H
#define TOWER_H

#include "map/enemy.h"
#include "tower/projectile.h"

typedef struct Tower Tower;

typedef int (*TowerBehavior)(Tower *t, Enemy *ennemis, int nb_ennemis,
                             Projectile *projectiles, int nb_projectiles);

typedef struct {  // Pour les tours en fichier txt
    char nom[32];
    int cout;
    float portee;
    int degats;
    float cadence;
    TowerBehavior behavior;
} TowerType;

struct Tower {
    int x, y;        // case sur la grille
    float portee;    // en cases
    int degats;
    float cadence;   // tirs par seconde
    float recharge;  // secondes avant le prochain tir
    TowerBehavior behavior;
    const TowerType *type;   // pour retrouver le nom, le coût etc
};

void tower_init(Tower *t, int x, int y, const TowerType *type);
void tower_update(Tower *t, Enemy *ennemis, int nb_ennemis,
                  Projectile *projectiles, int nb_projectiles, float dt);

#endif