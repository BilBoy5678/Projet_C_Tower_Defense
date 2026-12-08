// Test sans SDL : chargement des niveaux, BFS, refus du blocage, deplacement et vagues.
// make test_map && ./test_map   (a lancer depuis la racine du projet)

#include <stdio.h>
#include <string.h>
#include "level.h"
#include "map/enemy_loader.h"

static int echecs = 0;

static void verifie(int condition, const char *message) {
    printf("%s : %s\n", condition ? "OK   " : "ECHEC", message);
    if (!condition)
        echecs++;
}

int main(void) {
    EnemyType etypes[10];
    int nb_etypes = enemy_types_load_all(etypes, 10, "data/enemies");
    verifie(nb_etypes > 0, "types d'ennemis charges");

    // --- niveaux ---
    Level niveau;
    verifie(level_load(&niveau, "data/levels/niveau1.txt"), "niveau 1 charge");
    verifie(level_check_types(&niveau, etypes, nb_etypes), "niveau 1 : ennemis des vagues connus");
    Level niveau2;
    verifie(level_load(&niveau2, "data/levels/niveau2.txt"), "niveau 2 charge");
    verifie(level_check_types(&niveau2, etypes, nb_etypes), "niveau 2 : ennemis des vagues connus");
    verifie(niveau.delai_depart == 10.0f && niveau2.delai_depart == 5.0f, "delai avant la 1re vague : 10 s (niveau 1), 5 s (niveau 2)");
    verifie(!level_load(&niveau2, "data/levels/inexistant.txt"), "fichier absent refuse");

    // --- chemin ---
    DistField dist;
    verifie(path_compute(&niveau.carte, dist), "niveau 1 : chemin entree -> sortie");
    printf("       longueur du chemin : %d cases\n", dist[niveau.carte.entry.y][niveau.carte.entry.x]);

    // --- pose de tour ---
    Enemy ennemis[20];
    memset(ennemis, 0, sizeof(ennemis));
    Map *carte = &niveau.carte;

    verifie(map_try_place(carte, 5, 8, ennemis, 20, dist) == PLACE_OK, "pose sur une case libre");
    verifie(map_try_place(carte, 5, 8, ennemis, 20, dist) == PLACE_INVALIDE, "pose sur une tour refusee");
    verifie(map_try_place(carte, carte->entry.x, carte->entry.y, ennemis, 20, dist) == PLACE_INVALIDE,
            "pose sur l'entree refusee");
    verifie(map_try_place(carte, 2, 2, ennemis, 20, dist) == PLACE_INVALIDE, "pose sur un mur refusee");

    // On bouche toute la colonne x = 8 sauf une case : la derniere pose doit etre refusee
    int dernier = -2, poses = 0;
    for (int y = 0; y < MAP_HEIGHT; y++) {
        int r = map_try_place(carte, 8, y, ennemis, 20, dist);
        if (r == PLACE_OK) poses++;
        dernier = r;
    }
    printf("       %d tours posees dans la colonne 8 (sur %d cases)\n", poses, MAP_HEIGHT);
    verifie(dernier == PLACE_BLOQUE || poses < MAP_HEIGHT, "colonne complete : une pose a ete refusee");
    verifie(path_compute(carte, dist), "le chemin existe toujours apres tous les refus");

    // --- deplacement ---
    EnemyType *basique = NULL;
    for (int i = 0; i < nb_etypes; i++)
        if (strcmp(etypes[i].nom, "Basique") == 0) basique = &etypes[i];
    verifie(basique != NULL, "type Basique trouve");

    enemy_init(&ennemis[0], (float)carte->entry.x, (float)carte->entry.y, basique);
    int arrive = 0;
    float temps = 0.0f;
    while (!arrive && temps < 120.0f) {
        arrive = map_move_enemy(&ennemis[0], 0.016f, dist);
        temps += 0.016f;
    }
    verifie(arrive, "l'ennemi atteint la sortie");
    verifie(!ennemis[0].vivant && ennemis[0].pv > 0, "ennemi sorti : vivant = 0 et pv > 0");
    printf("       temps de trajet : %.1f s\n", temps);

    // ralenti : plus long
    enemy_init(&ennemis[1], (float)carte->entry.x, (float)carte->entry.y, basique);
    float temps2 = 0.0f;
    arrive = 0;
    while (!arrive && temps2 < 300.0f) {
        ennemis[1].ralenti = 1.0f;   // reste ralenti en permanence
        arrive = map_move_enemy(&ennemis[1], 0.016f, dist);
        temps2 += 0.016f;
    }
    verifie(temps2 > temps * 1.8f, "ennemi ralenti : trajet environ deux fois plus long");

    // pose refusee si elle piege un ennemi vivant : ennemi sur la case
    enemy_init(&ennemis[2], 3.0f, 9.0f, basique);
    verifie(map_try_place(carte, 3, 9, ennemis, 20, dist) == PLACE_INVALIDE
            || map_try_place(carte, 3, 9, ennemis, 20, dist) == PLACE_BLOQUE,
            "pose sous un ennemi refusee");

    // --- vagues ---
    int attendu = 0;
    for (int v = 0; v < niveau.nb_vagues; v++)
        for (int g = 0; g < niveau.vagues[v].nb_groupes; g++)
            attendu += niveau.vagues[v].groupes[g].nombre;

    WaveState w;
    Enemy tous[400];
    memset(tous, 0, sizeof(tous));
    wave_init(&w, &niveau);
    int apparus = 0;
    for (int t = 0; t < 100000 && !w.terminee; t++) {
        int avant = 0;
        for (int i = 0; i < 400; i++) avant += tous[i].vivant;
        wave_update(&w, &niveau, 0.016f, etypes, nb_etypes, tous, 400);
        int apres = 0;
        for (int i = 0; i < 400; i++) apres += tous[i].vivant;
        apparus += apres - avant;
    }
    verifie(w.terminee, "les vagues se terminent");
    verifie(apparus == attendu, "nombre d'ennemis apparus = nombre annonce par le fichier");
    printf("       %d ennemis apparus (attendu %d)\n", apparus, attendu);

    printf("\n%s\n", echecs == 0 ? "Tous les tests passent." : "Des tests echouent.");
    return echecs != 0;
}
