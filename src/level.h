#ifndef LEVEL_H
#define LEVEL_H

#include "map.h"
#include "map/enemy.h"

#define MAX_VAGUES 30
#define MAX_GROUPES 8
#define DELAI_PREMIERE_VAGUE 10.0f   // délai par défaut avant la 1re vague (réglable par niveau avec depart=)
#define DELAI_ENTRE_VAGUES 8.0f      // secondes entre deux vagues

// Un groupe d'ennemis : "nombre" ennemis du type "type", un toutes les "intervalle" secondes
typedef struct {
    char type[32];       // nom de l'ennemi (champ nom= des fichiers de data/enemies)
    int nombre;
    float intervalle;
} WaveGroup;

// Une vague : ses groupes sont joués à la suite
typedef struct {
    WaveGroup groupes[MAX_GROUPES];
    int nb_groupes;
} Wave;

// Un niveau chargé depuis un fichier
typedef struct {
    char nom[32];
    int argent;          // argent de départ
    int vies;            // vies de départ
    float delai_depart;  // secondes avant la 1re vague (temps pour lire et poser des tours)
    Wave vagues[MAX_VAGUES];
    int nb_vagues;
    Map carte;
} Level;

// État du déroulement des vagues pendant la partie
typedef struct {
    int vague;       // indice de la vague en cours (ou de la prochaine si en_pause)
    int groupe;      // groupe en cours dans la vague
    int restant;     // ennemis restant à faire apparaître dans ce groupe
    float delai;     // secondes avant la prochaine apparition
    int en_pause;    // 1 = on attend avant de lancer la vague
    int terminee;    // 1 = tous les ennemis de toutes les vagues sont apparus
} WaveState;

// Charge un niveau. Renvoie 1 si le fichier est valide, 0 sinon (l'erreur est affichée sur stderr).
int level_load(Level *level, const char *chemin);

// Cherche un type d'ennemi par son nom. Renvoie NULL s'il n'existe pas.
const EnemyType *level_find_enemy_type(const EnemyType *types, int nb_types, const char *nom);

// Vérifie que tous les ennemis cités dans les vagues existent. Renvoie 1 si tout est bon.
int level_check_types(const Level *level, const EnemyType *types, int nb_types);

void wave_init(WaveState *w, const Level *level);

// Fait apparaître les ennemis au bon moment, dans la première case libre de ennemis[].
void wave_update(WaveState *w, const Level *level, float dt,
                 const EnemyType *types, int nb_types, Enemy *ennemis, int nb_max);

// Lance tout de suite la vague suivante si on est en pause
void wave_skip_pause(WaveState *w);

#endif
