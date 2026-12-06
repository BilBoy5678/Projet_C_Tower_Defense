//Définit le comportement de la tour: dégât ciblé ou en zone, si l'ennemie est à portée...

#include <stddef.h>
#include <math.h>
#include "tower/behavior.h"
#include <string.h>

// Renvoie l'ennemi vivant le plus proche à portée, ou NULL s'il n'y en a pas
static Enemy *find_target(Tower *t, Enemy *ennemis, int nb_ennemis) {
    Enemy *cible = NULL;
    float plus_proche = t->portee;

    for (int i = 0; i < nb_ennemis; i++) {
        if (!ennemis[i].vivant){
            continue;
        }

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

TowerBehavior behavior_from_name(const char *nom){ // renvoie le type de cible de la tour
    
    if (strcmp(nom,"cible") == 0){
        return behavior_target;
    }
    if (strcmp(nom,"zone") == 0){
        return behavior_area;
    }
    return NULL; // si un nom inconnu pour type de ciblen
} 


//Tire sur l'ennemie le plus proche, tire unique, 1 = cible à porté et attaqué, 0 = aucune cible à porté,
int behavior_target(Tower *t, Enemy *ennemis, int nb_ennemis, 
    Projectile *projectiles, int nb_projectiles){
        
    Enemy *cible = find_target(t, ennemis, nb_ennemis);
    if (cible == NULL) {
        return 0;   //Pas d'ennemies à proximité
    }

    return projectile_spawn(projectiles, nb_projectiles, t->x, t->y, t->degats, cible);
    //La fonction renvoie 1 si le projéctile est créer, 0 si le tableau est plein
}

//Fait un attaque de zone autour de lui
int behavior_area(Tower *t, Enemy *ennemis, int nb_ennemis, 
    Projectile *projectiles, int nb_projectiles){

    (void)projectiles;          //ces void servent à faire en sorte qu'il n'y ait pas de warning du compilateur vu qu'il ne sont pas utilisé
    (void)nb_projectiles;       //dans cette fonction
    
    int touche = 0; //sert à indiquer si un ennemie a été touché

    for (int i = 0; i < nb_ennemis; i++) {
        if (!ennemis[i].vivant)
            continue;

        float dx = ennemis[i].x - t->x;
        float dy = ennemis[i].y - t->y;
        float distance = sqrtf(dx * dx + dy * dy);

        if (distance <= t->portee){
            ennemis[i].pv -= t->degats;
            if (ennemis[i].pv <= 0){
                ennemis[i].pv = 0;
                ennemis[i].vivant = 0;
            } 
            touche = 1;
        }
    }
    return touche;
}