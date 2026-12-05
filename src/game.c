/* game.c – Författare: Mikael Edvardsen Blomé  */
#include "game.h"

void game_init(Game *g) { g->state = STATE_START; }
void game_update(Game *g, const Input *in) {}