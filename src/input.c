/* input.c – Författare: Kristian Gharios. Stubbe, fylls i i steg 4. */
#include "hardware.h"
#include "game.h"

void input_read(Input *in) {
  in->left = 0;
  in->right = 0;
  in->jump = 0;
  in->start = 0;
  in->benchmark = 0;
  in->dump = 0;
}