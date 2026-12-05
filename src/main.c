/* main.c – Super Petros
   handle_interrupt-strukturen från lab 3; resten skrivet i projektet. */
#include "hardware.h"

extern void enable_interrupt(void);   // i boot.S (lab 3)

volatile int frame_ready = 0;          // sätts av timeravbrottet 60 ggr/s

void handle_interrupt(unsigned cause) {
  if (cause == 16) {        // 16 = timeravbrott
    timer_ack();
    frame_ready = 1;
  }
}

int main(void) {
  timer_init(TIMER_60HZ);
  enable_interrupt();       // sist, när allt annat är initierat

  int frames = 0;
  //spelloopen är här.
  while (1) { 
    if (!frame_ready) continue;
    frame_ready = 0;

    frames++;
    set_leds(frames >> 6);  // test: LEDs räknar upp ungefär en gång per sekund
    // senare: input_read(); game_update(); render();
  }
}