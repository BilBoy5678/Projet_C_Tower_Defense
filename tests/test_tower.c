#include <stdio.h>
#include "tower/tower.h"

int main(void) {
    Enemy ennemis[2] = {
        { 5.0f, 3.0f, 30, 1 },   /* à 1 case de la tour : à portée */
        { 10.0f, 3.0f, 30, 1 }   /* à 6 cases : hors de portée */
    };

    Tower t;
    tower_init(&t, 4, 3);

    for (int seconde = 1; seconde <= 5; seconde++) {
        tower_update(&t, ennemis, 2, 1.0f);
        printf("Seconde %d : ennemi 0 = %d PV, ennemi 1 = %d PV\n",
               seconde, ennemis[0].pv, ennemis[1].pv);
    }
    return 0;
}