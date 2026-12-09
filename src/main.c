// Cette page main sert de point d'entrée au jeu, c'est là qu'on charge les données et qu'on ouvre la fenêtre et qu'on lance la boucle du jeu

#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL/SDL.h>
#include "engine.h"
#include "input.h"
#include "render.h"
#include "map/enemy_loader.h"
#include "tower/tower_loader.h"

#define DT_MAX 0.05f

int main(int argc, char *argv[]){
    int numero = 1;
    if (argc > 1 && atoi(argv[1]) > 0)
        numero = atoi(argv[1]);
           
    srand((unsigned)time(NULL));

    static Partie partie;

    partie.nb_types_tours = tower_types_load_all(partie.types_tours, MAX_TYPES, "data/towers");
    partie.nb_types_ennemis = enemy_types_load_all(partie.types_ennemis, MAX_TYPES, "data/enemies");
    if (partie.nb_types_tours == 0 || partie.nb_types_ennemis == 0){
        printf("Erreur : dossier data/ introuvable (lancer depuis la racine du projet)\n");
        return 1;
    }
    if (!partie_demarrer(&partie, numero)) return 1;
    
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    SDL_Surface *ecran = SDL_SetVideoMode(LARGEUR, HAUTEUR, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL){
        SDL_Quit();
        return 1;
    }
    SDL_WM_SetCaption("Tower Defense", NULL);

    int afficher_chemin = 1;
    int actif = 1;
    SDL_Event event;
    Uint32 avant = SDL_GetTicks();
// C'est la boucle du jeu
    while (actif){
        Uint32 maintenant = SDL_GetTicks();
        float dt = (maintenant - avant) / 1000.0f;
        avant = maintenant;
        if (dt > DT_MAX) dt = DT_MAX;
//Ce sont les actions du joueur
        while (SDL_PollEvent(&event)){
            if (event.type == SDL_QUIT){
                actif = 0;
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN){
                int x = event.button.x;
                int y = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT){
                    if (y < HAUTEUR_CARTE){
                        int gx, gy;
                        map_pixel_to_grid(x, y, &gx, &gy);
                        input_clic_carte(&partie, gx, gy);
                    }
                    else if (y >= BOUTON_Y && y <= BOUTON_Y + BOUTON_H){
                        int i = x / BOUTON_L;
                        if (i < partie.nb_types_tours) partie.type_choisi = i;
                    }
                }
                else if (event.button.button == SDL_BUTTON_RIGHT){
                    partie.sel_x = -1;
                    partie.sel_y = -1;
                }
            }
            else if (event.type == SDL_KEYDOWN){
                SDLKey touche = event.key.keysym.sym;
                int en_cours = (partie.jeu.etat == ETAT_EN_COURS);
// Pour séléctionner le type de tour en sélectionnant une touche
                if (touche >= SDLK_1 && touche <= SDLK_9 && (int)(touche - SDLK_1) < partie.nb_types_tours){
                    partie.type_choisi = touche - SDLK_1;
                }
                else switch (touche){
                    case SDLK_ESCAPE: actif = 0; break;
                    case SDLK_u: if (en_cours) input_ameliorer(&partie); break;
                    case SDLK_v: if (en_cours) input_vendre(&partie); break;
                    case SDLK_e: if (en_cours) input_equiper_orbe(&partie); break;
                    case SDLK_o: input_changer_orbe(&partie); break;
                    case SDLK_p: afficher_chemin = !afficher_chemin; break;
                    case SDLK_SPACE: if (en_cours) wave_skip_pause(&partie.vagues); break;
                    case SDLK_r: partie_demarrer(&partie, partie.numero_niveau); break;
                    case SDLK_n:// On passe au niveau suivant seulement en cas de victoire
                        if (partie.jeu.etat == ETAT_VICTOIRE && !partie_demarrer(&partie, partie.numero_niveau + 1))
                            partie_message(&partie, "Dernier niveau termine !");
                        break;
                    default: break;
                }
            }
        }
// Mise à jour de la partie
        partie_mettre_a_jour(&partie, dt);
        render_partie(ecran, &partie, afficher_chemin);
        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}