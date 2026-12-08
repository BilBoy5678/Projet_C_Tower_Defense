#ifndef ENEMY_H
#define ENEMY_H

#define FACTEUR_RALENTI 0.5f   // un ennemi ralenti avance à 50 % de sa vitesse

// Définit un type d'ennemi, chargée depuis un fichier de data/enemy
typedef struct {
    char nom[32];
    int pv;
    float vitesse;     // en cases par seconde
    int bouclier;      // nombre de coups absorbés (0 = pas de bouclier)
    int recompense;    // argent gagné quand il est tué
    int r, g, b;       // couleur d'affichage
} EnemyType;

// Un ennemi présent sur la carte
typedef struct {
    float x, y;              // position en cases
    int pv;
    int pv_max;              // pour la barre de vie
    int vivant;              // 1 = vivant, 0 = mort
    float vitesse;           // en cases par seconde
    float ralenti;           // secondes de ralentissement restantes (0 = pas ralenti)
    int bouclier;            // coups encore absorbés par le bouclier
    float brulure;           // secondes de brûlure restantes (0 = ne brûle pas)
    float brulure_dps;       // dégâts de brûlure par seconde
    float brulure_cumul;     // fractions de PV accumulées, pas encore retirées
    const EnemyType *type;   // pour retrouver le nom, la récompense, la couleur
} Enemy;

// Crée un ennemi à la position (x, y) avec les statistiques de son type
void enemy_init(Enemy *e, float x, float y, const EnemyType *type);

// Inflige des dégâts à un ennemi en tenant compte de son bouclier
void enemy_take_damage(Enemy *e, int degats);

// Applique les effets qui durent dans le temps (brûlure), à appeler à chaque image
void enemy_update_effects(Enemy *e, float dt);

#endif