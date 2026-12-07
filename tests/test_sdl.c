// Test visuel des tours : des ennemis traversent l'écran de gauche à droite,
// les tours chargées depuis data/towers les attaquent avec les vrais modules.
// Touches 1, 2, 3... : choisir le type de tour, clic gauche : poser une tour.
// À lancer depuis la racine du projet (pour trouver data/towers et data/enemies).

#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "tower/behavior.h"
#include "tower/tower_loader.h"
#include "map/enemy_loader.h"

#define LARGEUR 800
#define HAUTEUR 600
#define TAILLE_CASE 40
#define COLONNES (LARGEUR / TAILLE_CASE)
#define MAX_TOURS 50
#define MAX_TYPES 10
#define MAX_ENNEMIS 50
#define DELAI_APPARITION 1.0f  // secondes entre deux ennemis

// Convertit une position en cases en pixels (centre de la case)
static int px(float c) {
    return (int)(c * TAILLE_CASE + TAILLE_CASE / 2);
}

// Crée un ennemi du type donné à gauche de l'écran, dans la première case libre
static void spawn_ennemi(Enemy *ennemis, int nb_max, float y, const EnemyType *type) {
    for (int i = 0; i < nb_max; i++) {
        if (!ennemis[i].vivant) {
            enemy_init(&ennemis[i], 0.0f, y, type);
            return;
        }
    }
}

// Couleur d'une tour selon son comportement
static void couleur_tour(const Tower *t, Uint8 *r, Uint8 *g, Uint8 *b) {
    if (t->behavior == behavior_area)      { *r = 255; *g = 140; *b = 0; }    // orange
    else if (t->behavior == behavior_slow) { *r = 120; *g = 220; *b = 255; }  // bleu clair
    else                                   { *r = 70;  *g = 130; *b = 200; }  // bleu
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    TowerType types[MAX_TYPES];
    int nb_types = tower_types_load_all(types, MAX_TYPES, "data/towers");
    if (nb_types == 0) {
        printf("Aucune tour chargee : lancer le test depuis la racine du projet\n");
        return 1;
    }

    EnemyType types_ennemis[MAX_TYPES];
    int nb_types_ennemis = enemy_types_load_all(types_ennemis, MAX_TYPES, "data/enemies");
    if (nb_types_ennemis == 0) {
        printf("Aucun ennemi charge : verifier le dossier data/enemies\n");
        return 1;
    }
    srand((unsigned)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return 1;
    SDL_Surface *ecran = SDL_SetVideoMode(LARGEUR, HAUTEUR, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        SDL_Quit();
        return 1;
    }
    SDL_WM_SetCaption("Test des tours", NULL);

    Tower tours[MAX_TOURS];
    float flash[MAX_TOURS] = {0};   // durée d'affichage de l'onde de choc
    int nb_tours = 0;
    Enemy ennemis[MAX_ENNEMIS] = {0};
    int etait_vivant[MAX_ENNEMIS] = {0};
    Projectile projectiles[MAX_PROJECTILES] = {0};

    int choix = 0;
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

        // Événements
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                actif = 0;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    actif = 0;
                int touche = event.key.keysym.sym - SDLK_1;   // touche 1 -> 0, touche 2 -> 1...
                if (touche >= 0 && touche < nb_types)
                    choix = touche;
            }
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT
                && nb_tours < MAX_TOURS) {
                int cx = event.button.x / TAILLE_CASE;
                int cy = event.button.y / TAILLE_CASE;
                if (tower_find(tours, nb_tours, cx, cy) == -1)   // case libre seulement
                    tower_init(&tours[nb_tours++], cx, cy, &types[choix]);
            }
        }

        // Apparition des ennemis, sur les lignes 6, 7 et 8 à tour de rôle
        avant_apparition -= dt;
        if (avant_apparition <= 0) {
            int t = rand() % nb_types_ennemis;   // un type d'ennemi au hasard
            spawn_ennemi(ennemis, MAX_ENNEMIS, 6.0f + ligne, &types_ennemis[t]);
            ligne = (ligne + 1) % 3;
            avant_apparition = DELAI_APPARITION;
        }

        // Déplacement des ennemis en ligne droite, plus lent s'ils sont ralentis
        for (int i = 0; i < MAX_ENNEMIS; i++) {
            etait_vivant[i] = ennemis[i].vivant;
            if (!ennemis[i].vivant)
                continue;

            float vitesse = ennemis[i].vitesse;
            if (ennemis[i].ralenti > 0) {
                vitesse *= FACTEUR_RALENTI;
                ennemis[i].ralenti -= dt;
            }
            ennemis[i].x += vitesse * dt;

            if (ennemis[i].x > COLONNES - 1) {
                ennemis[i].vivant = 0;
                echappes++;
            }
        }

        // Les tours attaquent (on repère quand une tour de zone ou de glace vient d'agir)
        for (int i = 0; i < nb_tours; i++) {
            float recharge_avant = tours[i].recharge;
            tower_update(&tours[i], ennemis, MAX_ENNEMIS, projectiles, MAX_PROJECTILES, dt);
            if (tours[i].recharge > recharge_avant && tours[i].behavior != behavior_target)
                flash[i] = 0.15f;
            if (flash[i] > 0)
                flash[i] -= dt;
        }

        // Les projectiles avancent et touchent
        projectile_update(projectiles, MAX_PROJECTILES, dt);

        // Compte des ennemis tués pendant cette image
        for (int i = 0; i < MAX_ENNEMIS; i++) {
            if (etait_vivant[i] && !ennemis[i].vivant && ennemis[i].pv <= 0)
                tues++;
        }

        // Affichage
        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));

        for (int x = 0; x <= LARGEUR; x += TAILLE_CASE)
            vlineRGBA(ecran, x, 0, HAUTEUR, 50, 50, 50, 255);
        for (int y = 0; y <= HAUTEUR; y += TAILLE_CASE)
            hlineRGBA(ecran, 0, LARGEUR, y, 50, 50, 50, 255);

        for (int i = 0; i < nb_tours; i++) {
            int x = px(tours[i].x);
            int y = px(tours[i].y);
            int portee = (int)(tours[i].portee * TAILLE_CASE);
            Uint8 r, g, b;
            couleur_tour(&tours[i], &r, &g, &b);

            circleRGBA(ecran, x, y, portee, 255, 255, 255, 40);
            if (flash[i] > 0)
                filledCircleRGBA(ecran, x, y, portee, r, g, b, 70);
            boxRGBA(ecran, x - 15, y - 15, x + 15, y + 15, r, g, b, 255);
        }

        for (int i = 0; i < MAX_ENNEMIS; i++) {
            if (!ennemis[i].vivant)
                continue;
            int x = px(ennemis[i].x);
            int y = px(ennemis[i].y);
            const EnemyType *type = ennemis[i].type;
            filledCircleRGBA(ecran, x, y, 10, type->r, type->g, type->b, 255);   // couleur du type
            if (ennemis[i].ralenti > 0)
                circleRGBA(ecran, x, y, 12, 120, 220, 255, 255);   // contour bleu = ralenti
            if (ennemis[i].bouclier > 0)
                circleRGBA(ecran, x, y, 14, 255, 255, 255, 255);   // contour blanc = bouclier actif
            // barre de vie, proportionnelle aux PV de départ
            int largeur_vie = 20 * ennemis[i].pv / ennemis[i].pv_max;
            boxRGBA(ecran, x - 10, y - 17, x + 10, y - 14, 60, 0, 0, 255);
            boxRGBA(ecran, x - 10, y - 17, x - 10 + largeur_vie, y - 14, 50, 200, 50, 255);
        }

        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (projectiles[i].actif)
                filledCircleRGBA(ecran, px(projectiles[i].x), px(projectiles[i].y), 4, 255, 220, 50, 255);
        }

        char texte[128];
        sprintf(texte, "Tues : %d   Echappes : %d   Tour choisie : %s",
                tues, echappes, types[choix].nom);
        stringRGBA(ecran, 10, 10, texte, 255, 255, 255, 255);
        for (int i = 0; i < nb_types; i++) {
            sprintf(texte, "[%d] %s", i + 1, types[i].nom);
            stringRGBA(ecran, 10 + i * 180, HAUTEUR - 20, texte, 255, 255, 255, 255);
        }

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}