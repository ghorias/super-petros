/* render.c – ritar banan, mynten och Petros.
   Författare: Kristian Gharios */
#include "game.h"

/* 1 = rita om hela skärmen varje frame. Benchmarken sätter den, så att den
   mäter samma arbete som i rapporten. */
int render_full_always = 0;

static int imin(int a, int b) { return a < b ? a : b; }
static int imax(int a, int b) { return a > b ? a : b; }

/* Suddar de delar av o (gamla Petros) som INTE täcks av n (nya Petros).
   Pixlar där Petros står kvar suddas aldrig, så han blinkar inte. */
static void erase_except(Rect o, Rect n) {
  int ob = o.y + o.h, nb = n.y + n.h;          /* underkanter */
  int orr = o.x + o.w, nr = n.x + n.w;         /* högerkanter */
  if (n.y > o.y)                               /* remsa ovanför nya Petros */
    vga_fill_rect(o.x, o.y, o.w, imin(n.y, ob) - o.y, COLOR_BG);
  if (nb < ob) {                               /* remsa under nya Petros */
    int y = imax(o.y, nb);
    vga_fill_rect(o.x, y, o.w, ob - y, COLOR_BG);
  }
  int y0 = imax(o.y, n.y), y1 = imin(ob, nb);  /* rader där båda finns */
  if (y1 > y0) {
    if (n.x > o.x)                             /* remsa till vänster */
      vga_fill_rect(o.x, y0, imin(n.x, orr) - o.x, y1 - y0, COLOR_BG);
    if (nr < orr) {                            /* remsa till höger */
      int x = imax(o.x, nr);
      vga_fill_rect(x, y0, orr - x, y1 - y0, COLOR_BG);
    }
  }
}

/* Ritar bara om det som ändras. Plattformar, mynt och utgång suddas aldrig,
   så de kan inte flimra. Hela skärmen ritas bara om när läget byts. */
void render(const Game *g) {
  static int last_state = -1;     /* läget förra framen */
  static int full = 0;            /* 1 = rita om hela skärmen */
  static Rect old;                /* Petros förra position */
  static int shown[MAX_COINS];    /* 1 = myntet syns på skärmen */

  if ((int)g->state != last_state) { full = 1; last_state = g->state; }

  if (g->state == STATE_WIN)  { vga_clear(COLOR_WIN);  return; }
  if (g->state == STATE_LOSE) { vga_clear(COLOR_LOSE); return; }

  Rect pr = player_rect(&g->player);
  int all = full || render_full_always;

  if (all) {
    vga_clear(COLOR_BG);                       /* hela skärmen, bara när läget byts */
    full = 0;
  } else {
    vga_fill_rect(pr.x, pr.y, PLAYER_W, PLAYER_H, COLOR_PLAYER);  /* rita nya Petros först */
    erase_except(old, pr);                     /* sudda sedan bara där han inte är längre */
  }

  /* mynt: rita de som finns kvar, sudda ett taget mynt en gång */
  for (int i = 0; i < g->num_coins; i++) {
    Rect c = g->coins[i].rect;
    if (!g->coins[i].taken) {
      vga_fill_rect(c.x, c.y, c.w, c.h, COLOR_COIN);
      shown[i] = 1;
    } else if (shown[i]) {
      vga_fill_rect(c.x, c.y, c.w, c.h, COLOR_BG);
      shown[i] = 0;
    }
  }

  vga_fill_rect(g->exit.x, g->exit.y, g->exit.w, g->exit.h,   /* utgången: röd eller grön */
                g->exit_open ? COLOR_EXIT_OPEN : COLOR_EXIT_CLOSED);

  /* plattformar: alla vid omritning, annars bara de som gamla Petros kan ha suddat */
  for (int i = 0; i < g->num_platforms; i++) {
    Rect p = g->platforms[i];
    if (all || rect_overlap(p, old))
      vga_fill_rect(p.x, p.y, p.w, p.h, COLOR_PLATFORM);
  }

  vga_fill_rect(pr.x, pr.y, PLAYER_W, PLAYER_H, COLOR_PLAYER);  /* Petros sist, överst */
  old = pr;
}
