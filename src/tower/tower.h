#ifndef TOWER_H
#define TOWER_H

#include "map/enemy.h"

typedef struct {
    int x, y;        /* case sur la grille */
    float portee;    /* en cases */
    int degats;
    float cadence;   /* tirs par seconde */
    float recharge;  /* secondes avant le prochain tir */
} Tower;

void tower_init(Tower *t, int x, int y);
void tower_update(Tower *t, Enemy *ennemis, int nb_ennemis, float dt);

#endif