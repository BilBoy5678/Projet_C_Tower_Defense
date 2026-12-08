#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "tower/tower_loader.h"
#include "tower/behavior.h"

int tower_type_load(TowerType *type, const char *chemin) {
    FILE *f = fopen(chemin, "r");
    if (f == NULL)
        return 0;   // le fichier est introuvable

    // Valeurs par défaut, si une ligne manque dans le fichier
    snprintf(type->nom, sizeof(type->nom), "%s", "Sans nom");
    type->cout = 50;
    type->cout_amelioration = -1;   // -1 = pas indiqué dans le fichier
    type->portee = 3.0f;
    type->degats = 10;
    type->cadence = 1.0f;
    type->aura = 0.0f;
    type->behavior = NULL;

    char ligne[128];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        char cle[32], valeur[64];
        if (sscanf(ligne, "%31[^=]=%63[^\n]", cle, valeur) != 2)
            continue;   // ligne vide ou mal écrite, on l'a saute

        valeur[strcspn(valeur, "\r\n")] = '\0';

        if (strcmp(cle, "nom") == 0){
            snprintf(type->nom, sizeof(type->nom), "%.31s", valeur);
        }
        else if (strcmp(cle, "cout") == 0){
            type->cout = atoi(valeur);
        }
        else if (strcmp(cle, "portee") == 0){
            type->portee = (float)atof(valeur);
        }
        else if (strcmp(cle, "degats") == 0){
            type->degats = atoi(valeur);
        }
        else if (strcmp(cle, "cadence") == 0){
            type->cadence = (float)atof(valeur);
        }
        else if (strcmp(cle, "comportement") == 0){
            type->behavior = behavior_from_name(valeur);
        }
        else if (strcmp(cle, "aura") == 0){
            type->aura = (float)atof(valeur);
        }
        else if (strcmp(cle, "cout_amelioration") == 0){
            type->cout_amelioration = atoi(valeur);
        }
    }

    fclose(f);

    if (type->cout_amelioration < 0)
    type->cout_amelioration = type->cout;

    if (type->behavior == NULL)
        return 0;   // type de comportement inconnu ou absent : type invalide
    return 1;
}

// Renvoie 1 si le nom se termine par ".txt"
static int finit_par_txt(const char *nom) {
    size_t n = strlen(nom);
    return n > 4 && strcmp(nom + n - 4, ".txt") == 0;
}

int tower_types_load_all(TowerType *types, int nb_max, const char *chemin_dossier) {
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

        if (tower_type_load(&types[nb], chemin))
            nb++;   // on ne compte que les fichiers valides
    }

    closedir(dossier);
    return nb;
}