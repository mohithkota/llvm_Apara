/* Levenshtein edit distance for several pairs of byte strings (sizes from globals).
   Full (n+1)x(m+1) table DP, checked against a two-row rolling DP written with while loops. */
#include <stdint.h>

#define MAXL 48
#define NPAIR 6
#define W (MAXL + 1)

uint8_t g_sa[NPAIR][MAXL];
uint8_t g_sb[NPAIR][MAXL];
int16_t g_dp[W * W];
int16_t g_row0[W];
int16_t g_row1[W];
int32_t g_dist[NPAIR];
int32_t g_ref[NPAIR];
int g_la;
int g_lb;
int32_t g_checksum;

static int min3(int a, int b, int c)
{
    int m = a < b ? a : b;
    return m < c ? m : c;
}

static void init(void)
{
    for (int p = 0; p < NPAIR; p++) {
        for (int i = 0; i < MAXL; i++) {
            g_sa[p][i] = (uint8_t)('a' + (i * 7 + p * 3 + 1) % 5);
            g_sb[p][i] = (uint8_t)('a' + (i * 5 + p * 11 + (i >> 2)) % 5);
        }
    }
}

static void compute(void)
{
    int la = g_la, lb = g_lb;
    for (int p = 0; p < NPAIR; p++) {
        for (int j = 0; j <= lb; j++)
            g_dp[j] = (int16_t)j;
        for (int i = 1; i <= la; i++) {
            g_dp[i * W] = (int16_t)i;
            for (int j = 1; j <= lb; j++) {
                int cost = g_sa[p][i - 1] != g_sb[p][j - 1];
                g_dp[i * W + j] = (int16_t)min3(g_dp[(i - 1) * W + j] + 1,
                                                g_dp[i * W + j - 1] + 1,
                                                g_dp[(i - 1) * W + j - 1] + cost);
            }
        }
        g_dist[p] = g_dp[la * W + lb];
    }
}

static void reference(void)
{
    int p = 0;
    while (p < NPAIR) {
        int16_t *prev = g_row0;
        int16_t *cur = g_row1;
        int j = 0;
        while (j <= g_lb) {
            prev[j] = (int16_t)j;
            j++;
        }
        int i = 0;
        while (i < g_la) {
            cur[0] = (int16_t)(i + 1);
            j = 0;
            while (j < g_lb) {
                int best = prev[j] + (g_sa[p][i] == g_sb[p][j] ? 0 : 1);
                if (prev[j + 1] + 1 < best)
                    best = prev[j + 1] + 1;
                if (cur[j] + 1 < best)
                    best = cur[j] + 1;
                cur[j + 1] = (int16_t)best;
                j++;
            }
            int16_t *t = prev;
            prev = cur;
            cur = t;
            i++;
        }
        g_ref[p] = prev[g_lb];
        p++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_la = 41;
    g_lb = 29;
    init();
    compute();
    reference();
    int32_t cs = 0;
    for (int p = 0; p < NPAIR; p++)
        cs += g_dist[p] * (p + 1);
    g_checksum = cs;
    for (int p = 0; p < NPAIR; p++)
        if (g_dist[p] != g_ref[p])
            return 1 + p;
        /* KERNEL END */
return 0;
}
