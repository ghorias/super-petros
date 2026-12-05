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

      for (int frame = 0; frame < 120; frame++) {
        Input in = {0};
        in.jump  = (frame == 10);       /* hoppa en gång */
        in.right = (frame >= 60);       /* gå höger från frame 60 */
        physics_update(&g, &in);
        print_game(frame, &g);
    }
    return 0;
}
