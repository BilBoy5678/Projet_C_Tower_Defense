// Chargement des niveaux (format clé=valeur comme les fichiers de Billy) et gestion des vagues.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "level.h"

// Enlève les espaces et retours à la ligne au début et à la fin
static void trim(char *s) {
    char *debut = s;
    while (*debut == ' ' || *debut == '\t')
        debut++;
    memmove(s, debut, strlen(debut) + 1);
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n'))
        s[--n] = '\0';
}

// Lit une ligne "vague=Basique 8 1.0 Rapide 5 0.5" : des groupes "type nombre intervalle"
static int lire_vague(Wave *vague, const char *texte, const char *fichier, int no_ligne) {
    vague->nb_groupes = 0;
    const char *p = texte;

    while (*p != '\0') {
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0')
            break;

        if (vague->nb_groupes >= MAX_GROUPES) {
            fprintf(stderr, "level: %s ligne %d: trop de groupes dans une vague (max %d)\n",
                    fichier, no_ligne, MAX_GROUPES);
            return 0;
        }

        WaveGroup *g = &vague->groupes[vague->nb_groupes];
        int lus = 0;
        if (sscanf(p, "%31s %d %f%n", g->type, &g->nombre, &g->intervalle, &lus) != 3) {
            fprintf(stderr, "level: %s ligne %d: groupe attendu sous la forme \"Type nombre intervalle\"\n",
                    fichier, no_ligne);
            return 0;
        }
        if (g->nombre < 1 || g->nombre > 1000 || g->intervalle <= 0.0f || g->intervalle > 60.0f) {
            fprintf(stderr, "level: %s ligne %d: nombre (1-1000) ou intervalle (0-60 s) invalide\n",
                    fichier, no_ligne);
            return 0;
        }
        p += lus;
        vague->nb_groupes++;
    }

    if (vague->nb_groupes == 0) {
        fprintf(stderr, "level: %s ligne %d: vague vide\n", fichier, no_ligne);
        return 0;
    }
    return 1;
}

// Lit les MAP_HEIGHT lignes de la carte. '.' libre, '#' mur, 'S' entrée, 'E' sortie.
static int lire_carte(Level *level, FILE *f, const char *fichier, int *no_ligne) {
    Map *carte = &level->carte;
    int nb_entrees = 0, nb_sorties = 0;
    char ligne[256];

    for (int y = 0; y < MAP_HEIGHT; y++) {
        if (fgets(ligne, sizeof(ligne), f) == NULL) {
            fprintf(stderr, "level: %s: la carte est incomplete (%d lignes sur %d)\n", fichier, y, MAP_HEIGHT);
            return 0;
        }
        (*no_ligne)++;
        trim(ligne);

        if (strlen(ligne) != MAP_WIDTH) {
            fprintf(stderr, "level: %s ligne %d: la ligne de carte doit faire %d caracteres\n",
                    fichier, *no_ligne, MAP_WIDTH);
            return 0;
        }

        for (int x = 0; x < MAP_WIDTH; x++) {
            switch (ligne[x]) {
                case '.': carte->grid[y][x] = TILE_EMPTY; break;
                case '#': carte->grid[y][x] = TILE_WALL; break;
                case 'S':
                    carte->grid[y][x] = TILE_ENTRY;
                    carte->entry.x = x;
                    carte->entry.y = y;
                    nb_entrees++;
                    break;
                case 'E':
                    carte->grid[y][x] = TILE_EXIT;
                    carte->exit.x = x;
                    carte->exit.y = y;
                    nb_sorties++;
                    break;
                default:
                    fprintf(stderr, "level: %s ligne %d: caractere '%c' inconnu (attendu . # S E)\n",
                            fichier, *no_ligne, ligne[x]);
                    return 0;
            }
        }
    }

    if (nb_entrees != 1 || nb_sorties != 1) {
        fprintf(stderr, "level: %s: il faut exactement une entree S et une sortie E\n", fichier);
        return 0;
    }
    return 1;
}

int level_load(Level *level, const char *chemin) {
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        fprintf(stderr, "level: fichier %s introuvable\n", chemin);
        return 0;
    }

    memset(level, 0, sizeof(*level));
    snprintf(level->nom, sizeof(level->nom), "%s", "Sans nom");
    level->argent = 100;
    level->vies = 10;
    level->delai_depart = DELAI_PREMIERE_VAGUE;

    int carte_lue = 0;
    int no_ligne = 0;
    char ligne[256];

    while (!carte_lue && fgets(ligne, sizeof(ligne), f) != NULL) {
        no_ligne++;
        trim(ligne);
        if (ligne[0] == '\0' || ligne[0] == '#')
            continue;   // ligne vide ou commentaire

        if (strcmp(ligne, "carte") == 0) {
            if (!lire_carte(level, f, chemin, &no_ligne)) {
                fclose(f);
                return 0;
            }
            carte_lue = 1;
            continue;
        }

        char *egal = strchr(ligne, '=');
        if (egal == NULL) {
            fprintf(stderr, "level: %s ligne %d: ligne ignoree (forme cle=valeur attendue)\n", chemin, no_ligne);
            continue;
        }
        *egal = '\0';
        char *cle = ligne;
        char *valeur = egal + 1;
        trim(cle);
        trim(valeur);

        if (strcmp(cle, "nom") == 0) {
            snprintf(level->nom, sizeof(level->nom), "%.31s", valeur);
        } else if (strcmp(cle, "argent") == 0) {
            level->argent = atoi(valeur);
        } else if (strcmp(cle, "vies") == 0) {
            level->vies = atoi(valeur);
        } else if (strcmp(cle, "depart") == 0) {
            level->delai_depart = (float)atof(valeur);
        } else if (strcmp(cle, "vague") == 0) {
            if (level->nb_vagues >= MAX_VAGUES) {
                fprintf(stderr, "level: %s ligne %d: trop de vagues (max %d)\n", chemin, no_ligne, MAX_VAGUES);
                fclose(f);
                return 0;
            }
            if (!lire_vague(&level->vagues[level->nb_vagues], valeur, chemin, no_ligne)) {
                fclose(f);
                return 0;
            }
            level->nb_vagues++;
        } else {
            fprintf(stderr, "level: %s ligne %d: cle \"%s\" inconnue, ignoree\n", chemin, no_ligne, cle);
        }
    }
    fclose(f);

    if (!carte_lue) {
        fprintf(stderr, "level: %s: pas de section \"carte\"\n", chemin);
        return 0;
    }
    if (level->nb_vagues == 0) {
        fprintf(stderr, "level: %s: aucune vague definie\n", chemin);
        return 0;
    }
    if (level->vies <= 0 || level->argent < 0 || level->delai_depart < 0.0f || level->delai_depart > 300.0f) {
        fprintf(stderr, "level: %s: argent, vies ou depart invalide\n", chemin);
        return 0;
    }

    DistField dist;
    if (!path_compute(&level->carte, dist)) {
        fprintf(stderr, "level: %s: aucun chemin entre l'entree et la sortie\n", chemin);
        return 0;
    }
    return 1;
}

const EnemyType *level_find_enemy_type(const EnemyType *types, int nb_types, const char *nom) {
    for (int i = 0; i < nb_types; i++) {
        if (strcmp(types[i].nom, nom) == 0)
            return &types[i];
    }
    return NULL;
}

int level_check_types(const Level *level, const EnemyType *types, int nb_types) {
    int ok = 1;
    for (int v = 0; v < level->nb_vagues; v++) {
        for (int g = 0; g < level->vagues[v].nb_groupes; g++) {
            const char *nom = level->vagues[v].groupes[g].type;
            if (level_find_enemy_type(types, nb_types, nom) == NULL) {
                fprintf(stderr, "level: %s: vague %d: ennemi \"%s\" inconnu (voir data/enemies)\n",
                        level->nom, v + 1, nom);
                ok = 0;
            }
        }
    }
    return ok;
}

void wave_init(WaveState *w, const Level *level) {
    w->vague = 0;
    w->groupe = 0;
    w->restant = level->vagues[0].groupes[0].nombre;
    w->delai = level->delai_depart;
    w->en_pause = 1;
    w->terminee = 0;
}

void wave_update(WaveState *w, const Level *level, float dt,
                 const EnemyType *types, int nb_types, Enemy *ennemis, int nb_max) {
    if (w->terminee)
        return;

    w->delai -= dt;
    if (w->delai > 0.0f)
        return;

    w->en_pause = 0;
    const Wave *vague = &level->vagues[w->vague];
    const WaveGroup *g = &vague->groupes[w->groupe];

    const EnemyType *type = level_find_enemy_type(types, nb_types, g->type);
    if (type != NULL) {
        int i = 0;
        while (i < nb_max && ennemis[i].vivant)
            i++;
        if (i == nb_max) {
            w->delai = 0.0f;   // tableau plein : on réessaie à l'image suivante
            return;
        }
        enemy_init(&ennemis[i], (float)level->carte.entry.x, (float)level->carte.entry.y, type);
    }

    w->restant--;
    if (w->restant > 0) {
        w->delai = g->intervalle;
        return;
    }

    // groupe terminé : groupe suivant, sinon vague suivante
    w->groupe++;
    if (w->groupe < vague->nb_groupes) {
        w->restant = vague->groupes[w->groupe].nombre;
        w->delai = vague->groupes[w->groupe].intervalle;
        return;
    }

    w->vague++;
    w->groupe = 0;
    if (w->vague >= level->nb_vagues) {
        w->terminee = 1;
        return;
    }
    w->restant = level->vagues[w->vague].groupes[0].nombre;
    w->delai = DELAI_ENTRE_VAGUES;
    w->en_pause = 1;
}

void wave_skip_pause(WaveState *w) {
    if (!w->terminee && w->en_pause)
        w->delai = 0.0f;
}
