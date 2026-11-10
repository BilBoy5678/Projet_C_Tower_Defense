#ifndef ENEMY_H
#define ENEMY_H

typedef struct {
    float x, y;   /* position en cases */
    int pv;
    int vivant;   /* 1 = vivant, 0 = mort */
} Enemy;

#endif