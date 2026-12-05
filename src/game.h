/* game.h gemensamt gränssnitt för Super Petros.
   Författare: Kristian Gharios och Mikael Edvardsen Blomé.
   Ändras bara när båda är överens. */
#ifndef GAME_H
#define GAME_H

/* Skärm och takt */
#define SCREEN_W     320
#define SCREEN_H     240
#define FPS          60
#define BENCH_FRAMES 600

/* Fixpunkt: 1 pixel = 256 enheter */
#define FP_SHIFT   8
#define TO_FP(px)  ((px) << FP_SHIFT)
#define FROM_FP(v) ((v) >> FP_SHIFT)

/* Spelregler (Mikael finjusterar) */
#define PLAYER_W       8
#define PLAYER_H       12
#define MOVE_SPEED     384        /* 1,5 px per frame */
#define GRAVITY        40
#define JUMP_SPEED     (-900)     /* hopp på ungefär 38 px */
#define MAX_FALL_SPEED 1024       /* 4 px per frame */
#define COIN_SIZE      6
#define MAX_PLATFORMS  16
#define MAX_COINS      10
#define GAME_TIME_S    60

/* Färger, 8 bitar per pixel (troligen RRRGGGBB, Kristian verifierar) */
#define COLOR_BG          0x02
#define COLOR_PLATFORM    0x92
#define COLOR_PLAYER      0xF0
#define COLOR_COIN        0xFC
#define COLOR_EXIT_CLOSED 0x80
#define COLOR_EXIT_OPEN   0x1C
#define COLOR_WIN         0x1C
#define COLOR_LOSE        0xE0

typedef struct { int x, y, w, h; } Rect;   /* pixlar */

typedef struct {
  int x, y;       /* position i fixpunkt */
  int vx, vy;     /* hastighet i fixpunkt, positiv vy = nedåt */
  int on_ground;
} Player;

typedef struct { Rect rect; int taken; } Coin;

typedef enum { STATE_START, STATE_PLAYING, STATE_WIN, STATE_LOSE } GameState;

typedef struct {
  int left;       /* SW0 uppe */
  int right;      /* SW1 uppe */
  int jump;       /* KEY1 trycktes ned denna frame */
  int start;      /* SW9 slogs om denna frame */
  int benchmark;  /* SW8 uppe */
  int dump;       /* SW7 slogs upp denna frame */
} Input;

typedef struct {
  GameState   state;
  Player      player;
  const Rect *platforms;
  int         num_platforms;
  Coin        coins[MAX_COINS];
  int         num_coins;
  int         coins_taken;
  Rect        exit;
  int         exit_open;
  int         frames_left;
} Game;

typedef struct {
  unsigned cycles, instret, mem_instr;
  unsigned icache_miss, dcache_miss, icache_stall, dcache_stall;
  unsigned hazard_stall, alu_stall;
} PerfCounters;

/* Mikael */
void level_load(Game *g);
int  rect_overlap(Rect a, Rect b);
Rect player_rect(const Player *p);
void physics_update(Game *g, const Input *in);
void game_init(Game *g);
void game_update(Game *g, const Input *in);
void bench_input(int frame, Input *in);
void bench_run(Game *g);

/* Kristian */
void input_read(Input *in);
void vga_init(void);
void vga_clear(unsigned char color);
void vga_fill_rect(int x, int y, int w, int h, unsigned char color);
void vga_swap(void);
void vga_dump_ascii(void);
void render(const Game *g);
void status_update(const Game *g);
void perf_reset(void);
void perf_read(PerfCounters *pc);
void perf_add(PerfCounters *sum, const PerfCounters *pc);
void perf_print(char *label, const PerfCounters *pc);

#endif