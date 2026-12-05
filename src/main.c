/* main.c – Super Petros. Författare: Kristian Gharios.
   handle_interrupt och timerupplägget från lab 3.*/
#include "hardware.h"
#include "game.h"

extern void enable_interrupt(void);   /* boot.S, från lab 3 */

volatile int frame_ready = 0;         /* sätts av timeravbrottet 60 ggr/s */
static Game game;

void handle_interrupt(unsigned cause) {
  if (cause == 16) {                  /* 16 = timeravbrott */
    timer_ack();
    frame_ready = 1;
  }
}

int main(void) {
  Input in;
  vga_init();
  game_init(&game);
  timer_init(TIMER_60HZ);
  enable_interrupt();                 /* sist, när allt annat är klart */

  while (1) {
    if (!frame_ready) continue;
    frame_ready = 0;

    input_read(&in);
    if (in.benchmark) {               /* SW8: mät i stället för att spela */
      bench_run(&game);
      while (get_sw() & 0x100) ;      /* vänta tills SW8 slås ner */
      game_init(&game);
      continue;
    }
    if (in.dump) vga_dump_ascii();    /* SW7: skärmen som text */

    game_update(&game, &in);
    render(&game);
    vga_swap();
    status_update(&game);
  }
}