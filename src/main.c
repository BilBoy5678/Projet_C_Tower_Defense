// Boucle de jeu : relie la carte et les vagues (map.c, pathfinding.c, level.c)
// aux ennemis, tours, projectiles et orbes de Billy.
//
// Commandes :
//   clic gauche sur une case libre : poser la tour choisie (boutons du bas ou touches 1-9)
//   clic gauche sur une tour       : la sélectionner
//   U ameliorer, V vendre, O choisir une orbe, E equiper l'orbe sur la tour sélectionnée
//   clic droit : désélectionner   P : afficher le chemin   Espace : lancer la vague suivante
//   R : recommencer le niveau     N : niveau suivant (après une victoire)   Echap : quitter

#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "map.h"
#include "game.h"
#include "level.h"
#include "map/enemy.h"
#include "map/enemy_loader.h"
#include "tower/tower.h"
#include "tower/behavior.h"
#include "tower/projectile.h"
#include "tower/orb.h"
#include "tower/tower_loader.h"

#define LARGEUR       (MAP_WIDTH * TILE_SIZE)
#define HAUTEUR_CARTE (MAP_HEIGHT * TILE_SIZE)
#define HAUTEUR_HUD   80
#define HAUTEUR       (HAUTEUR_CARTE + HAUTEUR_HUD)

#define MAX_TOURELLES 50
#define MAX_TYPES     10
#define MAX_ENNEMIS   100
#define DT_MAX        0.05f   // évite les grands sauts si la fenêtre est bloquée un moment

typedef struct {
    Level niveau;
    Game jeu;
    WaveState vagues;
    DistField dist;                    // distances jusqu'à la sortie (champ partagé par les ennemis)

    Tower tourelles[MAX_TOURELLES];
    float flash[MAX_TOURELLES];        // durée d'affichage de l'onde d'une tour de zone ou de glace
    int nb_tourelles;

    Enemy ennemis[MAX_ENNEMIS];        // tableau de taille fixe : les projectiles gardent un pointeur dessus
    int etait_vivant[MAX_ENNEMIS];
    Projectile projectiles[MAX_PROJECTILES];

    int sel_x, sel_y;                  // case de la tour sélectionnée (-1 = aucune)
    int orbes[NB_TYPES_ORBE];          // inventaire d'orbes (gardé d'un niveau à l'autre)
    OrbType orbe_choisie;

    char message[128];
    float message_duree;
} Partie;

// ---------------------------------------------------------------- utilitaires

static void dire(Partie *p, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsnprintf(p->message, sizeof(p->message), format, args);
    va_end(args);
    p->message_duree = 3.0f;
}

static int comparer_types(const void *a, const void *b) {
    const TowerType *ta = a;
    const TowerType *tb = b;
    if (ta->cout != tb->cout)
        return ta->cout - tb->cout;
    return strcmp(ta->nom, tb->nom);
}

static int niveau_existe(int numero) {
    char chemin[64];
    snprintf(chemin, sizeof(chemin), "data/levels/niveau%d.txt", numero);
    FILE *f = fopen(chemin, "r");
    if (f == NULL)
        return 0;
    fclose(f);
    return 1;
}

// Charge un niveau et remet la partie à zéro (sauf les orbes). Renvoie 0 si le niveau est invalide.
static int demarrer_niveau(Partie *p, int numero, const EnemyType *etypes, int nb_etypes) {
    char chemin[64];
    snprintf(chemin, sizeof(chemin), "data/levels/niveau%d.txt", numero);

    static Level nouveau;   // on charge d'abord à part : si le fichier est faux, la partie en cours n'est pas touchée
    if (!level_load(&nouveau, chemin) || !level_check_types(&nouveau, etypes, nb_etypes))
        return 0;

    p->niveau = nouveau;
    game_init(&p->jeu, p->niveau.argent, p->niveau.vies);
    wave_init(&p->vagues, &p->niveau);
    path_compute(&p->niveau.carte, p->dist);

    memset(p->tourelles, 0, sizeof(p->tourelles));
    memset(p->flash, 0, sizeof(p->flash));
    memset(p->ennemis, 0, sizeof(p->ennemis));
    memset(p->etait_vivant, 0, sizeof(p->etait_vivant));
    memset(p->projectiles, 0, sizeof(p->projectiles));
    p->nb_tourelles = 0;
    p->sel_x = p->sel_y = -1;
    p->message[0] = '\0';
    p->message_duree = 0.0f;
    if (p->orbe_choisie == ORB_AUCUNE)
        p->orbe_choisie = ORB_PUISSANCE;
    return 1;
}

static int tour_selectionnee(const Partie *p) {
    return tower_find(p->tourelles, p->nb_tourelles, p->sel_x, p->sel_y);
}

// ---------------------------------------------------------------- actions du joueur

static void clic_carte(Partie *p, int gx, int gy, const TowerType *types, int choix) {
    if (p->jeu.etat != ETAT_EN_COURS || gx < 0 || gx >= MAP_WIDTH || gy < 0 || gy >= MAP_HEIGHT)
        return;

    if (tower_find(p->tourelles, p->nb_tourelles, gx, gy) >= 0) {
        p->sel_x = gx;
        p->sel_y = gy;
        return;
    }
    p->sel_x = p->sel_y = -1;

    const TowerType *type = &types[choix];
    if (p->nb_tourelles >= MAX_TOURELLES) {
        dire(p, "Trop de tours sur la carte");
        return;
    }
    if (p->jeu.argt < type->cout) {
        dire(p, "Pas assez d'argent : %s coute %d", type->nom, type->cout);
        return;
    }

    // La pose doit réussir AVANT de payer
    int resultat = map_try_place(&p->niveau.carte, gx, gy, p->ennemis, MAX_ENNEMIS, p->dist);
    if (resultat == PLACE_BLOQUE) {
        dire(p, "Placement refuse : le chemin serait completement bloque");
        return;
    }
    if (resultat == PLACE_INVALIDE) {
        dire(p, "Case non constructible");
        return;
    }

    game_payer(&p->jeu, type->cout);
    tower_init(&p->tourelles[p->nb_tourelles], gx, gy, type);
    p->flash[p->nb_tourelles] = 0.0f;
    p->nb_tourelles++;
    p->sel_x = gx;
    p->sel_y = gy;
}

static void ameliorer(Partie *p) {
    int i = tour_selectionnee(p);
    if (i < 0) {
        dire(p, "Selectionnez une tour (clic gauche) pour l'ameliorer");
        return;
    }
    int cout = tower_upgrade_cost(&p->tourelles[i]);
    if (cout < 0) {
        dire(p, "Cette tour est deja au niveau maximum");
        return;
    }
    if (!game_payer(&p->jeu, cout)) {
        dire(p, "Pas assez d'argent : amelioration a %d", cout);
        return;
    }
    tower_upgrade(&p->tourelles[i]);
}

static void vendre(Partie *p) {
    int i = tour_selectionnee(p);
    if (i < 0) {
        dire(p, "Selectionnez une tour (clic gauche) pour la vendre");
        return;
    }
    Tower *t = &p->tourelles[i];

    if (t->orbe.type != ORB_AUCUNE)
        p->orbes[t->orbe.type] += t->orbe.niveau;   // les orbes équipées reviennent dans l'inventaire

    game_gagner_argent(&p->jeu, tower_sell_value(t));
    map_remove_turret(&p->niveau.carte, t->x, t->y);
    path_compute(&p->niveau.carte, p->dist);        // le chemin peut être plus court maintenant

    p->flash[i] = p->flash[p->nb_tourelles - 1];    // tower_remove déplace la dernière tour à l'indice i
    tower_remove(p->tourelles, &p->nb_tourelles, i);
    p->sel_x = p->sel_y = -1;
}

static void equiper_orbe(Partie *p) {
    int i = tour_selectionnee(p);
    if (i < 0) {
        dire(p, "Selectionnez une tour (clic gauche) pour equiper une orbe");
        return;
    }
    if (p->orbes[p->orbe_choisie] <= 0) {
        dire(p, "Vous n'avez pas d'orbe %s", orb_name(p->orbe_choisie));
        return;
    }
    OrbType ancienne;
    if (!orb_equip(&p->tourelles[i].orbe, p->orbe_choisie, &ancienne)) {
        dire(p, "Cette orbe est deja au niveau maximum");
        return;
    }
    p->orbes[p->orbe_choisie]--;
    if (ancienne != ORB_AUCUNE)
        p->orbes[ancienne]++;   // l'ancienne orbe est rendue au joueur
}

static void changer_orbe(Partie *p) {
    p->orbe_choisie = (OrbType)(p->orbe_choisie + 1);
    if (p->orbe_choisie >= NB_TYPES_ORBE)
        p->orbe_choisie = (OrbType)1;   // on saute ORB_AUCUNE
}

// ---------------------------------------------------------------- mise à jour

static void mettre_a_jour(Partie *p, float dt, const EnemyType *etypes, int nb_etypes) {
    if (p->message_duree > 0.0f)
        p->message_duree -= dt;
    if (p->jeu.etat != ETAT_EN_COURS)
        return;

    // 1. On retient qui est vivant, pour repérer les ennemis tués pendant cette image
    for (int i = 0; i < MAX_ENNEMIS; i++)
        p->etait_vivant[i] = p->ennemis[i].vivant;

    // 2. Apparition des ennemis
    wave_update(&p->vagues, &p->niveau, dt, etypes, nb_etypes, p->ennemis, MAX_ENNEMIS);

    // 3. Déplacement : ceux qui atteignent la sortie font perdre une vie
    for (int i = 0; i < MAX_ENNEMIS; i++) {
        enemy_update_effects(&p->ennemis[i], dt);   // pour la brûlure
        if (map_move_enemy(&p->ennemis[i], dt, p->dist))
            game_perdre_vie(&p->jeu);
    }

    // 4. Les tours attaquent, puis les projectiles avancent
    tower_apply_auras(p->tourelles, p->nb_tourelles);
    for (int i = 0; i < p->nb_tourelles; i++) {
        float recharge_avant = p->tourelles[i].recharge;
        tower_update(&p->tourelles[i], p->ennemis, MAX_ENNEMIS, p->projectiles, MAX_PROJECTILES, dt);
        if (p->tourelles[i].recharge > recharge_avant && p->tourelles[i].behavior != behavior_target)
            p->flash[i] = 0.15f;
        if (p->flash[i] > 0.0f)
            p->flash[i] -= dt;
    }
    projectile_update(p->projectiles, MAX_PROJECTILES, dt);

    // 5. Récompense (et butin d'orbe) pour chaque ennemi TUÉ. Un ennemi sorti a encore des pv : pas de récompense.
    for (int i = 0; i < MAX_ENNEMIS; i++) {
        if (p->etait_vivant[i] && !p->ennemis[i].vivant && p->ennemis[i].pv <= 0) {
            game_gagner_argent(&p->jeu, p->ennemis[i].type->recompense);
            OrbType butin = orb_random_drop();
            if (butin != ORB_AUCUNE) {
                p->orbes[butin]++;
                dire(p, "Orbe obtenue : %s", orb_name(butin));
            }
        }
    }

    // 6. Un projectile ne doit pas survivre à sa cible : la case de l'ennemi sera réutilisée par un autre
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (p->projectiles[i].actif && !p->projectiles[i].cible->vivant)
            p->projectiles[i].actif = 0;
    }

    // 7. Victoire : toutes les vagues sont sorties et plus aucun ennemi en vie
    if (p->vagues.terminee) {
        int restants = 0;
        for (int i = 0; i < MAX_ENNEMIS; i++)
            restants += p->ennemis[i].vivant;
        if (restants == 0)
            game_victoire(&p->jeu);
    }
}

// ---------------------------------------------------------------- affichage

static void texte(SDL_Surface *ecran, int x, int y, const char *s, Uint8 r, Uint8 g, Uint8 b) {
    stringRGBA(ecran, x, y, s, r, g, b, 255);
}

static void texte_centre(SDL_Surface *ecran, int y, const char *s, Uint8 r, Uint8 g, Uint8 b) {
    texte(ecran, (LARGEUR - (int)strlen(s) * 8) / 2, y, s, r, g, b);
}

static void couleur_tour(const Tower *t, Uint8 *r, Uint8 *g, Uint8 *b) {
    if (t->behavior == behavior_area)       { *r = 255; *g = 140; *b = 0; }     // orange
    else if (t->behavior == behavior_slow)  { *r = 120; *g = 220; *b = 255; }   // bleu clair
    else if (t->behavior == behavior_amplify) { *r = 20; *g = 255; *b = 80; }   // vert clair
    else                                    { *r = 70;  *g = 130; *b = 200; }   // bleu
}

static void couleur_orbe(OrbType type, Uint8 *r, Uint8 *g, Uint8 *b) {
    if (type == ORB_PUISSANCE) { *r = 255; *g = 90;  *b = 60; }
    else if (type == ORB_BRULURE)   { *r = 255; *g = 160; *b = 0; }
    else                       { *r = 80;  *g = 220; *b = 220; }
}

// Pixel du centre d'une case (les positions des ennemis et projectiles sont en cases, centre = indice entier)
static int px(float case_) {
    return (int)(case_ * TILE_SIZE + TILE_SIZE / 2);
}

static int centre(int case_) {
    return px((float)case_);
}

// Boutons de choix de tour, en bas de l'écran
static void texte_bouton(char *buf, size_t n, int i, const TowerType *type) {
    snprintf(buf, n, "[%d] %s %d", i + 1, type->nom, type->cout);
}

static int largeur_bouton(const TowerType *types, int i) {
    char buf[96];
    texte_bouton(buf, sizeof(buf), i, &types[i]);
    return (int)strlen(buf) * 8 + 12;
}

static int x_bouton(const TowerType *types, int i) {
    int x = 6;
    for (int j = 0; j < i; j++)
        x += largeur_bouton(types, j) + 6;
    return x;
}

#define BOUTON_Y (HAUTEUR_CARTE + 22)
#define BOUTON_H 18

static void dessiner_tours(SDL_Surface *ecran, const Partie *p) {
    for (int i = 0; i < p->nb_tourelles; i++) {
        const Tower *t = &p->tourelles[i];
        int x = centre(t->x), y = centre(t->y);
        Uint8 r, g, b;
        couleur_tour(t, &r, &g, &b);

        if (p->flash[i] > 0.0f)
            filledCircleRGBA(ecran, x, y, (int)(t->portee * TILE_SIZE), r, g, b, 70);
        boxRGBA(ecran, x - 15, y - 15, x + 15, y + 15, r, g, b, 255);

        for (int n = 0; n < t->niveau; n++)   // un point blanc par niveau
            filledCircleRGBA(ecran, x - 8 + n * 8, y + 10, 2, 255, 255, 255, 255);

        if (t->orbe.type != ORB_AUCUNE) {     // pastille de la couleur de l'orbe
            Uint8 orb_r, orb_g, orb_b;
            couleur_orbe(t->orbe.type, &orb_r, &orb_g, &orb_b);
            filledCircleRGBA(ecran, x, y - 4, 4 + t->orbe.niveau, orb_r, orb_g, orb_b, 255);
        }
    }

    int i = tour_selectionnee(p);
    if (i >= 0) {
        const Tower *t = &p->tourelles[i];
        circleRGBA(ecran, centre(t->x), centre(t->y), (int)(t->portee * TILE_SIZE), 255, 255, 255, 140);
        rectangleRGBA(ecran, t->x * TILE_SIZE, t->y * TILE_SIZE,
                      (t->x + 1) * TILE_SIZE - 2, (t->y + 1) * TILE_SIZE - 2, 255, 255, 0, 255);
    }
}

static void dessiner_ennemis(SDL_Surface *ecran, const Partie *p) {
    for (int i = 0; i < MAX_ENNEMIS; i++) {
        const Enemy *e = &p->ennemis[i];
        if (!e->vivant)
            continue;
        int x = px(e->x);
        int y = px(e->y);
        filledCircleRGBA(ecran, x, y, 10, e->type->r, e->type->g, e->type->b, 255);
        if (e->ralenti > 0.0f)
            circleRGBA(ecran, x, y, 12, 120, 220, 255, 255);    // contour bleu = ralenti
        if (e->bouclier > 0)
            circleRGBA(ecran, x, y, 14, 255, 255, 255, 255);    // contour blanc = bouclier actif
        if (e->brulure > 0.0f)
            circleRGBA(ecran, x, y, 16, 255, 140, 0, 255);      // contour orange = brûlure
        int largeur_vie = 20 * e->pv / e->pv_max;
        if (largeur_vie < 0)
            largeur_vie = 0;
        boxRGBA(ecran, x - 10, y - 17, x + 10, y - 14, 60, 0, 0, 255);
        boxRGBA(ecran, x - 10, y - 17, x - 10 + largeur_vie, y - 14, 50, 200, 50, 255);
    }
}

static void dessiner_hud(SDL_Surface *ecran, const Partie *p, const TowerType *types, int nb_types, int choix, int numero) {
    int y0 = HAUTEUR_CARTE;
    char buf[256];

    boxRGBA(ecran, 0, y0, LARGEUR, HAUTEUR, 20, 20, 28, 255);

    // Ligne 1 : état de la partie
    int vague = p->vagues.terminee ? p->niveau.nb_vagues : p->vagues.vague + 1;
    int n = snprintf(buf, sizeof(buf), "Niveau %d - %s | Vague %d/%d | Argent %d | Vies %d",
                     numero, p->niveau.nom, vague, p->niveau.nb_vagues, p->jeu.argt, p->jeu.vies);
    if (p->vagues.en_pause && !p->vagues.terminee && n > 0 && (size_t)n < sizeof(buf))
        snprintf(buf + n, sizeof(buf) - (size_t)n, " | vague dans %ds (Espace)", (int)p->vagues.delai + 1);
    texte(ecran, 8, y0 + 6, buf, 255, 255, 255);

    // Ligne 2 : choix de la tour
    for (int i = 0; i < nb_types; i++) {
        int x = x_bouton(types, i), w = largeur_bouton(types, i);
        if (i == choix)
            boxRGBA(ecran, x, BOUTON_Y, x + w, BOUTON_Y + BOUTON_H, 70, 90, 150, 255);
        rectangleRGBA(ecran, x, BOUTON_Y, x + w, BOUTON_Y + BOUTON_H, 160, 160, 180, 255);
        texte_bouton(buf, sizeof(buf), i, &types[i]);
        texte(ecran, x + 6, BOUTON_Y + 5, buf, 255, 255, 255);
    }

    // Ligne 3 : tour sélectionnée, ou aide
    int i = tour_selectionnee(p);
    if (i >= 0) {
        const Tower *t = &p->tourelles[i];
        char orbe[64] = "aucune";
        if (t->orbe.type != ORB_AUCUNE)
            snprintf(orbe, sizeof(orbe), "%s niv %d", orb_name(t->orbe.type), t->orbe.niveau);
        char amelio[32] = "max";
        int cout = tower_upgrade_cost(t);
        if (cout >= 0)
            snprintf(amelio, sizeof(amelio), "%d", cout);
                int degats_reels = tower_damage(t);   // DGT base + orbe + amplificateur
        snprintf(buf, sizeof(buf), "%s niv %d/%d | degats %d | portee %.1f | orbe: %s | U: ameliorer %s | V: vendre +%d",
                 t->type->nom, t->niveau, NIVEAU_MAX, degats_reels, t->portee, orbe, amelio, tower_sell_value(t));
        texte(ecran, 8, y0 + 46, buf, 255, 230, 120);
    } else {
        texte(ecran, 8, y0 + 46,
              "Clic: poser / selectionner | clic droit: deselectionner | P: chemin | R: recommencer",
              170, 170, 190);
    }

    // Ligne 4 : orbes
    int pos = snprintf(buf, sizeof(buf), "Orbes (O: choisir, E: equiper) :");
    for (int o = 1; o < NB_TYPES_ORBE && pos > 0 && (size_t)pos < sizeof(buf); o++)
        pos += snprintf(buf + pos, sizeof(buf) - (size_t)pos, " %s%s x%d",
                        (OrbType)o == p->orbe_choisie ? "*" : "", orb_name((OrbType)o), p->orbes[o]);
    texte(ecran, 8, y0 + 62, buf, 200, 200, 255);
}

static void dessiner(SDL_Surface *ecran, const Partie *p, const TowerType *types, int nb_types, int choix,
                     int numero, int afficher_chemin, int souris_x, int souris_y) {
    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));

    map_render(&p->niveau.carte, ecran);
    if (afficher_chemin)
        map_render_path(&p->niveau.carte, p->dist, ecran);

    // Portée de la tour qu'on s'apprête à poser
    int gx, gy;
    map_pixel_to_grid(souris_x, souris_y, &gx, &gy);
    if (souris_y < HAUTEUR_CARTE && gx >= 0 && gx < MAP_WIDTH && gy >= 0 && gy < MAP_HEIGHT
        && p->niveau.carte.grid[gy][gx] == TILE_EMPTY)
        circleRGBA(ecran, centre(gx), centre(gy), (int)(types[choix].portee * TILE_SIZE), 255, 255, 255, 60);

    dessiner_tours(ecran, p);
    dessiner_ennemis(ecran, p);

    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (p->projectiles[i].actif)
            filledCircleRGBA(ecran, px(p->projectiles[i].x), px(p->projectiles[i].y), 4, 255, 220, 50, 255);
    }

    if (p->message_duree > 0.0f) {
        int largeur = (int)strlen(p->message) * 8 + 12;
        boxRGBA(ecran, 4, 4, 4 + largeur, 24, 0, 0, 0, 190);
        texte(ecran, 10, 10, p->message, 255, 190, 80);
    }

    if (p->jeu.etat != ETAT_EN_COURS) {
        boxRGBA(ecran, 0, 0, LARGEUR, HAUTEUR_CARTE, 0, 0, 0, 150);
        if (p->jeu.etat == ETAT_VICTOIRE) {
            texte_centre(ecran, HAUTEUR_CARTE / 2 - 20, "VICTOIRE", 80, 220, 80);
            texte_centre(ecran, HAUTEUR_CARTE / 2 + 5,
                         niveau_existe(numero + 1) ? "N : niveau suivant   R : rejouer   Echap : quitter"
                                                   : "Dernier niveau termine !   R : rejouer   Echap : quitter",
                         255, 255, 255);
        } else {
            texte_centre(ecran, HAUTEUR_CARTE / 2 - 20, "DEFAITE", 220, 80, 80);
            texte_centre(ecran, HAUTEUR_CARTE / 2 + 5, "R : recommencer   Echap : quitter", 255, 255, 255);
        }
    }

    dessiner_hud(ecran, p, types, nb_types, choix, numero);
}

// ---------------------------------------------------------------- programme

int main(int argc, char *argv[]) {
    int numero = 1;
    if (argc > 1 && atoi(argv[1]) > 0)
        numero = atoi(argv[1]);   // ./tower_defense 2 : commencer au niveau 2

    srand((unsigned)time(NULL));

    TowerType types[MAX_TYPES];
    int nb_types = tower_types_load_all(types, MAX_TYPES, "data/towers");
    if (nb_types == 0) {
        printf("Aucune tour chargee : verifier le dossier data/towers (lancer depuis la racine du projet)\n");
        return 1;
    }
    qsort(types, (size_t)nb_types, sizeof(TowerType), comparer_types);   // ordre identique sur toutes les machines

    EnemyType etypes[MAX_TYPES];
    int nb_etypes = enemy_types_load_all(etypes, MAX_TYPES, "data/enemies");
    if (nb_etypes == 0) {
        printf("Aucun ennemi charge : verifier le dossier data/enemies\n");
        return 1;
    }

    static Partie partie;
    if (!demarrer_niveau(&partie, numero, etypes, nb_etypes))
        return 1;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        return 1;
    SDL_Surface *ecran = SDL_SetVideoMode(LARGEUR, HAUTEUR, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        SDL_Quit();
        return 1;
    }
    SDL_WM_SetCaption("Tower Defense", NULL);

    int choix = 0;
    int afficher_chemin = 1;
    int souris_x = 0, souris_y = 0;

    Uint32 avant = SDL_GetTicks();
    int actif = 1;
    SDL_Event event;

    while (actif) {
        Uint32 maintenant = SDL_GetTicks();
        float dt = (maintenant - avant) / 1000.0f;
        avant = maintenant;
        if (dt > DT_MAX)
            dt = DT_MAX;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                actif = 0;
            } else if (event.type == SDL_MOUSEMOTION) {
                souris_x = event.motion.x;
                souris_y = event.motion.y;
            } else if (event.type == SDL_MOUSEBUTTONDOWN) {
                souris_x = event.button.x;
                souris_y = event.button.y;
                if (event.button.button == SDL_BUTTON_LEFT) {
                    if (souris_y < HAUTEUR_CARTE) {
                        int gx, gy;
                        map_pixel_to_grid(souris_x, souris_y, &gx, &gy);
                        clic_carte(&partie, gx, gy, types, choix);
                    } else if (souris_y >= BOUTON_Y && souris_y <= BOUTON_Y + BOUTON_H) {
                        for (int i = 0; i < nb_types; i++) {
                            int x = x_bouton(types, i);
                            if (souris_x >= x && souris_x <= x + largeur_bouton(types, i))
                                choix = i;
                        }
                    }
                } else if (event.button.button == SDL_BUTTON_RIGHT) {
                    partie.sel_x = partie.sel_y = -1;
                }
            } else if (event.type == SDL_KEYDOWN) {
                SDLKey touche = event.key.keysym.sym;
                int numero_touche = -1;   // chiffres : clavier principal ou pavé numérique
                if (touche >= SDLK_1 && touche <= SDLK_9)
                    numero_touche = touche - SDLK_1;
                else if (touche >= SDLK_KP1 && touche <= SDLK_KP9)
                    numero_touche = touche - SDLK_KP1;

                if (numero_touche >= 0 && numero_touche < nb_types)
                    choix = numero_touche;
                else if (touche == SDLK_ESCAPE)
                    actif = 0;
                else if (touche == SDLK_u && partie.jeu.etat == ETAT_EN_COURS)
                    ameliorer(&partie);
                else if (touche == SDLK_v && partie.jeu.etat == ETAT_EN_COURS)
                    vendre(&partie);
                else if (touche == SDLK_e && partie.jeu.etat == ETAT_EN_COURS)
                    equiper_orbe(&partie);
                else if (touche == SDLK_o)
                    changer_orbe(&partie);
                else if (touche == SDLK_p)
                    afficher_chemin = !afficher_chemin;
                else if (touche == SDLK_SPACE && partie.jeu.etat == ETAT_EN_COURS)
                    wave_skip_pause(&partie.vagues);
                else if (touche == SDLK_r)
                    demarrer_niveau(&partie, numero, etypes, nb_etypes);
                else if (touche == SDLK_n && partie.jeu.etat == ETAT_VICTOIRE && niveau_existe(numero + 1)) {
                    if (demarrer_niveau(&partie, numero + 1, etypes, nb_etypes))
                        numero++;
                }
            }
        }

        mettre_a_jour(&partie, dt, etypes, nb_etypes);
        dessiner(ecran, &partie, types, nb_types, choix, numero, afficher_chemin, souris_x, souris_y);

        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}
