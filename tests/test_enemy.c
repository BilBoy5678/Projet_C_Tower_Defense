#include <stdio.h>
#include "map/enemy.h"

int main(void) {
    EnemyType bouclier = { "Bouclier", 30, 1.2f, 3, 20, 180, 180, 200 };
    Enemy e;
    enemy_init(&e, 0.0f, 0.0f, &bouclier);

    printf("Depart : %d PV, bouclier %d\n", e.pv, e.bouclier);
    for (int coup = 1; coup <= 6; coup++) {
        enemy_take_damage(&e, 10);
        printf("Coup %d (10 degats) : %d PV, bouclier %d, vivant %d\n",
               coup, e.pv, e.bouclier, e.vivant);
    }

    enemy_take_damage(&e, 10);   // ennemi déjà mort : rien ne doit changer
    printf("Coup sur un ennemi mort : %d PV, vivant %d\n", e.pv, e.vivant);
    return 0;
}