#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "tower/behavior.h"

#define LARGEUR 800
#define HAUTEUR 600
#define TAILLE_CASE 40
#define COLONNES (LARGEUR / TAILLE_CASE)
#define MAX_TOURS 50
#define MAX_ENNEMIS 50
#define PV_ENNEMI 30
#define VITESSE_ENNEMI 1.5f    /* cases par seconde */
#define DELAI_APPARITION 1.0f  /* secondes entre deux ennemis */

/* Convertit une position en cases en pixels (centre de la case) */
static int px(float c) {
    return (int)(c * TAILLE_CASE + TAILLE_CASE / 2);
}

/* Crée un ennemi à gauche de l'écran, dans la première case libre */
static void spawn_ennemi(Enemy *ennemis, int nb_max, float y) {
    for (int i = 0; i < nb_max; i++) {
        if (!ennemis[i].vivant) {
            ennemis[i].x = 0.0f;
            ennemis[i].y = y;
            ennemis[i].pv = PV_ENNEMI;
            ennemis[i].vivant = 1;
            return;
        }
    }
}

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
    SDL_WM_SetCaption("Test des tours", NULL);

    Tower tours[MAX_TOURS];
    float flash[MAX_TOURS] = {0};   /* durée d'affichage de l'onde de choc */
    int nb_tours = 0;
    Enemy ennemis[MAX_ENNEMIS] = {0};
    int etait_vivant[MAX_ENNEMIS] = {0};
    Projectile projectiles[MAX_PROJECTILES] = {0};

    /* Deux tours de départ : une ciblée et une de zone */
    tower_init(&tours[nb_tours++], 5, 5, behavior_target);
    tower_init(&tours[nb_tours++], 11, 9, behavior_area);

    TowerBehavior type_choisi = behavior_target;
    float avant_apparition = 0.0f;
    int ligne = 0;
    int tues = 0, echappes = 0;

    Uint32 avant = SDL_GetTicks();
    int actif = 1;
    SDL_Event event;

    while (actif) {
        Uint32 maintenant = SDL_GetTicks();
        float dt = (maintenant - avant) / 1000.0f;
        avant = maintenant;

        /* Événements */
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                actif = 0;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) actif = 0;
                if (event.key.keysym.sym == SDLK_1) type_choisi = behavior_target;
                if (event.key.keysym.sym == SDLK_2) type_choisi = behavior_area;
            }
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT
                && nb_tours < MAX_TOURS) {
                int cx = event.button.x / TAILLE_CASE;
                int cy = event.button.y / TAILLE_CASE;
                tower_init(&tours[nb_tours++], cx, cy, type_choisi);
            }
        }

        /* Apparition des ennemis, sur les lignes 6, 7 et 8 à tour de rôle */
        avant_apparition -= dt;
        if (avant_apparition <= 0) {
            spawn_ennemi(ennemis, MAX_ENNEMIS, 6.0f + ligne);
            ligne = (ligne + 1) % 3;
            avant_apparition = DELAI_APPARITION;
        }

        /* Déplacement des ennemis en ligne droite (en attendant le module de Youssouf) */
        for (int i = 0; i < MAX_ENNEMIS; i++) {
            etait_vivant[i] = ennemis[i].vivant;
            if (!ennemis[i].vivant)
                continue;
            ennemis[i].x += VITESSE_ENNEMI * dt;
            if (ennemis[i].x > COLONNES - 1) {
                ennemis[i].vivant = 0;
                echappes++;
            }
        }

        /* Les tours attaquent (on repère quand une tour vient de tirer) */
        for (int i = 0; i < nb_tours; i++) {
            float recharge_avant = tours[i].recharge;
            tower_update(&tours[i], ennemis, MAX_ENNEMIS, projectiles, MAX_PROJECTILES, dt);
            if (tours[i].recharge > recharge_avant && tours[i].behavior == behavior_area)
                flash[i] = 0.15f;
            if (flash[i] > 0)
                flash[i] -= dt;
        }

        /* Les projectiles avancent et touchent */
        projectile_update(projectiles, MAX_PROJECTILES, dt);

        /* Compte des ennemis tués pendant cette image */
        for (int i = 0; i < MAX_ENNEMIS; i++) {
            if (etait_vivant[i] && !ennemis[i].vivant && ennemis[i].pv <= 0)
                tues++;
        }

        /* Affichage */
        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));

        for (int x = 0; x <= LARGEUR; x += TAILLE_CASE)
            vlineRGBA(ecran, x, 0, HAUTEUR, 50, 50, 50, 255);
        for (int y = 0; y <= HAUTEUR; y += TAILLE_CASE)
            hlineRGBA(ecran, 0, LARGEUR, y, 50, 50, 50, 255);

        for (int i = 0; i < nb_tours; i++) {
            int x = px(tours[i].x);
            int y = px(tours[i].y);
            int portee = (int)(tours[i].portee * TAILLE_CASE);
            int zone = tours[i].behavior == behavior_area;

            circleRGBA(ecran, x, y, portee, 255, 255, 255, 40);
            if (zone && flash[i] > 0)
                filledCircleRGBA(ecran, x, y, portee, 255, 140, 0, 80);
            if (zone)
                boxRGBA(ecran, x - 15, y - 15, x + 15, y + 15, 255, 140, 0, 255);
            else
                boxRGBA(ecran, x - 15, y - 15, x + 15, y + 15, 70, 130, 200, 255);
        }

        for (int i = 0; i < MAX_ENNEMIS; i++) {
            if (!ennemis[i].vivant)
                continue;
            int x = px(ennemis[i].x);
            int y = px(ennemis[i].y);
            filledCircleRGBA(ecran, x, y, 10, 200, 50, 50, 255);
            /* barre de vie */
            int largeur_vie = 20 * ennemis[i].pv / PV_ENNEMI;
            boxRGBA(ecran, x - 10, y - 17, x + 10, y - 14, 60, 0, 0, 255);
            boxRGBA(ecran, x - 10, y - 17, x - 10 + largeur_vie, y - 14, 50, 200, 50, 255);
        }

        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (projectiles[i].actif)
                filledCircleRGBA(ecran, px(projectiles[i].x), px(projectiles[i].y), 4, 255, 220, 50, 255);
        }

        char texte[128];
        sprintf(texte, "Tues : %d   Echappes : %d", tues, echappes);
        stringRGBA(ecran, 10, 10, texte, 255, 255, 255, 255);
        sprintf(texte, "[1] tour ciblee  [2] tour de zone  - choix : %s  - clic : poser",
                type_choisi == behavior_area ? "zone" : "ciblee");
        stringRGBA(ecran, 10, HAUTEUR - 20, texte, 255, 255, 255, 255);

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}