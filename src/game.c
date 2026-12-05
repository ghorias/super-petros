/* game.c - spelets regler: start, mynt, utgång, vinst, förlust och tid
 * Författare: Mikael Edvardsen Blomé */


#include "game.h"

/* Nollställer allt och laddar banan */
void game_init(Game *g) {
    level_load(g);
    g->coins_taken = 0;
    g->exit_open = 0;
    g->frames_left = FPS * GAME_TIME_S;   /* 60 s = 3600 frames */
    g->state = STATE_START;
}

/* En frame av själva spelandet */
static void play_frame(Game *g, const Input *in) {
    physics_update(g, in);
    Rect pr = player_rect(&g->player);

    /* Mynt: ta varje mynt som inte är taget och som Petros rör */
    for (int i = 0; i < g->num_coins; i++) {
        if (!g->coins[i].taken && rect_overlap(pr, g->coins[i].rect)) {
            g->coins[i].taken = 1;
            g->coins_taken++;
        }
    }
    if (g->coins_taken == g->num_coins)
        g->exit_open = 1;

    /* Vinst: utgången är öppen och Petros rör den */
    if (g->exit_open && rect_overlap(pr, g->exit)) {
        g->state = STATE_WIN;
        return;
    }

    /* Tiden */
    g->frames_left--;
    if (g->frames_left <= 0) {
        g->state = STATE_LOSE;
        return;
    }

    /* Föll ut nedtill: Petros överkant är under skärmens nederkant */
    if (pr.y >= SCREEN_H)
        g->state = STATE_LOSE;
}

/* En frame: gör olika saker beroende på läge */
void game_update(Game *g, const Input *in) {
    switch (g->state) {
    case STATE_START:
        if (in->start) g->state = STATE_PLAYING;
        break;
    case STATE_PLAYING:
        play_frame(g, in);
        break;
    case STATE_WIN:
    case STATE_LOSE:
        if (in->start) {           /* SW9 igen: ny runda direkt */
            game_init(g);
            g->state = STATE_PLAYING;
        }
        break;
    }
}