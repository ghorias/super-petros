/* input.c – läser switchar och KEY1 en gång per frame.
   Författare: Kristian Gharios. */
#include "hardware.h"
#include "game.h"

void input_read(Input *in) {
  static int prev_sw = 0;    /* förra framens värden, behövs för flankerna */
  static int prev_btn = 0;
  int sw  = get_sw(); 
  int btn = get_btn();

  /* Nivåer, 1 så länge switchen är uppe, basically frågar om switchen är uppe?
  skiftar talet n steg åt höger, så switchens bit hamnar längst höger, &1 maskar
  bort alla andra bitar, kvar är 0 ellr 1*/
  in->left      = (sw >> 0) & 1;              /* SW0 */
  in->right     = (sw >> 1) & 1;              /* SW1 */
  in->benchmark = (sw >> 8) & 1;              /* SW8 */

  /* Flanker, 1 bara den frame då något händer */
  in->jump  = btn && !prev_btn;               /* KEY1 trycktes ned nu, hoppet är 1 bara om knappen är nere nu inte förra framen */
  in->start = ((sw ^ prev_sw) >> 9) & 1;      /* SW9 ändrade läge, XOR get 1 i varje bit som ändrats sedan förra framen, bit 9 blir alltså 1 när SW9 slås om upp elle ner*/
  in->dump  = ((sw & ~prev_sw) >> 7) & 1;     /* SW7 gick från 0 till 1,  */

  prev_sw  = sw;
  prev_btn = btn;
}
