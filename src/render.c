/* render.c – ritar banan, mynten och Petros.
   Författare: Kristian Gharios */
#include "game.h"

/*render ritar som en tavla, först bakgrunden och super-petros sist.
Platformar och mynt ritas i loopar, samma kod fungerar för hur mångasom helwst*/
void render(const Game *g) {
  /* Vinst eller förlust: hela skärmen i en färg */
  if (g->state == STATE_WIN)  { vga_clear(COLOR_WIN);  return; }
  if (g->state == STATE_LOSE) { vga_clear(COLOR_LOSE); return; }

  /* Start och spel: rita banan lager för lager, bakgrunden först */
  vga_clear(COLOR_BG);

  for (int i = 0; i < g->num_platforms; i++) {          /* alla plattformar */
    Rect p = g->platforms[i];
    vga_fill_rect(p.x, p.y, p.w, p.h, COLOR_PLATFORM);
  }

  for (int i = 0; i < g->num_coins; i++) {              /* mynt som finns kvar */
    if (g->coins[i].taken) continue;
    Rect c = g->coins[i].rect;
    vga_fill_rect(c.x, c.y, c.w, c.h, COLOR_COIN);
  }

  vga_fill_rect(g->exit.x, g->exit.y, g->exit.w, g->exit.h,   /* utgången: röd eller grön */
                g->exit_open ? COLOR_EXIT_OPEN : COLOR_EXIT_CLOSED);

  vga_fill_rect(FROM_FP(g->player.x), FROM_FP(g->player.y),  /* Petros sist, överst */
                PLAYER_W, PLAYER_H, COLOR_PLAYER);
}