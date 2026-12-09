// Fichier qui contient tout l'affichage du jeu, les cartes, les tours, ennemis, etc..
#ifndef RENDER_H
#define RENDER_H

#include <SDL/SDL.h>
#include "engine.h"
// Défini la taille de la fenêtre
#define LARGEUR (MAP_WIDTH * TILE_SIZE)
#define HAUTEUR_CARTE (MAP_HEIGHT * TILE_SIZE)
#define HAUTEUR_HUD 80
#define HAUTEUR (HAUTEUR_CARTE + HAUTEUR_HUD)

#define BOUTON_Y (HAUTEUR_CARTE + 22)
#define BOUTON_H 18
#define BOUTON_L 160

void render_partie(SDL_Surface *ecran, const Partie *p, int afficher_chemin);  //  fonction qui dessine toute la partie.

#endif 