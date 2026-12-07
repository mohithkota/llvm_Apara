/* Per-channel integer mean and variance of int16 activations x[c][n]:
   mean = sum/N (truncating), var = sum((x-mean)^2)/N. Two-pass; reference uses a one-pass
   sum / sum-of-squares expansion. Channel count and length from globals. */
#include <stdint.h>

#define MAXC 8
#define MAXN 64

int g_c;
int g_n;
int16_t X[MAXC][MAXN];
int32_t Mean[MAXC], Var[MAXC];
int32_t MeanR[MAXC], VarR[MAXC];
int32_t g_checksum;

static void stats_two_pass(void)
{
    for (int c = 0; c < g_c; c++) {
        int32_t s = 0;
        for (int n = 0; n < g_n; n++)
            s += X[c][n];
        int32_t m = s / g_n;
        int32_t v = 0;
        for (int n = 0; n < g_n; n++) {
            int32_t d = X[c][n] - m;
            v += d * d;
        }
        Mean[c] = m;
        Var[c] = v / g_n;
    }
}

static void stats_one_pass(void)
{
    int32_t sum[MAXC], sq[MAXC];
    for (int c = 0; c < g_c; c++) { sum[c] = 0; sq[c] = 0; }
    int n = 0;
    while (n < g_n) {
        for (int c = g_c - 1; c >= 0; c--) {
            int32_t x = X[c][n];
            sum[c] += x;
            sq[c] += x * x;
        }
        n++;
    }
    for (int c = 0; c < g_c; c++) {
        int32_t m = sum[c] / g_n;
        /* sum (x-m)^2 = sq - 2 m sum + N m^2 exactly */
        int32_t centred = sq[c] - 2 * m * sum[c] + g_n * m * m;
        MeanR[c] = m;
        VarR[c] = centred / g_n;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_c = 7;
    g_n = 50;
    for (int c = 0; c < MAXC; c++)
        for (int n = 0; n < MAXN; n++)
            X[c][n] = (int16_t)((c * 97 + n * 61 + 31) % 401 - 200 + c * 25);
    stats_two_pass();
    stats_one_pass();
    uint32_t cs = 0;
    for (int c = 0; c < g_c; c++) {
        if (Mean[c] != MeanR[c]) return 1;
        if (Var[c] != VarR[c]) return 2;
        cs = cs * 31u + (uint32_t)Mean[c];
        cs = cs * 31u + (uint32_t)Var[c];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
