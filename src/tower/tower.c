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
    t->niveau = 1;
    t->investi = type->cout;   // la tour a coûté son prix d'achat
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

// Prix pour passer au niveau suivant, ou -1 si la tour est déjà au maximum
int tower_upgrade_cost(Tower *t){
    if (t->niveau >= NIVEAU_MAX){
        return -1;
    }

    t->investi += tower_upgrade_cost(t);
    t->niveau++;

    t->degats = (int)(t->degats *(1.0f + 0.5f * (t->niveau - 1))); // +50% DGT
    t->portee = t->type->portee 0.5f * (t->niveau -1); // +0.5 cases
}

// Passe la tour au niveau suivant (le paiement est fait avant, par l'appelant)
void tower_upgrade(Tower *t){

}

// Argent rendu au joueur si on vend la tour
int tower_sell_value(const Tower *t){

}

// Renvoie l'indice de la tour posée sur la case (x, y), ou -1 s'il n'y en a pas
int tower_find(const Tower *tours, int nb_tours, int x, int y){

}

// Retire la tour d'indice i du tableau
void tower_remove(Tower *tours, int *nb_tours, int i){

}