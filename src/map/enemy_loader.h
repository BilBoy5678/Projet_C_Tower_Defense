#ifndef ENEMY_LOADER_H
#define ENEMY_LOADER_H

#include "map/enemy.h"

// Charge un type d'ennemi depuis un fichier texte, renvoie 1 si le fichier est valide, 0 sinon.
int enemy_type_load(EnemyType *type, const char *chemin);

// Charge tous les fichiers .txt d'un dossier dans le tableau types. renvoie le nombre de types chargés.
int enemy_types_load_all(EnemyType *types, int nb_max, const char *chemin_dossier);

#endif