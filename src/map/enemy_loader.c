#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "map/enemy_loader.h"

int enemy_type_load(EnemyType *type, const char *chemin) {
    FILE *f = fopen(chemin, "r");
    if (f == NULL)
        return 0;   // le fichier est introuvable

    // Valeurs par défaut, si une ligne manque dans le fichier
    snprintf(type->nom, sizeof(type->nom), "%s", "Sans nom");
    type->pv = 0;
    type->vitesse = 1.0f;
    type->bouclier = 0;
    type->recompense = 10;
    type->r = 200;
    type->g = 50;
    type->b = 50;

    char ligne[128];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        char cle[32], valeur[64];
        if (sscanf(ligne, "%31[^=]=%63[^\n]", cle, valeur) != 2)
            continue;   // ligne vide ou mal écrite, on la saute

        valeur[strcspn(valeur, "\r\n")] = '\0';

        if (strcmp(cle, "nom") == 0)
            snprintf(type->nom, sizeof(type->nom), "%.31s", valeur);
        else if (strcmp(cle, "pv") == 0)
            type->pv = atoi(valeur);
        else if (strcmp(cle, "vitesse") == 0)
            type->vitesse = (float)atof(valeur);
        else if (strcmp(cle, "bouclier") == 0)
            type->bouclier = atoi(valeur);
        else if (strcmp(cle, "recompense") == 0)
            type->recompense = atoi(valeur);
        else if (strcmp(cle, "couleur") == 0)
            sscanf(valeur, "%d %d %d", &type->r, &type->g, &type->b);
    }

    fclose(f);

    if (type->pv <= 0)
        return 0;   // un ennemi sans PV n'a pas de sens : type invalide
    return 1;
}

// Renvoie 1 si le nom se termine par ".txt"
static int finit_par_txt(const char *nom) {
    size_t n = strlen(nom);
    return n > 4 && strcmp(nom + n - 4, ".txt") == 0;
}

int enemy_types_load_all(EnemyType *types, int nb_max, const char *chemin_dossier) {
    DIR *dossier = opendir(chemin_dossier);
    if (dossier == NULL)
        return 0;   // dossier introuvable

    int nb = 0;
    struct dirent *entree;
    while ((entree = readdir(dossier)) != NULL && nb < nb_max) {
        if (!finit_par_txt(entree->d_name))
            continue;   // on ignore ".", ".." et les fichiers qui ne sont pas des .txt

        char chemin[512];
        snprintf(chemin, sizeof(chemin), "%s/%s", chemin_dossier, entree->d_name);

        if (enemy_type_load(&types[nb], chemin))
            nb++;   // on ne compte que les fichiers valides
    }

    closedir(dossier);
    return nb;
}