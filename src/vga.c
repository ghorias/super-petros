/* vga.c – ritar i VGA-minnet, med dubbelbuffring.
   Författare: Kristian Gharios.*/
#include "game.h"

/* Två bildbuffertar, 320 * 240 = 76 800 byte var (0x12C00). */
#define VGA_BUFFER0 0x08000000u
#define VGA_BUFFER1 0x08012C00u

/* Pixel Buffer DMA-styrningen, läser bildminnet och skickar till skärmen 60ggr per sekund */
#define DMA_BUFFER     ((volatile unsigned int *) 0x04000100)  /* framre buffert; en skrivning = byt */
#define DMA_BACKBUFFER ((volatile unsigned int *) 0x04000104)  /* bakre buffert */
#define DMA_STATUS     ((volatile unsigned int *) 0x0400010C)  /* bit 0 = 1 medan bytet pågår */

#define VGA_DOUBLE_BUFFER 1   /* 0 = rita direkt på skärmen (om emulatorn inte klarar byte) */
#define VGA_WORD_WRITES   1   /* 0 = en pixel per skrivning, 1 = fyra pixlar per skrivning */

static volatile unsigned char *draw_buf;   /* bufferten som vi ritar i just nu */

/* Fyller en rektangel med en färg. Delar utanför skärmen klipps bort. */
/* t.e.x så kommer x=330 hamnar på nästa rad, inget kvar när vi returnerera. */
void vga_fill_rect(int x, int y, int w, int h, unsigned char color) {
  int x0 = x < 0 ? 0 : x;
  int y0 = y < 0 ? 0 : y;
  int x1 = x + w > SCREEN_W ? SCREEN_W : x + w;
  int y1 = y + h > SCREEN_H ? SCREEN_H : y + h;
  if (x0 >= x1 || y0 >= y1) return;            /* inget syns */


  /* row pekar på början av den första raden i rektangeln, inre loop fyller pixel för pixel
  row += SCREEN_W hoppar 320byte, en rad ner. */
  volatile unsigned char *row = draw_buf + y0 * SCREEN_W;
  for (int r = y0; r < y1; r++) {
#if VGA_WORD_WRITES
    int c = x0;
    while (c < x1 && (c & 3)) row[c++] = color;          /* fram till en 4 gräns */
    unsigned int word = color * 0x01010101u;             /* fyra pixlar i ett ord */
    while (c + 4 <= x1) {
      *(volatile unsigned int *)(row + c) = word;
      c += 4;
    }
    while (c < x1) row[c++] = color;                     /* resten */
#else
    for (int c = x0; c < x1; c++) row[c] = color;
#endif
    row += SCREEN_W;                                     /* nästa rad */
  }
}

/* hela skärmen är bara en stor rektangel */
void vga_clear(unsigned char color) {
  vga_fill_rect(0, 0, SCREEN_W, SCREEN_H, color);
}


/* Två buffertar för att allt ritas, dubbelbuffrint,
skärmen visar främre buffert, nästa ritas i den bakre */
void vga_init(void) {
#if VGA_DOUBLE_BUFFER
  unsigned int front = *DMA_BUFFER;
  unsigned int back  = (front == VGA_BUFFER0) ? VGA_BUFFER1 : VGA_BUFFER0;
  *DMA_BACKBUFFER = back;
  draw_buf = (volatile unsigned char *) front;           /* töm båda buffertarna */
  vga_clear(COLOR_BG);
  draw_buf = (volatile unsigned char *) back;            /* sedan ritar vi i den bakre */
  vga_clear(COLOR_BG);
#else
  draw_buf = (volatile unsigned char *) *DMA_BUFFER;     /* rita direkt i den som visas */
  vga_clear(COLOR_BG);                                
#endif
}

/* Visar det vi ritat,vbyter främre och bakre buffert vid nästa bildskifte. */
void vga_swap(void) {
#if VGA_DOUBLE_BUFFER
  unsigned int drawn = (unsigned int) draw_buf;          /* bilden vi just ritat */
  *DMA_BUFFER = 1;                                       /* begär bytet */
  for (int i = 0; i < 2000000 && *DMA_BUFFER != drawn; i++) ;  /* vänta tills registret bytt */
  for (int i = 0; i < 2000000 && (*DMA_STATUS & 1); i++) ;     /* och tills bytet är helt klart */
  draw_buf = (volatile unsigned char *)
             (drawn == VGA_BUFFER0 ? VGA_BUFFER1 : VGA_BUFFER0); /* rita i den andra */
#endif
}

/* Skärmen som text via UART */
void vga_dump_ascii(void) {}
