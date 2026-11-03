#define SDL_MAIN_HANDLED
#include <math.h>
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>

#define LARGEUR 800
#define HAUTEUR 600
#define MAX_PROJECTILES 100

typedef struct {
    float x, y;
    float vx, vy;
    int actif;
} Projectile;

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
    SDL_WM_SetCaption("Test de tir", NULL);

    float tour_x = LARGEUR / 2;
    float tour_y = HAUTEUR / 2;
    float cadence = 2.0f;        /* tirs par seconde */
    float vitesse = 300.0f;      /* pixels par seconde */
    float recharge = 0.0f;

    int souris_x = LARGEUR;
    int souris_y = HAUTEUR / 2;

    Projectile projectiles[MAX_PROJECTILES] = {0};

    Uint32 avant = SDL_GetTicks();
    int actif = 1;
    SDL_Event event;

    while (actif) {
        /* Temps écoulé depuis la dernière image, en secondes */
        Uint32 maintenant = SDL_GetTicks();
        float dt = (maintenant - avant) / 1000.0f;
        avant = maintenant;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                actif = 0;
            if (event.type == SDL_MOUSEMOTION) {
                souris_x = event.motion.x;
                souris_y = event.motion.y;
            }
        }

        /* La tour tire vers la souris quand elle est rechargée */
        recharge -= dt;
        if (recharge <= 0) {
            float dx = souris_x - tour_x;
            float dy = souris_y - tour_y;
            float distance = sqrtf(dx * dx + dy * dy);

            if (distance > 0) {
                for (int i = 0; i < MAX_PROJECTILES; i++) {
                    if (!projectiles[i].actif) {
                        projectiles[i].x = tour_x;
                        projectiles[i].y = tour_y;
                        projectiles[i].vx = dx / distance * vitesse;
                        projectiles[i].vy = dy / distance * vitesse;
                        projectiles[i].actif = 1;
                        break;
                    }
                }
            }
            recharge = 1.0f / cadence;
        }

        /* Les projectiles avancent et disparaissent hors de l'écran */
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (!projectiles[i].actif)
                continue;
            projectiles[i].x += projectiles[i].vx * dt;
            projectiles[i].y += projectiles[i].vy * dt;
            if (projectiles[i].x < 0 || projectiles[i].x > LARGEUR ||
                projectiles[i].y < 0 || projectiles[i].y > HAUTEUR)
                projectiles[i].actif = 0;
        }

        /* Affichage */
        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));
        boxRGBA(ecran, tour_x - 15, tour_y - 15, tour_x + 15, tour_y + 15, 70, 130, 200, 255);
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (projectiles[i].actif)
                filledCircleRGBA(ecran, projectiles[i].x, projectiles[i].y, 4, 255, 200, 50, 255);
        }
        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}