#include <stdio.h>
#include "tower/tower.h"

int main(void) {
    Enemy ennemis[2] = {
        { 5.0f, 3.0f, 30, 1 },   /* à 1 case de la tour : à portée */
        { 10.0f, 3.0f, 30, 1 }   /* à 6 cases : hors de portée */
    };
    Projectile projectiles[MAX_PROJECTILES] = {0};

    Tower t;
    tower_init(&t, 4, 3);

    float dt = 0.1f;
    for (int image = 1; image <= 50; image++) {
        tower_update(&t, ennemis, 2, projectiles, MAX_PROJECTILES, dt);
        projectile_update(projectiles, MAX_PROJECTILES, dt);

        if (image % 5 == 0)
            printf("t = %.1f s : ennemi 0 = %d PV, ennemi 1 = %d PV\n",
                   image * dt, ennemis[0].pv, ennemis[1].pv);
    }
    return 0;
}