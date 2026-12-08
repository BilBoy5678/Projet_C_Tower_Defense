#ifndef TOWER_H
#define TOWER_H

#include "map/enemy.h"
#include "tower/projectile.h"
#include "tower/orb.h"

typedef struct Tower Tower;

typedef int (*TowerBehavior)(Tower *t, Enemy *ennemis, int nb_ennemis,
                             Projectile *projectiles, int nb_projectiles);

typedef struct {  // Pour les tours en fichier txt
    char nom[32];
    int cout;
    float portee;
    int degats;
    float cadence;
    int cout_amelioration;   // prix pour passer du niveau 1 au niveau 2, il est fixe pour chaque tour
    TowerBehavior behavior;
    float aura;              // bonus de dégâts par niveau donné aux tours voisines (0.3 = +30 %), 0 si ce n'est pas un amplificateur
} TowerType;

struct Tower {
    int x, y;        // case sur la grille
    float portee;    // en cases
    int degats;
    float cadence;   // tirs par seconde
    float recharge;  // secondes avant le prochain tir
    int niveau;      // niveau de la tour. 1, 2 ou 3
    int investi;     // argent total dépensé pour cette tour (achat + améliorations) pour le prix de vente
    float bonus;  // bonus reçu d'un amplificateur voisin, recalculé à chaque image
    Orb orbe;   // orbe équipée
    TowerBehavior behavior;
    const TowerType *type;   // pour retrouver le nom, le coût etc
};

void tower_init(Tower *t, int x, int y, const TowerType *type);

void tower_update(Tower *t, Enemy *ennemis, int nb_ennemis,
                  Projectile *projectiles, int nb_projectiles, float dt);

#define NIVEAU_MAX 3

// Prix pour passer au niveau suivant, ou -1 si la tour est déjà au maximum
int tower_upgrade_cost(const Tower *t);

// Monte le niveau de la tour
void tower_upgrade(Tower *t);

// Argent rendu au joueur si on vend la tour
int tower_sell_value(const Tower *t);

// Renvoie l'indice de la tour posée sur la case (x, y), ou -1 s'il n'y en a pas
int tower_find(const Tower *tours, int nb_tours, int x, int y);

// Retire la tour d'indice i du tableau
void tower_remove(Tower *tours, int *nb_tours, int i);

// Dégâts réels de la tour : dégâts de base + bonus de l'orbe + bonus d'un amplificateur
int tower_damage(const Tower *t);

// Recalcule le bonus de chaque tour selon les amplificateurs proches (à appeler à chaque image)
void tower_apply_auras(Tower *tours, int nb_tours);

#endif