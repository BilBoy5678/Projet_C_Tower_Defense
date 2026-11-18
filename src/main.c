#define SDL_MAIN_HANDLED
#include <SDL/SDL.h>
#include "map.h"
#include "tower/tower.h"
#include "tower/behavior.h"
#include "tower/projectile.h"

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return 1;

    SDL_Surface *ecran = SDL_SetVideoMode(800, 600, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        SDL_Quit();
        return 1;
    }
    SDL_WM_SetCaption("Tower Defense", NULL);

    Map ma_carte;
    map_init(&ma_carte);

    int actif = 1;
    SDL_Event event;
    while (actif) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                actif = 0;
            } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int gx, gy;
                map_pixel_to_grid(event.button.x, event.button.y, &gx, &gy);
                map_place_turret(&ma_carte, gx, gy);
            }
        }

        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));
        map_render(&ma_carte, ecran);

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}