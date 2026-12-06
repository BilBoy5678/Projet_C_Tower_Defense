#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "map.h"
#include "game.h"
#include "tower/tower.h"
#include "tower/behavior.h"
#include "tower/projectile.h"
#include "tower/tower_loader.h"

#define LARGEUR 800
#define HAUTEUR 600
#define MAX_TOURELLES 50
#define PRIX_TOUR 50
#define RECOMPENSE_ENNEMI 25
#define MAX_TYPES 10

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return 1;

    SDL_Surface *ecran = SDL_SetVideoMode(LARGEUR, HAUTEUR, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        SDL_Quit();
        return 1;
    }
    SDL_WM_SetCaption("Tower Defense - Test Tirs", NULL);

    Map ma_carte;
    map_init(&ma_carte);

    Game jeu;
    game_init(&jeu, 100, 10);   // 100 d'argent, 10 vies

    TowerType types[MAX_TYPES];
    int nb_types = tower_types_load_all(types, MAX_TYPES, "data/towers");
    if (nb_types == 0) {
        printf("Aucune tour chargee : verifier le dossier data/towers\n");
        SDL_Quit();
        return 1;
    }
    int choix = 0;   // type de tour sélectionné

    Tower tourelles[MAX_TOURELLES];
    int nb_tourelles = 0;

    Projectile projectiles[MAX_PROJECTILES] = {0};

    // --- ENNEMI DE TEST POUR VOIR LES TIRS ---
    int nb_ennemis = 1;
    Enemy ennemis[1];
    int etait_vivant[1];
    ennemis[0].x = 2.0f;  // Position sur le chemin en S
    ennemis[0].y = 2.0f;
    ennemis[0].pv = 100;
    ennemis[0].vivant = 1;

    Uint32 avant = SDL_GetTicks();
    int actif = 1;
    SDL_Event event;

    while (actif) {
        Uint32 maintenant = SDL_GetTicks();
        float dt = (maintenant - avant) / 1000.0f;
        avant = maintenant;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                actif = 0;
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int gx, gy;
                map_pixel_to_grid(event.button.x, event.button.y, &gx, &gy);

                // On vérifie la case et la place libre AVANT de payer
                if (map_can_build(&ma_carte, gx, gy) && nb_tourelles < MAX_TOURELLES
                    && game_payer(&jeu, types[choix].cout)) {
                    map_place_turret(&ma_carte, gx, gy);
                    tower_init(&tourelles[nb_tourelles], gx, gy, &types[choix]);
                    nb_tourelles++;
                }
            }
        }

        // On retient quels ennemis étaient vivants avant les attaques
        for (int i = 0; i < nb_ennemis; i++)
            etait_vivant[i] = ennemis[i].vivant;

        // Mises à jour des tours et des projectiles (seulement si la partie est en cours)
        if (jeu.etat == ETAT_EN_COURS) {
            for (int i = 0; i < nb_tourelles; i++) {
                tower_update(&tourelles[i], ennemis, nb_ennemis, projectiles, MAX_PROJECTILES, dt);
            }
            projectile_update(projectiles, MAX_PROJECTILES, dt);
        }

        // Récompense pour chaque ennemi tué pendant cette image
        int encore_vivants = 0;
        for (int i = 0; i < nb_ennemis; i++) {
            if (etait_vivant[i] && !ennemis[i].vivant && ennemis[i].pv <= 0)
                game_gagner_argent(&jeu, RECOMPENSE_ENNEMI);
            if (ennemis[i].vivant)
                encore_vivants++;
        }

        // Pour ce test : victoire quand il ne reste plus aucun ennemi
        // (dans le vrai jeu : quand toutes les vagues sont terminées)
        if (encore_vivants == 0)
            game_victoire(&jeu);

        // Affichage
        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));
        map_render(&ma_carte, ecran);

        // Dessiner l'ennemi test (en rouge vif)
        for (int i = 0; i < nb_ennemis; i++) {
            if (ennemis[i].vivant) {
                int ex = (int)(ennemis[i].x * TILE_SIZE + TILE_SIZE / 2);
                int ey = (int)(ennemis[i].y * TILE_SIZE + TILE_SIZE / 2);
                filledCircleRGBA(ecran, ex, ey, 12, 220, 50, 50, 255);
            }
        }

        // Dessiner les projectiles (en jaune)
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (projectiles[i].actif) {
                int px = (int)(projectiles[i].x * TILE_SIZE + TILE_SIZE / 2);
                int py = (int)(projectiles[i].y * TILE_SIZE + TILE_SIZE / 2);
                filledCircleRGBA(ecran, px, py, 5, 255, 220, 0, 255);
            }
        }

        // Interface : argent, vies, prix d'une tour
        char texte[64];
        sprintf(texte, "Argent : %d   Vies : %d   Tour : %d", jeu.argt, jeu.vies, PRIX_TOUR);
        stringRGBA(ecran, 10, 10, texte, 255, 255, 255, 255);

        if (jeu.etat == ETAT_VICTOIRE)
            stringRGBA(ecran, LARGEUR / 2 - 32, HAUTEUR / 2, "VICTOIRE", 80, 220, 80, 255);
        else if (jeu.etat == ETAT_DEFAITE)
            stringRGBA(ecran, LARGEUR / 2 - 28, HAUTEUR / 2, "DEFAITE", 220, 80, 80, 255);

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}