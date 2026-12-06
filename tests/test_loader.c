#include <stdio.h>
#include "tower/tower_loader.h"
#include "tower/behavior.h"

#define MAX_TYPES 10

int main(void) {
    TowerType types[MAX_TYPES];
    int nb = tower_types_load_all(types, MAX_TYPES, "data/towers");

    printf("%d type(s) charge(s)\n", nb);
    for (int i = 0; i < nb; i++) {
        printf("- %s : cout %d, portee %.1f, degats %d, cadence %.1f, %s\n",
               types[i].nom, types[i].cout, types[i].portee,
               types[i].degats, types[i].cadence,
               types[i].behavior == behavior_area ? "zone" : "cible");
    }
    return 0;
}