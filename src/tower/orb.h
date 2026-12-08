#ifndef ORB_H
#define ORB_H

#include "map/enemy.h"   // pour appliquer l'effet de l'orbe sur un ennemi

#define NIVEAU_MAX_ORBE 3          // une orbe peut monter jusqu'au niveau 3
#define TAUX_DROP_ORBE 10          // % de chance de gagner une orbe en tuant un ennemi
#define BONUS_PUISSANCE 0.25f       // +50 % de dégâts par niveau (orbe de Puissance)
#define BRISE_PAR_NIVEAU 1         // points de bouclier retirés par niveau (Brise-bouclier)
#define DUREE_BRULURE 2.0f         // secondes de brûlure après un coup

// ... l'enum, la structure Orb et les fonctions viendront ici
typedef enum {
    ORB_AUCUNE,            // 0 : pas d'orbe
    ORB_PUISSANCE,         // 1 : augmente les dégâts de la tour
    ORB_BRISE_BOUCLIER,    // 2 : augmente les dégâts contre les ennemis avec bouclier
    ORB_BRULURE,           // 3 : dégâts sur la durée
    NB_TYPES_ORBE          // 4 : toujours en dernier
} OrbType;

typedef struct {
    OrbType type;
    int niveau;   // 0 si aucune orbe, 1, 2 ou 3 sinon
} Orb;

// Met l'emplacement d'orbe à vide (appelé dans tower_init)
void orb_init(Orb *o);

// Équipe une orbe, si elle est du même type que l'orbe déjà équipée, niveau++
// type différent -> remplace l'orbe, et range l'ancienne dans *ancienne.
// Renvoie 1 si l'orbe a été équipée, 0 si elle est déjà au niveau maximum.
int orb_equip(Orb *o, OrbType type, OrbType *ancienne);

// Renvoie les dégâts modifiés par l'orbe (appelée au moment du tir)
int orb_modify_damage(const Orb *o, int degats);

// Applique l'effet de l'orbe sur l'ennemi touché (appelée à l'impact)
int orb_on_hit(const Orb *o, Enemy *e);

// Tirage du butin à la mort d'un ennemi (ici 10%) : renvoie un type d'orbe, ou ORB_AUCUNE
OrbType orb_random_drop(void);

// Nom de l'orbe, pour l'affichage
const char *orb_name(OrbType type);

#endif