#include <stddef.h>
#include <math.h>
#include "map/enemy.h"

void enemy_init(Enemy *e, float x, float y, const EnemyType *type) {
    e->x = x;
    e->y = y;
    e->type = type;
    e->pv = type->pv;
    e->pv_max = type->pv;
    e->vivant = 1;
    e->vitesse = type->vitesse;
    e->ralenti = 0.0f;
    e->bouclier = type->bouclier;
    e->brulure = 0.0f;
    e->brulure_dps = 0.0f;
    e->brulure_cumul = 0.0f;
}

void enemy_take_damage(Enemy *e, int degats) {

    if (e->vivant != 1){ // ennemi déjà mort ou sorti de la carte
        return;
    }

    if (degats <= 0){ // Ne pas faire baisser la vie du bouclier, pour la tour glace
        return;
    }

    if (e->bouclier > 0) {
        e->bouclier--;
        return; // le bouclier absorbe le coup, -1 sur sa vie sans toucher au pv de l'ennemi
    }
    e->pv -= degats;
    if (e->pv <= 0) {
        e->vivant = 0;
    }
}

void enemy_update_effects(Enemy *e, float dt) {
    if (!e->vivant || e->brulure <= 0.0f)
        return;

    e->brulure -= dt;
    e->brulure_cumul += e->brulure_dps * dt;   // on accumule les fractions de PV

    int degats = (int)e->brulure_cumul;        // dès qu'on atteint 1 PV ou plus, on les retire
    if (degats > 0) {
        e->brulure_cumul -= degats;
        e->pv -= degats;                       // la brûlure ignore le bouclier
        if (e->pv <= 0) {
            e->pv = 0;
            e->vivant = 0;
        }
    }

    if (e->brulure <= 0.0f) {                  // fin de la brûlure
        e->brulure = 0.0f;
        e->brulure_cumul = 0.0f;
    }
}