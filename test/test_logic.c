/* test/test_logic.c - testprogram för logiken, körs på datorn, inte på kortet.
 * Författare: Mikael Edvardsen Blomé
 */

#include <stdio.h>
#include "game.h"

/* Gör om state till text för utskriften */
static const char *state_name(GameState s) {
    switch (s) {
    case STATE_START:   return "START";
    case STATE_PLAYING: return "PLAYING";
    case STATE_WIN:     return "WIN";
    case STATE_LOSE:    return "LOSE";
    }
    return "?";
}

/* Skriver ut en rad med Petros läge (position i pixlar) */
static void print_game(int frame, const Game *g) {
    printf("frame %4d  %-7s  x=%3d y=%3d  vx=%5d vy=%5d  ground=%d  mynt=%d\n",
           frame, state_name(g->state),
           FROM_FP(g->player.x), FROM_FP(g->player.y),
           g->player.vx, g->player.vy, g->player.on_ground, g->coins_taken);
}


/* Inspelad körning från planen: {startframe, left, right, jump} */
static const int script[][4] = {
    {   0, 0, 1, 0 }, {  48, 0, 1, 1 }, { 108, 0, 1, 1 }, { 162, 1, 0, 0 },
    { 186, 1, 0, 1 }, { 252, 1, 0, 1 }, { 300, 1, 0, 1 }, { 312, 0, 1, 0 },
    { 348, 0, 1, 1 }, { 408, 0, 1, 1 },
};
#define SCRIPT_ROWS (int)(sizeof(script) / sizeof(script[0]))

/* Raden som gäller för en frame; jump bara på själva startframen */
static void script_input(int frame, Input *in) {
    for (int r = 0; r < SCRIPT_ROWS; r++) {
        if (script[r][0] <= frame) {
            in->left  = script[r][1];
            in->right = script[r][2];
            in->jump  = script[r][3] && script[r][0] == frame;
        }
    }
}


int main(void) {
    Game g = {0};

    game_init(&g);
    level_load(&g);   /* tillfälligt, tills game_init anropar level_load */
    for (int i = 0; i < g.num_platforms; i++)
        printf("plattform %d: %d %d %d %d\n", i, g.platforms[i].x, g.platforms[i].y,
               g.platforms[i].w, g.platforms[i].h);
    for (int i = 0; i < g.num_coins; i++)
        printf("mynt %d: %d %d\n", i, g.coins[i].rect.x, g.coins[i].rect.y);

    print_game(-1, &g);                 /* startläget, före första frame */

            for (int frame = 0; frame < 4000; frame++) {
        Input in = {0};
        in.start = (frame == 0);
        if (frame > 0) script_input(frame - 1, &in);   /* spelet börjar frame 1 */
        int coins_before = g.coins_taken;
        GameState before = g.state;
        game_update(&g, &in);
        if (g.state != before || g.coins_taken != coins_before)
            print_game(frame, &g);
        if (g.state == STATE_WIN || g.state == STATE_LOSE) break;
    }
    return 0;
}
