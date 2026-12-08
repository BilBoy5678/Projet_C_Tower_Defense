#ifndef BEHAVIOR_H
#define BEHAVIOR_H

#include "tower/tower.h"

#define DUREE_RALENTI 2.0f   // seconde de ralentissement une fois touché

int behavior_target(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles);
                    
int behavior_area(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles);

int behavior_slow(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles);

int behavior_amplify(Tower *t, Enemy *ennemis, int nb_ennemis, Projectile *projectiles, int nb_projectiles);

TowerBehavior behavior_from_name(const char *nom);
#endif