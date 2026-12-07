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