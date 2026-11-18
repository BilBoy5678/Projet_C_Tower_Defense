#define SDL_MAIN_HANDLED
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "map.h"
#include "tower/tower.h"
#include "tower/behavior.h"
#include "tower/projectile.h"

#define LARGEUR 800
#define HAUTEUR 600
#define MAX_TOURELLES 50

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

    Tower tourelles[MAX_TOURELLES];
    int nb_tourelles = 0;

    Projectile projectiles[MAX_PROJECTILES] = {0};

    // --- ENNEMI DE TEST POUR VOIR LES TIRS ---
    int nb_ennemis = 1;
    Enemy ennemis[1];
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

                if (map_can_build(&ma_carte, gx, gy) && nb_tourelles < MAX_TOURELLES) {
                    map_place_turret(&ma_carte, gx, gy);
                    tower_init(&tourelles[nb_tourelles], gx, gy, behavior_target);
                    nb_tourelles++;
                }
            }
        }

        // Mises à jour des tours et des projectiles avec notre ennemi test
        for (int i = 0; i < nb_tourelles; i++) {
            tower_update(&tourelles[i], ennemis, nb_ennemis, projectiles, MAX_PROJECTILES, dt);
        }

        projectile_update(projectiles, MAX_PROJECTILES, dt);

        // Affichage
        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));
        map_render(&ma_carte, ecran);

        // Dessiner l'ennemi test (en rouge vif)
        if (ennemis[0].vivant) {
            int ex = (int)(ennemis[0].x * TILE_SIZE + TILE_SIZE / 2);
            int ey = (int)(ennemis[0].y * TILE_SIZE + TILE_SIZE / 2);
            filledCircleRGBA(ecran, ex, ey, 12, 220, 50, 50, 255);
        }

        // Dessiner les projectiles (en jaune)
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (projectiles[i].actif) {
                int px = (int)(projectiles[i].x * TILE_SIZE + TILE_SIZE / 2);
                int py = (int)(projectiles[i].y * TILE_SIZE + TILE_SIZE / 2);
                filledCircleRGBA(ecran, px, py, 5, 255, 220, 0, 255);
            }
        }

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}