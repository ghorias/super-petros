/* level.c - spelbanan: plattformar, mynt, utgång och startläge
 * Författare: Mikael Edvardsen Blomé
 * Bandata från arbetsplanen. */

#include "game.h"

static const Rect level_platforms[] = {
    {   0, 228,  90, 6 },   /* 0: start, nere till vänster */
    { 120, 200,  60, 6 },   /* 1 */
    { 220, 172,  70, 6 },   /* 2 */
    { 120, 144,  60, 6 },   /* 3 */
    {  20, 116,  70, 6 },   /* 4 */
    { 120,  88,  60, 6 },   /* 5 */
    { 220,  60, 100, 6 },   /* 6: utgångens plattform */
};

static const Rect level_coins[] = {
    {  42, 214, 6, 6 }, { 147, 186, 6, 6 }, { 252, 158, 6, 6 }, { 147, 130, 6, 6 },
    {  52, 102, 6, 6 }, { 147,  74, 6, 6 }, { 267,  46, 6, 6 },
    {  30,  84, 6, 6 },     /* 7: i luften, hoppa från plattform 4 */
};

static const Rect level_exit = { 300, 44, 12, 16 };

#define START_X 10    /* Petros start i pixlar, stående på plattform 0 */
#define START_Y 216
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))   /* antal element i en array */

/* Författare: Mikael Edvardsen Blomé  */
void level_load(Game *g) {
    g->platforms = level_platforms;
    g->num_platforms = COUNT(level_platforms);

    g->num_coins = COUNT(level_coins);
    for (int i = 0; i < g->num_coins; i++) {
        g->coins[i].rect = level_coins[i];
        g->coins[i].taken = 0;
    }

    g->exit = level_exit;

    g->player.x = TO_FP(START_X);
    g->player.y = TO_FP(START_Y);
    g->player.vx = 0;
    g->player.vy = 0;
    g->player.on_ground = 0;
}