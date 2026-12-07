/* Histogram of uint8 activations into 32 bins (value / 8), cumulative histogram, and the
   99th-percentile bin (first bin whose cumulative count reaches n*99/100). Length from a global. */
#include <stdint.h>

#define MAXN 2048
#define BINS 32

int g_n;
uint8_t Act[MAXN];
uint16_t Hist[BINS];
uint16_t Cum[BINS];
uint16_t HistR[BINS];
int32_t P99Bin, P99BinR;
int32_t g_checksum;

static void histogram(void)
{
    for (int b = 0; b < BINS; b++) Hist[b] = 0;
    for (int i = 0; i < g_n; i++)
        Hist[Act[i] >> 3]++;
    uint16_t run = 0;
    for (int b = 0; b < BINS; b++) {
        run = (uint16_t)(run + Hist[b]);
        Cum[b] = run;
    }
    int32_t target = g_n * 99 / 100;
    P99Bin = BINS - 1;
    for (int b = 0; b < BINS; b++)
        if (Cum[b] >= target) { P99Bin = b; break; }
}

static int reference(void)
{
    for (int b = 0; b < BINS; b++) {
        int lo = b * 8, hi = lo + 7;
        uint16_t cnt = 0;
        int i = 0;
        while (i < g_n) {
            if (Act[i] >= lo && Act[i] <= hi) cnt++;
            i++;
        }
        HistR[b] = cnt;
    }
    int32_t target = g_n * 99 / 100;
    int32_t above = g_n;   /* count of elements in bins >= b */
    P99BinR = 0;
    for (int b = BINS - 1; b >= 0; b--) {
        int32_t cum_b = above;   /* cumulative count through bin b */
        if (cum_b >= target) P99BinR = b;
        above -= HistR[b];
        if (Cum[b] != cum_b) return 5;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 1500;
    for (int i = 0; i < MAXN; i++) {
        int32_t a = (i * 89 + 7) % 211 - 60;   /* skewed: many zeros after ReLU */
        if (a < 0) a = 0;
        Act[i] = (uint8_t)(a + (i % 7 == 0 ? 40 : 0));
    }
    histogram();
    int rc = reference();
    if (rc) return rc;
    uint32_t cs = 0;
    for (int b = 0; b < BINS; b++) {
        if (Hist[b] != HistR[b]) return 1;
        cs = cs * 31u + Hist[b];
    }
    if (P99Bin != P99BinR) return 2;
    cs = cs * 31u + (uint32_t)P99Bin;
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
