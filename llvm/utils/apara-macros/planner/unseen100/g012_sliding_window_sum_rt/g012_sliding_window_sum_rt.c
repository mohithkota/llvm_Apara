/* Sliding-window sums and integer means of uint8 samples (length and window width from globals),
   with a count of windows above a threshold. Incremental add/subtract checked against direct sums. */
#include <stdint.h>

#define MAXN 1024

uint8_t g_x[MAXN];
uint16_t g_sum[MAXN];
uint8_t g_avg[MAXN];
int32_t g_above;
int g_n;
int g_w;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++)
        g_x[i] = (uint8_t)((i * 73 + 41) % 256 ^ (i >> 3));
}

static void compute(int thr)
{
    int nw = g_n - g_w + 1;
    uint32_t s = 0;
    for (int i = 0; i < g_w; i++)
        s += g_x[i];
    g_above = 0;
    for (int k = 0; k < nw; k++) {
        if (k > 0)
            s = s + g_x[k + g_w - 1] - g_x[k - 1];
        g_sum[k] = (uint16_t)s;
        g_avg[k] = (uint8_t)(s / (uint32_t)g_w);
        if (g_avg[k] > thr)
            g_above++;
    }
}

static int check(int thr)
{
    int nw = g_n - g_w + 1;
    int above = 0;
    int k = 0;
    while (k < nw) {
        uint32_t s = 0;
        int j = g_w;
        const uint8_t *p = &g_x[k];
        while (j > 0) {
            j--;
            s += p[j];
        }
        if (g_sum[k] != s)
            return 1;
        if (g_avg[k] != s / (uint32_t)g_w)
            return 2;
        above += (int)(s / (uint32_t)g_w) > thr;
        k++;
    }
    return above == g_above ? 0 : 3;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 999;
    g_w = 13;
    int thr = 140;
    init();
    compute(thr);
    int32_t cs = g_above;
    for (int k = 0; k + g_w <= g_n; k++)
        cs += g_sum[k] * (k % 5 + 1);
    g_checksum = cs;
        /* KERNEL END */
return check(thr);
}
