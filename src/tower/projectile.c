//Définit le projectil : position, vitesse, direction, ennemie visé, si il y a un effet particulier
//Fait aussi apparaître le projectile

#include <stddef.h>
#include "tower/projectile.h"

int projectile_spawn(Projectile *projectiles, int nb_max, float x, float y , int degats, Enemy *cible){
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].actif) {
            projectiles[i].x = x;
            projectiles[i].y = y;
            projectiles[i].vitesse = 5.0f;
            projectiles[i].degats = degats;
            projectiles[i].cible = cible;
            projectiles[i].actif = 1;
            return 1; // on a crée un projectile dans une case libre, on s'arrête
        }
    }
    return 0; //si le tableau est plein, pas de tir initialisé
}