/* Adler-32 and Fletcher-16 checksums of uint8 data, one per block and one over the whole buffer
   (length and block size from globals). Per-byte modulo version checked against a deferred-modulo
   version that reduces only every 256 bytes. */
#include <stdint.h>

#define MAXN 2048
#define MAXB 16

uint8_t g_d[MAXN];
uint32_t g_adl[MAXB + 1];
uint16_t g_fl[MAXB + 1];
uint32_t g_radl[MAXB + 1];
uint16_t g_rfl[MAXB + 1];
int g_n;
int g_blk;
int32_t g_checksum;

static void init(void)
{
    uint32_t s = 12345u;
    for (int i = 0; i < g_n; i++) {
        s = s * 1103515245u + 12345u;
        g_d[i] = (uint8_t)(s >> 16);
    }
}

static void sums(const uint8_t *p, int len, uint32_t *adl, uint16_t *fl)
{
    uint32_t a = 1, b = 0;
    uint32_t f1 = 0, f2 = 0;
    for (int i = 0; i < len; i++) {
        a = (a + p[i]) % 65521u;
        b = (b + a) % 65521u;
        f1 = (f1 + p[i]) % 255u;
        f2 = (f2 + f1) % 255u;
    }
    *adl = (b << 16) | a;
    *fl = (uint16_t)((f2 << 8) | f1);
}

static void ref_sums(const uint8_t *p, int len, uint32_t *adl, uint16_t *fl)
{
    uint32_t a = 1, b = 0, f1 = 0, f2 = 0;
    int left = len;
    while (left > 0) {
        int chunk = left < 256 ? left : 256;
        left -= chunk;
        while (chunk > 0) {
            a += *p;
            b += a;
            f1 += *p;
            f2 += f1;
            p++;
            chunk--;
        }
        a %= 65521u;
        b %= 65521u;
        f1 %= 255u;
        f2 %= 255u;
    }
    *adl = (b << 16) | a;
    *fl = (uint16_t)((f2 << 8) | f1);
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 2000;
    g_blk = 250;
    init();
    int nb = g_n / g_blk;
    for (int k = 0; k < nb; k++)
        sums(&g_d[k * g_blk], g_blk, &g_adl[k], &g_fl[k]);
    sums(g_d, g_n, &g_adl[nb], &g_fl[nb]);
    for (int k = 0; k < nb; k++)
        ref_sums(g_d + k * g_blk, g_blk, &g_radl[k], &g_rfl[k]);
    ref_sums(g_d, g_n, &g_radl[nb], &g_rfl[nb]);
    uint32_t cs = 0;
    for (int k = 0; k <= nb; k++)
        cs ^= g_adl[k] + g_fl[k];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    for (int k = 0; k <= nb; k++) {
        if (g_adl[k] != g_radl[k])
            return 1 + k;
        if (g_fl[k] != g_rfl[k])
            return 30 + k;
    }
        /* KERNEL END */
return 0;
}
