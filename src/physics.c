/* physics.c - rörelse, hopp, gravitation och kollision
 * Författare: Mikael Edvardsen Blomé */

#include "game.h"

/* 1 om rektanglarna a och b överlappar, annars 0 */
int rect_overlap(Rect a, Rect b) {
    return a.x < b.x + b.w && b.x < a.x + a.w &&
           a.y < b.y + b.h && b.y < a.y + a.h;
}

/* Petros som rektangel i pixlar */
Rect player_rect(const Player *p) {
    Rect r = { FROM_FP(p->x), FROM_FP(p->y), PLAYER_W, PLAYER_H };
    return r;
}

/* Författare: Mikael Edvardsen Blomé */
void physics_update(Game *g, const Input *in) {
    Player *p = &g->player;

    /* 1. Sidled */
    if (in->left && !in->right)       p->vx = -MOVE_SPEED;
    else if (in->right && !in->left)  p->vx = MOVE_SPEED;
    else                              p->vx = 0;

    p->x += p->vx;
    if (p->x < 0)                          p->x = 0;
    if (p->x > TO_FP(SCREEN_W - PLAYER_W)) p->x = TO_FP(SCREEN_W - PLAYER_W);

    /* 2. Hopp */
    if (in->jump && p->on_ground)
        p->vy = JUMP_SPEED;

    /* 3. Gravitation, med tak för fallhastigheten */
    p->vy += GRAVITY;
    if (p->vy > MAX_FALL_SPEED) p->vy = MAX_FALL_SPEED;

    /* 4. Höjdled: spara gamla underkanten, flytta, inte ovanför skärmen */
    int old_bottom = FROM_FP(p->y) + PLAYER_H;
    p->y += p->vy;
    if (p->y < 0) p->y = 0;

    /* 5. Landning: bara när Petros faller eller står */
    p->on_ground = 0;
    if (p->vy >= 0) {
        for (int i = 0; i < g->num_platforms; i++) {
            Rect pl = g->platforms[i];
            int px = FROM_FP(p->x);
            int new_bottom = FROM_FP(p->y) + PLAYER_H;
            int overlap_x = px < pl.x + pl.w && pl.x < px + PLAYER_W;

            if (overlap_x && old_bottom <= pl.y && new_bottom >= pl.y) {
                p->y = TO_FP(pl.y - PLAYER_H);   /* ställ fötterna på plattformen */
                p->vy = 0;
                p->on_ground = 1;
            }
        }
    }
}