/* vga.c – ritar i VGA-minnet.
   Författare: Kristian Gharios.*/
#include "game.h"

/* Två bildbuffertar, 320 * 240 = 76 800 byte var (0x12C00). */
#define VGA_BUFFER0 0x08000000u
#define VGA_BUFFER1 0x08012C00u

/* Pixel Buffer DMA-styrningen, läser bildminnet och skickar till skärmen 60ggr per sekund */
#define DMA_BUFFER     ((volatile unsigned int *) 0x04000100)  /* buffert som visas */

#define VGA_WORD_WRITES   1   /* 0 = en pixel per skrivning, 1 = fyra pixlar per skrivning */

/* Vi ritar samma bild i BÅDA buffertarna och byter aldrig buffert. Då spelar det
   ingen roll vilken buffert skärmen visar. Bytet var opålitligt på EXPO-kortet.
   render ritar bara om det som ändras, så inget behöver suddas och inget flimrar. */
extern int render_full_always;   /* render.c: under benchmarken ritas bara i den dolda bufferten */

static volatile unsigned char *buf_a, *buf_b;

/* Fyller en redan klippt rektangel i en buffert */
static void fill(volatile unsigned char *buf, int x0, int y0, int x1, int y1, unsigned char color) {
  volatile unsigned char *row = buf + y0 * SCREEN_W;    /* första raden */
  for (int r = y0; r < y1; r++) {
#if VGA_WORD_WRITES
    int c = x0;
    while (c < x1 && (c & 3)) row[c++] = color;          /* fram till en 4-gräns */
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

/* Fyller en rektangel med en färg. Delar utanför skärmen klipps bort. */
void vga_fill_rect(int x, int y, int w, int h, unsigned char color) {
  int x0 = x < 0 ? 0 : x;
  int y0 = y < 0 ? 0 : y;
  int x1 = x + w > SCREEN_W ? SCREEN_W : x + w;
  int y1 = y + h > SCREEN_H ? SCREEN_H : y + h;
  if (x0 >= x1 || y0 >= y1) return;                      /* inget syns */
  if (render_full_always) {               /* benchmark: rita bara i den dolda bufferten, */
    fill(buf_b, x0, y0, x1, y1, color);   /* så skärmen står still i stället för att flimra */
    return;
  }
  fill(buf_a, x0, y0, x1, y1, color);
  fill(buf_b, x0, y0, x1, y1, color);
}

/* hela skärmen är bara en stor rektangel */
void vga_clear(unsigned char color) {
  vga_fill_rect(0, 0, SCREEN_W, SCREEN_H, color);
}

/* buf_a = bufferten som visas nu, buf_b = den andra. Båda töms. */
void vga_init(void) {
  unsigned int front = *DMA_BUFFER;
  buf_a = (volatile unsigned char *)(front == VGA_BUFFER1 ? VGA_BUFFER1 : VGA_BUFFER0);
  buf_b = (volatile unsigned char *)(front == VGA_BUFFER1 ? VGA_BUFFER0 : VGA_BUFFER1);
  vga_clear(COLOR_BG);
}

/* Inget byte behövs: båda buffertarna har redan samma bild. */
void vga_swap(void) {}

/* Skärmen som text via UART */
void vga_dump_ascii(void) {}
