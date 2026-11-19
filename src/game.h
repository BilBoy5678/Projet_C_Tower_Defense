#ifndef GAME_H
#define GAME_H

#define ETAT_EN_COURS 0
#define ETAT_VICTOIRE 1
#define ETAT_DEFAITE  2

typedef struct {
    int argt;
    int vies;
    int etat;
} Game;

void game_init(Game *g, int argt, int vies);
int game_payer(Game *g, int prix);
void game_gagner_argent(Game *g, int montant);
void game_perdre_vie(Game *g);
void game_victoire(Game *g);

#endif
