//Définit le comportement de la tour: dégât ciblé ou en zone, si l'ennemie est à portée...

#include <stddef.h>
#include <math.h>
#include "tower/behavior.h"
#include <string.h>

// Renvoie l'ennemi vivant le plus proche à portée, ou NULL s'il n'y en a pas, principalement pour la tour target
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
    if (strcmp(nom,"ralenti") == 0){
        return behavior_slow;
    }
        if (strcmp(nom,"ampli") == 0){
        return behavior_amplify;
    }
    return NULL; // si un nom inconnu pour type de ciblen
} 


//Tire sur l'ennemie le plus proche, tire unique, 1 = cible à porté et attaqué, 0 = aucune cible à porté,
int behavior_target(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles){
        
    Enemy *cible = find_target(t, ennemis, nb_ennemis);
    if (cible == NULL) {
        return 0;   //Pas d'ennemies à proximité
    }

    int degats = tower_damage(t);   // base + orbe + amplificateur

    return projectile_spawn(projectiles, nb_projectiles, t->x, t->y, degats, cible, &t->orbe);
}

//Fait un attaque de zone autour de lui
int behavior_area(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles){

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
            orb_on_hit(&t->orbe, &ennemis[i]);
            enemy_take_damage(&ennemis[i], tower_damage(t));
            touche = 1;
        }
    }
    return touche;
}

// Ralentit tous les ennemis à portée pendant DUREE_RALENTI secondes, sans leur faire de dégâts. zone en cercle comme area
int behavior_slow(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles) {

    (void)projectiles;      // pas de projectile pour ce comportement
    (void)nb_projectiles;

    int touche = 0;   // passe à 1 dès qu'un ennemi est ralenti

    for (int i = 0; i < nb_ennemis; i++) {
        if (!ennemis[i].vivant)
            continue;

        float dx = ennemis[i].x - t->x;
        float dy = ennemis[i].y - t->y;
        float distance = sqrtf(dx * dx + dy * dy);

        if (distance <= t->portee) {
            ennemis[i].ralenti = DUREE_RALENTI;   // on relance le compte à rebours
            touche = 1;
        }
    }
    return touche;
}

// L'amplificateur n'attaque pas : son effet passe par tower_apply_auras
int behavior_amplify(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles) {
    (void)t;
    (void)ennemis;
    (void)nb_ennemis;
    (void)projectiles;
    (void)nb_projectiles;
    return 0;
}