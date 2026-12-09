// Cette page c'est le moteur du jeu, elle comporte les fonctions qui font avancer le jeu et la structure d'une partie.
#ifndef ENGINE_H   
#define ENGINE_H 
// Pour déclarer les types utilisés dans la structure. 
#include "game.h" // argent, vies etc...
#include "level.h" // niveau t vague d'ennemi
#include "map.h" 
#include "map/enemy.h"
#include "tower/tower.h"
#include "tower/projectile.h"
// Taille max des tableaux
#define MAX_ENNEMIS 100
#define MAX_TOURS 50 
#define MAX_TYPES 10

typedef struct { // contient tout ce qu'on garde en èmoire pendant une partie 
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

int partie_demarrer(Partie *p, int numero); // Pour charger un nouveau niveau
void partie_mettre_a_jour(Partie *p, float dt); // Fait avancer le jeu d'une image
void partie_message(Partie *p, const char *texte); // Ca permet d'afficher temporairement un message d'information pour le joueur

#endif
