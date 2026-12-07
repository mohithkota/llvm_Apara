/* Moving averages over a uint16 signal: sliding-window mean of width W (running sum) and an
   exponential moving average in Q8 with alpha = 1/8, ema = (7*ema + 256*x)/8.
   Signal length and window width from globals. */
#include <stdint.h>

#define MAXN 1024

int g_n;
int g_w;
uint16_t Sig[MAXN];
uint16_t Sma[MAXN];
uint32_t Ema[MAXN];
uint16_t SmaR[MAXN];
uint32_t EmaR[MAXN];
int32_t g_checksum;

static void averages(void)
{
    uint32_t run = 0;
    for (int i = 0; i < g_n; i++) {
        run += Sig[i];
        if (i >= g_w) run -= Sig[i - g_w];
        int cnt = i + 1 < g_w ? i + 1 : g_w;
        Sma[i] = (uint16_t)(run / (uint32_t)cnt);
    }
    int32_t e = (int32_t)Sig[0] * 256;
    for (int i = 0; i < g_n; i++) {
        e = (7 * e + 256 * (int32_t)Sig[i]) / 8;
        Ema[i] = (uint32_t)e;
    }
}

static int32_t floor_div8(int32_t d)
{
    return d >= 0 ? d / 8 : -((-d + 7) / 8);
}

static void reference(void)
{
    for (int i = g_n - 1; i >= 0; i--) {
        int lo = i - g_w + 1;
        if (lo < 0) lo = 0;
        uint32_t s = 0;
        int k = lo;
        while (k <= i) s += Sig[k++];
        SmaR[i] = (uint16_t)(s / (uint32_t)(i - lo + 1));
    }
    int32_t e = Sig[0] << 8;
    int i = 0;
    while (i < g_n) {
        int32_t d = ((int32_t)Sig[i] << 8) - e;
        e = e + floor_div8(d);
        EmaR[i] = (uint32_t)e;
        i++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 900;
    g_w = 9;
    for (int i = 0; i < MAXN; i++)
        Sig[i] = (uint16_t)((i * 613 + 71) % 4001 + (i % 50) * 30);
    averages();
    reference();
    uint32_t cs = 0;
    for (int i = 0; i < g_n; i++) {
        if (Sma[i] != SmaR[i]) return 1;
        if (Ema[i] != EmaR[i]) return 2;
        cs = cs * 31u + Sma[i];
        cs = cs * 31u + Ema[i];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
