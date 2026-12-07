/* 0/1 knapsack: best value for every capacity 0..cap (item count and capacity from globals).
   One-array downward-capacity DP, checked against a two-row (previous/current item) DP. */
#include <stdint.h>

#define MAXN 32
#define MAXCAP 320

uint16_t g_w[MAXN];
uint16_t g_v[MAXN];
int32_t g_best[MAXCAP + 1];
int32_t g_prev[MAXCAP + 1];
int32_t g_cur[MAXCAP + 1];
int g_n;
int g_cap;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < MAXN; i++) {
        g_w[i] = (uint16_t)(3 + (i * 37 + 11) % 41);
        g_v[i] = (uint16_t)(10 + (i * 53 + 7) % 97);
    }
}

static void compute(void)
{
    for (int c = 0; c <= g_cap; c++)
        g_best[c] = 0;
    for (int i = 0; i < g_n; i++) {
        int w = g_w[i];
        int32_t v = g_v[i];
        for (int c = g_cap; c >= w; c--) {
            int32_t t = g_best[c - w] + v;
            if (t > g_best[c])
                g_best[c] = t;
        }
    }
}

static void reference(void)
{
    int32_t *prev = g_prev;
    int32_t *cur = g_cur;
    int c = 0;
    while (c <= g_cap) {
        prev[c] = 0;
        c++;
    }
    int i = 0;
    while (i < g_n) {
        c = 0;
        while (c <= g_cap) {
            int32_t keep = prev[c];
            if (c >= g_w[i]) {
                int32_t take = prev[c - g_w[i]] + g_v[i];
                cur[c] = take > keep ? take : keep;
            } else {
                cur[c] = keep;
            }
            c++;
        }
        int32_t *t = prev;
        prev = cur;
        cur = t;
        i++;
    }
    /* result ends up in prev; copy into g_prev if needed */
    if (prev != g_prev) {
        for (c = 0; c <= g_cap; c++)
            g_prev[c] = prev[c];
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 23;
    g_cap = 300;
    init();
    compute();
    reference();
    int32_t cs = 0;
    for (int c = 0; c <= g_cap; c++)
        cs += g_best[c] ^ c;
    g_checksum = cs;
    for (int c = 0; c <= g_cap; c++)
        if (g_best[c] != g_prev[c])
            return 1 + c % 100;
        /* KERNEL END */
return 0;
}
