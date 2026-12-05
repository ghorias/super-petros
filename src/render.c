/* render.c – ritar banan, mynten och Petros.
   Författare: Kristian Gharios.
   TILLFÄLLIGT TEST: ritar en fast bild  */
#include "game.h"

void render(const Game *g) {
  vga_clear(COLOR_BG);
  vga_fill_rect(0, 228, 90, 6, COLOR_PLATFORM);     /* en plattform nere till vänster */
  vga_fill_rect(10, 216, 8, 12, COLOR_PLAYER);      /* Petros på startplatsen */
  vga_fill_rect(42, 214, 6, 6, COLOR_COIN);         /* ett mynt */
  vga_fill_rect(300, 44, 12, 16, COLOR_EXIT_CLOSED);/* utgången uppe till höger */
}
