/* bench.c - benchmarkläget för prestandaanalysen (SW8)
 * Författare: Mikael Edvardsen Blomé */

#include "game.h"

extern int render_full_always;   /* render.c */
extern volatile int frame_ready;  /* main.c: sätts av timern 60 ggr/s */

/* Inspelad körning som klarar banan: {startframe, left, right, jump} */
static const int bench_script[][4] = {
    {   0, 0, 1, 0 }, {  48, 0, 1, 1 }, { 108, 0, 1, 1 }, { 162, 1, 0, 0 },
    { 186, 1, 0, 1 }, { 252, 1, 0, 1 }, { 300, 1, 0, 1 }, { 312, 0, 1, 0 },
    { 348, 0, 1, 1 }, { 408, 0, 1, 1 },
};
#define SCRIPT_ROWS (int)(sizeof(bench_script) / sizeof(bench_script[0]))

/* Förinspelad inmatning: samma frame ger alltid samma inmatning */
void bench_input(int frame, Input *in) {
    in->left = in->right = in->jump = 0;
    in->start = in->benchmark = in->dump = 0;
    for (int r = 0; r < SCRIPT_ROWS; r++) {
        if (bench_script[r][0] <= frame) {
            in->left  = bench_script[r][1];
            in->right = bench_script[r][2];
            in->jump  = bench_script[r][3] && bench_script[r][0] == frame;
        }
    }
}

/* Kör BENCH_FRAMES frames och mäter game_update och render var för sig */
void bench_run(Game *g) {
    PerfCounters update_sum = {0}, render_sum = {0}, pc;
    Input in;

    /* 1. Visa körningen på skärmen i vanlig fart, 60 bilder/s (mäts inte) */
    game_init(g);
    g->state = STATE_PLAYING;
    for (int frame = 0; frame < BENCH_FRAMES; frame++) {
        while (!frame_ready) ;           /* vänta på timern, som i spelet */
        frame_ready = 0;
        bench_input(frame, &in);
        game_update(g, &in);
        render(g);
        status_update(g);
    }

    /* 2. Mät samma körning i full fart, som i rapporten.
          Ritas i den dolda bufferten, så skärmen står still under tiden. */
    game_init(g);
    g->state = STATE_PLAYING;
    render_full_always = 1;          /* mät hela ritningen, som i rapporten */

    for (int frame = 0; frame < BENCH_FRAMES; frame++) {
        bench_input(frame, &in);

        /* Mät spellogiken */
        perf_reset();
        game_update(g, &in);
        perf_read(&pc);
        perf_add(&update_sum, &pc);

        /* Mät ritningen */
        perf_reset();
        render(g);
        perf_read(&pc);
        perf_add(&render_sum, &pc);
    }

    render_full_always = 0;

    perf_print("update", &update_sum);
    perf_print("render", &render_sum);
}