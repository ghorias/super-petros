#ifndef HARDWARE_H
#define HARDWARE_H

// Timerperiod: 30 MHz / 60 Hz - 1
#define TIMER_60HZ 499999

void set_leds(int led_mask);
void set_displays(int display_number, int value);
int  get_sw(void);
int  get_btn(void);
void timer_init(int period);
void timer_ack(void);

#endif