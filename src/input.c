// Ce fichier contient les fonctions utilisées lorsque le joueur clique ou appuie sur une touche

#include "input.h"

void input_clic_carte(Partie *p, int gx, int gy){ // Sert à poser une tour sur une case ou a en sélectionner une. 
    if (p->jeu.etat != ETAT_EN_COURS) return;
    if (gx < 0 || gx >= MAP_WIDTH || gy < 0 || gy >= MAP_HEIGHT) return;

    if (tower_find(p->tours, p->nb_tours, gx, gy) >= 0){
        p->sel_x = gx;
        p->sel_y = gy;
        return;
    }
    p->sel_x = -1;
    p->sel_y = -1;

    const TowerType *type = &p->types_tours[p->type_choisi];

    if (p->nb_tours >= MAX_TOURS){
        partie_message(p, "Trop de tours sur la carte");
        return;
    }
    if (p->jeu.argt < type->cout){
        partie_message(p, "Pas assez d'argent");
        return;
    }

    int resultat = map_try_place(&p->niveau.carte, gx, gy, p->ennemis, MAX_ENNEMIS, p->dist); //  Poser la tour avant de payer 
    if (resultat == PLACE_BLOQUE){
        partie_message(p, "Refuse : le chemin serait bloque");
        return;
    }
    if (resultat == PLACE_INVALIDE){
        partie_message(p, "Case non constructible");
        return;
    }

    game_payer(&p->jeu, type->cout);
    tower_init(&p->tours[p->nb_tours], gx, gy, type);
    p->nb_tours++;
}

static int tour_selectionnee(const Partie *p){
    return tower_find(p->tours, p->nb_tours, p->sel_x, p->sel_y);
}
// Fonction qui permet d'améliorer la tour en appuyant sur U
void input_ameliorer(Partie *p){
    int i = tour_selectionnee(p);
    if (i < 0){
        partie_message(p, "Selectionnez d'abord une tour");
        return;
    }
    int cout = tower_upgrade_cost(&p->tours[i]);
    if (cout < 0){
        partie_message(p, "Tour deja au niveau maximum");
        return;
    }
    if (!game_payer(&p->jeu, cout)){
        partie_message(p, "Pas assez d'argent");
        return;
    }
    tower_upgrade(&p->tours[i]);
}
// fonction qui permet de vendre sa tour et de récupérer l'argent et les orbes
void input_vendre(Partie *p){
    int i = tour_selectionnee(p);
    if (i < 0){
        partie_message(p, "Selectionnez d'abord une tour");
        return;
    }
    Tower *t = &p->tours[i];

    if (t->orbe.type != ORB_AUCUNE) p->orbes[t->orbe.type] += t->orbe.niveau;

    game_gagner_argent(&p->jeu, tower_sell_value(t));
    map_remove_turret(&p->niveau.carte, t->x, t->y);
    path_compute(&p->niveau.carte, p->dist);
    tower_remove(p->tours, &p->nb_tours, i);

    p->sel_x = -1;
    p->sel_y = -1;
}
// Fonction qui permet d'équiper une orbe à une tour.
void input_equiper_orbe(Partie *p){
    int i = tour_selectionnee(p);
    if (i < 0){
        partie_message(p, "Selectionnez d'abord une tour");
        return;
    }
    if (p->orbes[p->orbe_choisie] <= 0){
        partie_message(p, "Vous n'avez pas cette orbe");
        return;
    }
    OrbType ancienne;
    if (!orb_equip(&p->tours[i].orbe, p->orbe_choisie, &ancienne)){
        partie_message(p, "Orbe deja au niveau maximum");
        return;
    }
    p->orbes[p->orbe_choisie]--;
    if (ancienne != ORB_AUCUNE) p->orbes[ancienne]++;
}
// Fonction qui permet de changer d'orbe
void input_changer_orbe(Partie *p){
    p->orbe_choisie = p->orbe_choisie + 1;
    if (p->orbe_choisie >= NB_TYPES_ORBE) p->orbe_choisie = ORB_PUISSANCE;
}