/* status.c – 7-segment visar sekunder kvar, lysdioderna visar mynt.
   Författare: Kristian Gharios. */
#include "hardware.h"
#include "game.h"

void status_update(const Game *g) {
  int seconds = (g->frames_left + FPS - 1) / FPS;   /* avrunda uppåt: 59,5 s visas som 60 */
  set_displays(0, seconds % 10);                    /* ental längst till höger */
  set_displays(1, seconds / 10);                    /* tiotal */
  for (int d = 2; d < 6; d++)
    set_displays(d, -1);                            /* -1 = släckt display */

  set_leds((1 << g->coins_taken) - 1);              /* 3 mynt -> 0b111 -> tre lysdioder */
}
