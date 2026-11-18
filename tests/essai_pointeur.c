#include <stdio.h>

typedef void (*Comportement)(int degats);

void tir_cible(int degats) {
    printf("Tir sur UN ennemi : %d degats\n", degats);
}

void tir_zone(int degats) {
    printf("Tir sur TOUS les ennemis proches : %d degats\n", degats);
}

int main(void) {
    Comportement c;

    c = tir_cible;
    c(10);          /* appelle tir_cible */

    c = tir_zone;
    c(5);           /* appelle tir_zone */

    return 0;
}