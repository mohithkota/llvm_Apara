/* Population count of uint32 words with the clear-lowest-set-bit loop, a histogram of the counts
   and the total (word count from a global). Checked against the SWAR bit-sum formula. */
#include <stdint.h>

#define MAXN 1024

uint32_t g_x[MAXN];
uint8_t g_pc[MAXN];
int32_t g_hist[33];
int32_t g_rhist[33];
int32_t g_total;
int g_n;
int32_t g_checksum;

static void init(void)
{
    uint32_t s = 0x9E3779B9u;
    for (int i = 0; i < g_n; i++) {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        uint32_t v = s;
        if (i % 5 == 1)
            v &= 0x0F0F00FFu;
        if (i % 7 == 3)
            v |= 0xFFFF0000u;
        g_x[i] = v;
    }
}

static void compute(void)
{
    for (int b = 0; b <= 32; b++)
        g_hist[b] = 0;
    int32_t total = 0;
    for (int i = 0; i < g_n; i++) {
        uint32_t v = g_x[i];
        int c = 0;
        while (v) {
            v &= v - 1;
            c++;
        }
        g_pc[i] = (uint8_t)c;
        g_hist[c]++;
        total += c;
    }
    g_total = total;
}

static int check(void)
{
    int b = 0;
    while (b <= 32)
        g_rhist[b++] = 0;
    int32_t total = 0;
    int i = g_n;
    while (i-- > 0) {
        uint32_t v = g_x[i];
        v = v - ((v >> 1) & 0x55555555u);
        v = (v & 0x33333333u) + ((v >> 2) & 0x33333333u);
        v = (v + (v >> 4)) & 0x0F0F0F0Fu;
        uint32_t c = (v * 0x01010101u) >> 24;
        if (c != g_pc[i])
            return 1;
        g_rhist[c]++;
        total += (int32_t)c;
    }
    if (total != g_total)
        return 2;
    for (b = 0; b <= 32; b++)
        if (g_rhist[b] != g_hist[b])
            return 3;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 1000;
    init();
    compute();
    int32_t cs = g_total;
    for (int b = 0; b <= 32; b++)
        cs += g_hist[b] * (b + 1);
    g_checksum = cs;
        /* KERNEL END */
return check();
}
