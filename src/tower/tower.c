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
    t->investi = 0; // compte l'argent dépensé dans les améliorations
    t->recharge = 0.0f;
    orb_init(&t->orbe);
}

void tower_update(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles, float dt) {
    t->recharge -= dt;
    if (t->recharge > 0)
        return;

    if (t->behavior(t, ennemis, nb_ennemis, projectiles, nb_projectiles))
        t->recharge = 1.0f / t->cadence;   // attaque faite : on recharge, ici on calcule la recharge en focntion du nombre de tirs par seconde
    else
        t->recharge = 0;                   // rien fait : prête à l'image suivante
}

// Prix pour passer au niveau suivant, ou -1 si la tour est déjà au maximum
int tower_upgrade_cost(const Tower *t){
    if (t->niveau >= NIVEAU_MAX){
        return -1;
    }

    return t->type->cout_amelioration * t->niveau;

}

// Passe la tour au niveau suivant (le paiement est fait avant, par l'appelant)
void tower_upgrade(Tower *t){
    if (t->niveau >= NIVEAU_MAX){
        return;
    }

    t->investi += tower_upgrade_cost(t);
    t->niveau++;

    t->degats = (int)(t->degats *(1.0f + 0.5f * (t->niveau - 1))); // +50% DGT
    t->portee = t->type->portee + 0.5f * (t->niveau - 1); // +0.5 cases
}

// Argent rendu au joueur si on vend la tour
int tower_sell_value(const Tower *t){
    return (int)(t->investi * 0.5f + t->type->cout * 0.6f);
}

// Renvoie l'indice de la tour posée sur la case (x, y), ou -1 s'il n'y en a pas
int tower_find(const Tower *tours, int nb_tours, int x, int y) {
    for (int i = 0; i < nb_tours; i++) {
        if (tours[i].x == x && tours[i].y == y)
            return i;   // une tour à été trouvée sur cette case
    }
    return -1;   // aucune tour sur cette case
}

// Retire la tour d'indice i du tableau
void tower_remove(Tower *tours, int *nb_tours, int i) {
    if (i < 0 || i >= *nb_tours)
        return;   // indice invalide : rien à retirer

    tours[i] = tours[*nb_tours - 1];   // la dernière tour prend la place de celle retirée
    (*nb_tours)--;                     // il y a une tour de moins
}
