//Fichier qui contient toutes les fonctions du moteur du jeu, les niveaux, avancer le jeu

#include <stdio.h>
#include "engine.h"
// Pour enregistrer un message qui s'affichera temporairement sur l'écran du joueur
void partie_message(Partie *p, const char *texte){
    snprintf(p->message, sizeof(p->message), "%s", texte);
    p->message_duree = 3.0f;
} 

int partie_demarrer(Partie *p, int numero){ // Cette fonction permet de charger a nouveau une partie, il remet la partie à zero. 
    char chemin[64];
    snprintf(chemin, sizeof(chemin), "data/levels/niveau%d.txt", numero);

    if (!level_load(&p->niveau, chemin)) return 0; // on charge un nouveau niveau et on check si les ennemis du fichier existent.
    if (!level_check_types(&p->niveau, p->types_ennemis, p->nb_types_ennemis)) return 0;
// Ce sont les paramètres du joueur et du jeu, argent, vies, chemin des ennemis etc... 
    game_init(&p->jeu, p->niveau.argent, p->niveau.vies);
    wave_init(&p->vagues, &p->niveau);
    path_compute(&p->niveau.carte, p->dist);
    p->numero_niveau = numero;

    p->nb_tours = 0;
    for (int i = 0; i< MAX_ENNEMIS; i++) { 
    p->ennemis[i].vivant = 0;
}
    for (int i = 0; i < MAX_PROJECTILES; i++) {
    p->projectiles[i].actif = 0;
}

p->sel_x = -1;
p->sel_y = -1;
p->message_duree = 0;
if (p->orbe_choisie == ORB_AUCUNE) p->orbe_choisie = ORB_PUISSANCE;
return 1;
}
// fonction qui permet de faire avancer le jeu d'une image, qui est appelée environ 60 fois par seconde. 
void partie_mettre_a_jour(Partie *p, float dt){
    p->message_duree -= dt;
    if (p->jeu.etat != ETAT_EN_COURS) return;

    int etait_vivant[MAX_ENNEMIS];
    for (int i = 0; i < MAX_ENNEMIS; i++) {
        etait_vivant[i] = p->ennemis[i].vivant;
    }

    wave_update(&p->vagues, &p->niveau, dt, p->types_ennemis, p->nb_types_ennemis, p->ennemis, MAX_ENNEMIS);

    for (int i = 0; i < MAX_ENNEMIS; i++) {
        enemy_update_effects(&p->ennemis[i], dt);
        if (map_move_enemy(&p->ennemis[i], dt, p->dist)) game_perdre_vie(&p->jeu);
    }

    tower_apply_auras(p->tours, p->nb_tours);
    for (int i = 0; i < p->nb_tours; i++) {
        tower_update(&p->tours[i], p->ennemis, MAX_ENNEMIS, p->projectiles, MAX_PROJECTILES, dt);
    }
    projectile_update(p->projectiles, MAX_PROJECTILES, dt);

    for (int i = 0; i < MAX_ENNEMIS; i++) {
        if (etait_vivant[i] && !p->ennemis[i].vivant && p->ennemis[i].pv <= 0) {
            game_gagner_argent(&p->jeu, p->ennemis[i].type->recompense);

            OrbType butin = orb_random_drop();
            if (butin != ORB_AUCUNE) {
                p->orbes[butin]++;
                partie_message(p, "Orbe obtenue !");
            }
        }
    }
// 
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (p->projectiles[i].actif && !p->projectiles[i].cible->vivant)
            p->projectiles[i].actif = 0;
    }

    if (p->vagues.terminee) { // Pour la victoire, si on a réussi à garder des vies et que les ennemis soient tous éliminés et que toutes les vagues soient passées.
        int restants = 0;
        for (int i = 0; i < MAX_ENNEMIS; i++)
            restants += p->ennemis[i].vivant;
        if (restants == 0)
            game_victoire(&p->jeu);
    }
}
