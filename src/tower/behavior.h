#ifndef BEHAVIOR_H
#define BEHAVIOR_H

#include "tower/tower.h"

int behavior_target(Tower *t, Enemy *ennemis, int nb_ennemis,
                    Projectile *projectiles, int nb_projectiles);
                    
int behavior_area(Tower *t, Enemy *ennemis, int nb_ennemis,
                  Projectile *projectiles, int nb_projectiles);

#endif