#include <stdio.h>
#include "tower/behavior.h"

int main(void) {
    // Brûlure : une orbe niveau 1 fait 2 PV par seconde pendant 2 secondes
    EnemyType tank = { "Tank", 120, 0.8f, 0, 25, 120, 70, 40 };
    Enemy e;
    enemy_init(&e, 0.0f, 0.0f, &tank);
    Orb brulure = { ORB_BRULURE, 1 };
    orb_on_hit(&brulure, &e);
    for (int image = 0; image < 150; image++)     // 2,5 secondes à 60 images par seconde
        enemy_update_effects(&e, 1.0f / 60);
    printf("Brulure : %d PV restants (attendu 116)\n", e.pv);

    // Amplificateur : +30 % aux tours dans sa portée (2 cases)
    // Ordre des champs : nom, cout, portee, degats, cadence, cout_amelioration, behavior, aura
    TowerType canon  = { "Canon", 50, 3.0f, 10, 1.0f, 40, behavior_target, 0.0f };
    TowerType rafale = { "Rafale", 40, 3.0f, 2, 3.0f, 45, behavior_target, 0.0f };
    TowerType ampli  = { "Ampli", 70, 2.0f, 0, 1.0f, 50, behavior_amplify, 0.3f };

    Tower t[4];
    tower_init(&t[0], 4, 3, &canon);    // à 1 case de l'ampli
    tower_init(&t[1], 5, 3, &ampli);
    tower_init(&t[2], 6, 3, &rafale);   // à 1 case de l'ampli
    tower_init(&t[3], 10, 3, &canon);   // à 5 cases : trop loin

    tower_apply_auras(t, 4);
    printf("Ampli niv 1 : Canon proche %d (13), Rafale proche %d (3), Canon loin %d (10)\n",
           tower_damage(&t[0]), tower_damage(&t[2]), tower_damage(&t[3]));

    tower_upgrade(&t[1]);               // l'ampli passe niveau 2 : +60 %
    tower_apply_auras(t, 4);
    printf("Ampli niv 2 : Canon proche %d (16)\n", tower_damage(&t[0]));
    return 0;
}