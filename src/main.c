#define SDL_MAIN_HANDLED
#include <SDL/SDL.h>
#include "map.h" // <--- 1. On l'ajoute ici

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

    // <--- 2. On initialise la carte une seule fois ici
    Map ma_carte;
    map_init(&ma_carte);

    int actif = 1;
    SDL_Event event;
    while (actif) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                actif = 0;
        }

        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));

        // <--- 3. On l'affiche à chaque tour de boucle ici, juste avant de flip
        map_render(&ma_carte, ecran);

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}