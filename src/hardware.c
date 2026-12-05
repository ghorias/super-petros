/* hardware.c – hårdvarunära funktioner.
   Från lab 3 (Kristian Gharios & Mikael Edvardsen Blomé):
   set_leds, set_displays, get_sw, get_btn, timer-initieringen.
   Ändrat i projektet: gränskontroll i set_displays, period som parameter. */
#include "hardware.h"

#define LEDS    ((volatile int*)0x04000000)
#define SWITCH  ((volatile int*)0x04000010)
#define T_STAT  ((volatile int*)0x04000020)
#define T_CTRL  ((volatile int*)0x04000024)
#define T_PERL  ((volatile int*)0x04000028)
#define T_PERH  ((volatile int*)0x0400002C)
#define BUTTON  ((volatile int*)0x040000d0)
#define DISP0   0x04000050

static const int siffermonster[10] =
  {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90};

void set_leds(int led_mask) { *LEDS = led_mask & 0x3FF; }

void set_displays(int display_number, int value) {
  if (display_number < 0 || display_number > 5) return;
  volatile int *d = (volatile int*)(DISP0 + display_number * 0x10);
  *d = (value >= 0 && value <= 9) ? siffermonster[value] : 0xFF; // 0xFF = släckt
}

int get_sw(void)  { return *SWITCH & 0x3FF; }
int get_btn(void) { return *BUTTON & 0x1; }

void timer_init(int period) {
  *T_PERL = period & 0xFFFF;
  *T_PERH = (period >> 16) & 0xFFFF;
  *T_STAT = 0;      // nollställ gammal timeout
  *T_CTRL = 0x7;    // ITO | CONT | START
}

void timer_ack(void) { *T_STAT = 0; }