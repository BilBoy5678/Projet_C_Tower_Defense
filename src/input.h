// Ce fichier contient les actions du joueur
#ifndef INPUT_H
#define INPUT_H

#include "engine.h"

void input_clic_carte(Partie *p, int gx, int gy); // clique sur une case pour poser une tour ou la séléctionner
void input_ameliorer(Partie *p); // touche U pour améliorer la tour
void input_vendre(Partie *p); // touche V pour vendre la tour
void input_equiper_orbe(Partie *p); // touche E pour équiper une tour d'un orbe 
void input_changer_orbe(Partie *p); // touche O pour changer d'orbe 

#endif 