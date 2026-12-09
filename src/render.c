//Ce fichier sert à dessiner toute la partie

#include <stdio.h>
#include <string.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "render.h"
#include "tower/behavior.h"
// Pour convertir une position en case
static int centre(float position){
    return (int)(position * TILE_SIZE + TILE_SIZE / 2);
}
// Affiche un texte au centre de l'écran
static void texte_centre(SDL_Surface *ecran, int y, const char *texte, Uint8 r, Uint8 g, Uint8 b){
    int x = (LARGEUR - (int)strlen(texte) * 8) / 2;
    stringRGBA(ecran, x, y, texte, r, g, b, 255);
}

// Affiche la zone de tir de la tour avant de la poser
static void render_apercu(SDL_Surface *ecran, const Partie *p){
    int sx, sy, gx, gy;
    SDL_GetMouseState(&sx, &sy);
    if (sy >= HAUTEUR_CARTE) return;
    map_pixel_to_grid(sx, sy, &gx, &gy);
    if (gx < 0 || gx >= MAP_WIDTH || gy < 0 || gy >= MAP_HEIGHT) return;
    if (p->niveau.carte.grid[gy][gx] != TILE_EMPTY) return;
    int rayon = (int)(p->types_tours[p->type_choisi].portee * TILE_SIZE);
    circleRGBA(ecran, centre(gx), centre(gy), rayon, 255, 255, 255, 60);
}

static void render_tours(SDL_Surface *ecran, const Partie *p){
    for (int i = 0; i < p->nb_tours; i++){
        const Tower *t = &p->tours[i];
        int x = centre(t->x);
        int y = centre(t->y);

        Uint8 r = 70, g = 130, b = 200;
        if (t->behavior == behavior_area)         { r = 255; g = 140; b = 0; }
        else if (t->behavior == behavior_slow)    { r = 120; g = 220; b = 255; }
        else if (t->behavior == behavior_amplify) { r = 20;  g = 255; b = 80; }
        boxRGBA(ecran, x - 15, y - 15, x + 15, y + 15, r, g, b, 255);

        for (int n = 0; n < t->niveau; n++)
            filledCircleRGBA(ecran, x - 8 + n * 8, y + 10, 2, 255, 255, 255, 255);

        if (t->orbe.type != ORB_AUCUNE)
            filledCircleRGBA(ecran, x, y - 4, 4 + t->orbe.niveau, 255, 90, 60, 255);

        if (t->x == p->sel_x && t->y == p->sel_y){
            circleRGBA(ecran, x, y, (int)(t->portee * TILE_SIZE), 255, 255, 255, 140);
            rectangleRGBA(ecran, x - 20, y - 20, x + 20, y + 20, 255, 255, 0, 255);
        }
    }
}


// Fonction qui dessine les ennemis et leurs caractéristiques comme leurs vies ou leurs boucliers
static void render_ennemis(SDL_Surface *ecran, const Partie *p){
    for (int i = 0; i < MAX_ENNEMIS; i++){
        const Enemy *e = &p->ennemis[i];
        if (!e->vivant) continue;
        int x = centre(e->x);
        int y = centre(e->y);

        filledCircleRGBA(ecran, x, y, 10, e->type->r, e->type->g, e->type->b, 255);
        if (e->bouclier > 0)      circleRGBA(ecran, x, y, 12, 255, 255, 255, 255);
        if (e->ralenti > 0.0f)    circleRGBA(ecran, x, y, 14, 120, 220, 255, 255);
        if (e->brulure > 0.0f)    circleRGBA(ecran, x, y, 16, 255, 140, 0, 255);

        int vie = 20 * e->pv / e->pv_max;
        boxRGBA(ecran, x - 10, y - 17, x + 10, y - 14, 60, 0, 0, 255);
        if (vie > 0) boxRGBA(ecran, x - 10, y - 17, x - 10 + vie, y - 14, 50, 200, 50, 255);
    }
}
// Dessine les projectiles actifs
static void render_projectiles(SDL_Surface *ecran, const Partie *p){
    for (int i = 0; i < MAX_PROJECTILES; i++){
        if (p->projectiles[i].actif)
            filledCircleRGBA(ecran, centre(p->projectiles[i].x), centre(p->projectiles[i].y), 4, 255, 220, 50, 255);
    }
}
// Cela affiche toutes les informations de la partie
static void render_hud(SDL_Surface *ecran, const Partie *p){
    char texte[160];
    boxRGBA(ecran, 0, HAUTEUR_CARTE, LARGEUR, HAUTEUR, 20, 20, 28, 255);

    int vague = p->vagues.vague + 1;
    if (vague > p->niveau.nb_vagues) vague = p->niveau.nb_vagues;
    snprintf(texte, sizeof(texte), "Niveau %d | Vague %d/%d | Argent %d | Vies %d",
             p->numero_niveau, vague, p->niveau.nb_vagues, p->jeu.argt, p->jeu.vies);
    stringRGBA(ecran, 8, HAUTEUR_CARTE + 6, texte, 255, 255, 255, 255);

    for (int i = 0; i < p->nb_types_tours; i++){
        int x = i * BOUTON_L;
        if (i == p->type_choisi)
            boxRGBA(ecran, x + 4, BOUTON_Y, x + BOUTON_L - 4, BOUTON_Y + BOUTON_H, 70, 90, 150, 255);
        rectangleRGBA(ecran, x + 4, BOUTON_Y, x + BOUTON_L - 4, BOUTON_Y + BOUTON_H, 160, 160, 180, 255);
        snprintf(texte, sizeof(texte), "%d:%s %d", i + 1, p->types_tours[i].nom, p->types_tours[i].cout);
        stringRGBA(ecran, x + 8, BOUTON_Y + 5, texte, 255, 255, 255, 255);
    }

    int i = tower_find(p->tours, p->nb_tours, p->sel_x, p->sel_y);
    if (i >= 0){
        const Tower *t = &p->tours[i];
        int cout = tower_upgrade_cost(t);
        if (cout < 0)
            snprintf(texte, sizeof(texte), "%s niv %d | degats %d | niveau max | V: vendre (+%d)",
                     t->type->nom, t->niveau, tower_damage(t), tower_sell_value(t));
        else
            snprintf(texte, sizeof(texte), "%s niv %d | degats %d | U: ameliorer (%d) | V: vendre (+%d)",
                     t->type->nom, t->niveau, tower_damage(t), cout, tower_sell_value(t));
        stringRGBA(ecran, 8, HAUTEUR_CARTE + 46, texte, 255, 230, 120, 255);
    } else {
        stringRGBA(ecran, 8, HAUTEUR_CARTE + 46, "Clic: poser/selectionner | Espace: vague | P: chemin | R: recommencer",
                   170, 170, 190, 255);
    }
    int pos = snprintf(texte, sizeof(texte), "Orbes (O: choisir, E: equiper) :");
    for (int o = ORB_PUISSANCE; o < NB_TYPES_ORBE; o++){
        const char *etoile = "";
        if (o == (int)p->orbe_choisie) etoile = "*";
        pos += snprintf(texte + pos, sizeof(texte) - pos, " %s%s x%d", etoile, orb_name(o), p->orbes[o]);
    }
    stringRGBA(ecran, 8, HAUTEUR_CARTE + 62, texte, 200, 200, 255, 255);
}
// Message temporaire 
static void render_message(SDL_Surface *ecran, const Partie *p){
    if (p->message_duree <= 0.0f) return;
    int largeur = (int)strlen(p->message) * 8 + 12;
    boxRGBA(ecran, 4, 4, 4 + largeur, 24, 0, 0, 0, 190);
    stringRGBA(ecran, 10, 10, p->message, 255, 190, 80, 255);
}
// Ecran de victoire ou de défaite
static void render_fin(SDL_Surface *ecran, const Partie *p){
    if (p->jeu.etat == ETAT_EN_COURS) return;
    boxRGBA(ecran, 0, 0, LARGEUR, HAUTEUR_CARTE, 0, 0, 0, 150);
    if (p->jeu.etat == ETAT_VICTOIRE){
        texte_centre(ecran, HAUTEUR_CARTE / 2 - 20, "VICTOIRE", 80, 220, 80);
        texte_centre(ecran, HAUTEUR_CARTE / 2 + 5, "N: niveau suivant   R: rejouer   Echap: quitter", 255, 255, 255);
    } else {
        texte_centre(ecran, HAUTEUR_CARTE / 2 - 20, "DEFAITE", 220, 80, 80);
        texte_centre(ecran, HAUTEUR_CARTE / 2 + 5, "R: recommencer   Echap: quitter", 255, 255, 255);
    }
}

void render_partie(SDL_Surface *ecran, const Partie *p, int afficher_chemin){
    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 30, 30, 30));
    map_render(&p->niveau.carte, ecran);
    if (afficher_chemin) map_render_path(&p->niveau.carte, p->dist, ecran);
    render_apercu(ecran, p);
    render_tours(ecran, p);
    render_ennemis(ecran, p);
    render_projectiles(ecran, p);
    render_message(ecran, p);
    render_fin(ecran, p);
    render_hud(ecran, p);
}
