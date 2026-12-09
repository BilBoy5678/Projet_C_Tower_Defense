#ifndef ENGINE_H
#define ENGINE_H 

#include "game.h"
#include "level.h"
#include "map.h"
#include "map/enemy.h"
#include "tower/tower.h"
#include "tower/projectile.h"

#define MAX_ENNEMIS 100
#define MAX_TOURS 50 
#define MAX_TYPES 10

typedef struct {
    int nb_tours;
    DistField dist;
    Game jeu;
    Level niveau;
    WaveState vagues;
    Enemy ennemis[MAX_ENNEMIS];
    Tower tours[MAX_TOURS];
    Projectile projectiles[MAX_PROJECTILES];
    int numero_niveau;
    int sel_x;
    int sel_y;
    int orbes[NB_TYPES_ORBE];
    OrbType orbe_choisie;
    char message[128];
    float message_duree;
      EnemyType types_ennemis[MAX_TYPES];
    int nb_types_ennemis;
    TowerType types_tours[MAX_TYPES];
    int nb_types_tours;
    int type_choisi;
} Partie;

int partie_demarrer(Partie *p, int numero);
void partie_mettre_a_jour(Partie *p, float dt);
void partie_message(Partie *p, const char *texte);

#endif
