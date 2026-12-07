/* Vector-matrix product y[j] = sum_i x[i] * W[i][j] on uint8 data with uint32 accumulation.
   Lengths set at run time (37 inputs, 24 outputs); reference uses row-broadcast (i-outer) order. */
#include <stdint.h>

#define MAXN 40
#define MAXM 32

int g_n, g_m;
uint8_t x[MAXN];
uint8_t W[MAXN][MAXM];
uint32_t y[MAXM];
uint32_t yr[MAXM];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++) {
        x[i] = (uint8_t)((i * 97 + 31) % 256);
        for (int j = 0; j < g_m; j++)
            W[i][j] = (uint8_t)((i * 11 + j * 83 + 7) % 253);
    }
}

static void vecmat(int n, int m)
{
    for (int j = 0; j < m; j++) {
        uint32_t acc = 0;
        for (int i = 0; i < n; i++)
            acc += (uint32_t)x[i] * W[i][j];
        y[j] = acc;
    }
}

static void reference(int n, int m)
{
    int j = 0;
    while (j < m)
        yr[j++] = 0;
    for (int i = 0; i < n; i++) {
        const uint8_t *row = W[i];
        uint32_t xi = x[i];
        for (j = 0; j < m; j++)
            yr[j] += xi * row[j];
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 37;
    g_m = 24;
    init();
    vecmat(g_n, g_m);
    reference(g_n, g_m);
    uint32_t cs = 0;
    for (int j = 0; j < g_m; j++) {
        if (y[j] != yr[j])
            return 7;
        cs += y[j] * (uint32_t)(j + 1);
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
