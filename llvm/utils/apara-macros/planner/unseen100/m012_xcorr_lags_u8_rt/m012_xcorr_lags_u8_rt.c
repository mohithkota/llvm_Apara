/* Cross-correlation of two uint8 signals over lags -L..L: r[lag] = sum_i x[i] * y[i + lag] (valid i only).
   Length and lag range set at run time; reference visits every (i, j) pair and bins products by j - i. */
#include <stdint.h>

#define MAXN 64
#define MAXL 8

int g_n, g_lag;
uint8_t x[MAXN];
uint8_t y[MAXN];
uint32_t r[2 * MAXL + 1];
uint32_t rr[2 * MAXL + 1];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++) {
        x[i] = (uint8_t)((i * 37 + 11) % 256);
        y[i] = (uint8_t)((i * i * 3 + i * 5 + 1) % 251);
    }
}

static void xcorr(int n, int L)
{
    for (int lag = -L; lag <= L; lag++) {
        int lo = lag < 0 ? -lag : 0;
        int hi = lag > 0 ? n - lag : n;
        uint32_t acc = 0;
        for (int i = lo; i < hi; i++)
            acc += (uint32_t)x[i] * y[i + lag];
        r[lag + L] = acc;
    }
}

static void reference(int n, int L)
{
    for (int d = 0; d <= 2 * L; d++)
        rr[d] = 0;
    for (int j = 0; j < n; j++)
        for (int i = 0; i < n; i++) {
            int d = j - i;
            if (d >= -L && d <= L)
                rr[d + L] += (uint32_t)x[i] * (uint32_t)y[j];
        }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 53;
    g_lag = 7;
    init();
    xcorr(g_n, g_lag);
    reference(g_n, g_lag);
    uint32_t cs = 0;
    for (int d = 0; d <= 2 * g_lag; d++) {
        if (r[d] != rr[d])
            return 14;
        cs = cs * 131u + r[d];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
