//Définit le projectil : position, vitesse, direction, ennemie visé, si il y a un effet particulier
//Fait aussi apparaître le projectile

#include <stddef.h>
#include "tower/projectile.h"
#include <math.h>

int projectile_spawn(Projectile *projectiles, int nb_max, float x, float y , int degats, Enemy *cible, const Orb *orbe){
    for (int i = 0; i < nb_max; i++) {
        if (!projectiles[i].actif) {
            projectiles[i].x = x;
            projectiles[i].y = y;
            projectiles[i].vitesse = 5.0f;
            projectiles[i].degats = degats;
            projectiles[i].cible = cible;
            projectiles[i].actif = 1;
            projectiles[i].orbe = *orbe;
            return 1; // on a crée un projectile dans une case libre, on s'arrête
        }
    }
    return 0; //si le tableau est plein, pas de tir initialisé
}

void projectile_update(Projectile *projectiles, int nb_max, float dt){
    float dx, dy;
    float distance;
    for (int i = 0; i < nb_max; i++){
        if (!projectiles[i].actif){
            continue;
        }
        else if (!projectiles[i].cible->vivant){  
            projectiles[i].actif = 0;
        }
        else {
            dx = projectiles[i].cible->x - projectiles[i].x;
            dy = projectiles[i].cible->y - projectiles[i].y;
            distance = sqrtf(dx * dx + dy * dy);

            if (distance < 0.2f){
                orb_on_hit(&projectiles[i].orbe, projectiles[i].cible);
                enemy_take_damage(projectiles[i].cible, projectiles[i].degats);
                projectiles[i].actif = 0;
            }
            else{
                projectiles[i].x += dx / distance * projectiles[i].vitesse *dt;
                projectiles[i].y += dy / distance * projectiles[i].vitesse *dt;
            }
        }
    }
}