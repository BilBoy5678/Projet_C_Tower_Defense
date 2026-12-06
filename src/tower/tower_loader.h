#ifndef TOWER_LOADER_H
#define TOWER_LOADER_H

#include "tower/tower.h"

// Charge un type de tour depuis un fichier texte, renvoie 1 si le fichier est valide, sinon 0.
int tower_type_load(TowerType *type, const char *chemin);

// Charge tous les fichiers .txt d'un dossier dans le tableau types et renvoie le nombre de types chargés.
int tower_types_load_all(TowerType *types, int nb_max, const char *chemin_dossier);

#endif