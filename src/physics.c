/* physics.c – Författare: Mikael Edvardsen Blomé  */
#include "game.h"

int rect_overlap(Rect a, Rect b) { return 0; }

Rect player_rect(const Player *p) {
  Rect r = {0, 0, 0, 0};
  return r;
}

void physics_update(Game *g, const Input *in) {}