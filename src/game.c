#include "game.h"

void game_init(Game *g, int argt, int vies){
    (*g).argt = argt;
    (*g).vies = vies;
    (*g).etat = ETAT_EN_COURS;
}

int game_payer(Game *g, int prix){
    if ((*g).etat != ETAT_EN_COURS){
        return 0;
    }
    if ((*g).argt < prix){
        return 0;
    }

    (*g).argt -= prix;
    return 1;
}

void game_gagner_argent(Game *g, int montant){
    if ((*g).etat == ETAT_EN_COURS){
        (*g).argt += montant;
    }
}

void game_perdre_vie(Game *g){
    if ((*g).etat != ETAT_EN_COURS){
        return;
    }

    (*g).vies--;
    if ((*g).vies <= 0){
        (*g).vies = 0;
        (*g).etat = ETAT_DEFAITE;
    }
}

void game_victoire(Game *g){
    if ((*g).etat == ETAT_EN_COURS){
        (*g).etat = ETAT_VICTOIRE;
    }
}