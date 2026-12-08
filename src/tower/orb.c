#include <stdlib.h>
#include "tower/orb.h"
#include "math.h"

void orb_init(Orb *o) {
    o->type = ORB_AUCUNE;
    o->niveau = 0;
}

int orb_equip(Orb *o, OrbType type, OrbType *ancienne) {
    *ancienne = ORB_AUCUNE; // Par défaut aucune orbe n'est équipé donc rien à redonner 

    if (type == ORB_AUCUNE){
        return 0; // Rien à équiper
    }

    if (o->type == type){                   //si on veut équipé une orbe à une tour qui possède la même : niveau +1
        if (o->niveau >= NIVEAU_MAX_ORBE){  
            return 0;                       //niveau 3 max, on garde l'orb
        }
        o->niveau++;
        return 1;
    }

    *ancienne = o->type; //si l'orbe est différente alors on la redonne au joueur et on équipe la nouvelle au niveau 1;
    o->type = type;
    o->niveau = 1;
    return 1;
}

int orb_modify_damage(const Orb *o, int degats) {
    // Bonus de dégâts selon le niveau de l'orbe (case 0 : pas d'orbe équipé)
    static const float bonus_puissance[NIVEAU_MAX_ORBE + 1] = { 0.0f, 0.25f, 0.5f, 1.0f }; // Bonus de DGT x1.25, x1.5 et x2

    if (o->type == ORB_PUISSANCE)
        return (int)(degats * (1.0f + bonus_puissance[o->niveau])); 
    return degats;   // les autres orbes ne changent pas les dégâts
}

int orb_on_hit(const Orb *o, Enemy *e) {
    // Dégâts de brûlure par seconde selon le niveau de l'orbe (case 0 = pas d'orbe)
    static const float dps_brulure[NIVEAU_MAX_ORBE + 1] = { 0.0f, 2.0f, 3.0f, 4.0f };

    if (e->vivant != 1)
        return 0;   // pas d'effet sur un ennemi déjà mort

    if (o->type == ORB_BRISE_BOUCLIER) {
        e->bouclier -= BRISE_PAR_NIVEAU * o->niveau;
        if (e->bouclier < 0)
            e->bouclier = 0;
    }
    else if (o->type == ORB_BRULURE) {
        e->brulure = DUREE_BRULURE;               // on relance la brûlure
        e->brulure_dps = dps_brulure[o->niveau];  // 2, 3 ou 4 PV par seconde
    }
    return 1;
}

OrbType orb_random_drop(void){
    if (rand() %100 >= TAUX_DROP_ORBE){ // nombre aléatoire entre 0 et 99, taux de drop à 10% ici, si le nombre est au dessus ou égal à 10 pas d'orbe 
        return ORB_AUCUNE;
    }

    return (OrbType)(1 + rand() % (NB_TYPES_ORBE - 1)); // un type au hasard entre 1 et NB_TYPES_ORBE - 1 (ORB_AUCUNE n'y est pas inclue)
}

const char *orb_name(OrbType type) {
    switch (type) {
        case ORB_PUISSANCE:      return "Puissance";
        case ORB_BRISE_BOUCLIER: return "Brise-bouclier";
        case ORB_BRULURE:        return "Brûlure";
        default:                 return "Aucune";
    }
}