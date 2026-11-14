#include <stdio.h>
#include "tower/behavior.h"

#define NB_ENNEMIS 5

/* Remet les 5 ennemis à leur position et à 30 PV.
   La tour est en (4, 3) avec une portée de 3 cases. */
static void reset_ennemis(Enemy *ennemis) {
    float positions[NB_ENNEMIS] = { 5.0f, 6.0f, 7.0f, 9.0f, 12.0f };
    for (int i = 0; i < NB_ENNEMIS; i++) {
        ennemis[i].x = positions[i];
        ennemis[i].y = 3.0f;
        ennemis[i].pv = 30;
        ennemis[i].vivant = 1;
    }
}

static void afficher(const char *titre, Enemy *ennemis) {
    printf("%s\n", titre);
    for (int i = 0; i < NB_ENNEMIS; i++)
        printf("  ennemi %d (a %.0f case(s)) : %d PV\n",
               i, ennemis[i].x - 4.0f, ennemis[i].pv);
    printf("\n");
}

int main(void) {
    Enemy ennemis[NB_ENNEMIS];
    Projectile projectiles[MAX_PROJECTILES] = {0};
    Tower t;
    float dt = 0.1f;

    /* Test 1 : tour ciblée, on simule 1 seconde */
    reset_ennemis(ennemis);
    tower_init(&t, 4, 3, behavior_target);
    for (int image = 0; image < 10; image++) {
        tower_update(&t, ennemis, NB_ENNEMIS, projectiles, MAX_PROJECTILES, dt);
        projectile_update(projectiles, MAX_PROJECTILES, dt);
    }
    afficher("Tour ciblee (1 seconde) : seul l'ennemi 0 doit etre touche", ennemis);

    /* Test 2 : tour de zone, une seule image */
    reset_ennemis(ennemis);
    tower_init(&t, 4, 3, behavior_area);
    tower_update(&t, ennemis, NB_ENNEMIS, projectiles, MAX_PROJECTILES, dt);
    afficher("Tour de zone (1 tir) : les ennemis 0, 1 et 2 doivent etre touches", ennemis);

    return 0;
}