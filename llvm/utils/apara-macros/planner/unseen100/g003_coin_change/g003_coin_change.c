/* Coin change: number of ways (mod 2^32) and minimum coin count for every amount 0..AMAX.
   1-D coin-outer DP checked against a 2-D table over coin prefixes and an amount-outer min DP. */
#include <stdint.h>

#define NC 7
#define AMAX 400
#define INF 30000

uint16_t g_coin[NC];
uint32_t g_ways[AMAX + 1];
int16_t g_minc[AMAX + 1];
uint32_t g_tab[(NC + 1) * (AMAX + 1)];
int16_t g_rmin[AMAX + 1];
int32_t g_checksum;

static void init(void)
{
    /* coins 3, 5, 9, 11, 13, 17, 19 built by a formula */
    int c = 3;
    for (int i = 0; i < NC; i++) {
        g_coin[i] = (uint16_t)c;
        c += (i < 3) ? 2 + (i & 1) * 2 : 2 + ((i + 1) & 1) * 2;
    }
}

static void compute(void)
{
    for (int a = 0; a <= AMAX; a++) {
        g_ways[a] = 0;
        g_minc[a] = INF;
    }
    g_ways[0] = 1;
    g_minc[0] = 0;
    for (int k = 0; k < NC; k++) {
        int c = g_coin[k];
        for (int a = c; a <= AMAX; a++) {
            g_ways[a] += g_ways[a - c];
            if (g_minc[a - c] + 1 < g_minc[a])
                g_minc[a] = (int16_t)(g_minc[a - c] + 1);
        }
    }
}

static void reference(void)
{
    const int W = AMAX + 1;
    for (int a = 0; a < W; a++)
        g_tab[a] = (a == 0) ? 1u : 0u;
    for (int k = 1; k <= NC; k++) {
        int c = g_coin[k - 1];
        for (int a = 0; a < W; a++) {
            uint32_t v = g_tab[(k - 1) * W + a];
            if (a >= c)
                v += g_tab[k * W + a - c];
            g_tab[k * W + a] = v;
        }
    }
    /* min coins with the amount as the outer loop */
    g_rmin[0] = 0;
    int a = 1;
    while (a <= AMAX) {
        int best = INF;
        int k = NC - 1;
        while (k >= 0) {
            int c = g_coin[k];
            if (c <= a && g_rmin[a - c] != INF && g_rmin[a - c] + 1 < best)
                best = g_rmin[a - c] + 1;
            k--;
        }
        g_rmin[a] = (int16_t)best;
        a++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    compute();
    reference();
    uint32_t cs = 0;
    for (int a = 0; a <= AMAX; a++)
        cs = cs * 31u + g_ways[a] + (uint32_t)g_minc[a];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    for (int a = 0; a <= AMAX; a++) {
        if (g_ways[a] != g_tab[NC * (AMAX + 1) + a])
            return 1;
        if (g_minc[a] != g_rmin[a])
            return 2;
    }
        /* KERNEL END */
return 0;
}
