/* Per-word bit statistics over 256 input uint32 words: popcount, parity, bit reversal and
   leading-zero count; checked against plain bit-by-bit loops. */
#include <stdint.h>

#define N 256

uint32_t g_w[N];

uint8_t g_pop[N];
uint8_t g_par[N];
uint32_t g_rev[N];
uint8_t g_clz[N];
uint32_t g_totalpop;
uint8_t g_rpop[N];
uint8_t g_rpar[N];
uint32_t g_rrev[N];
uint8_t g_rclz[N];
int32_t g_checksum;

int main(void)
{
/* KERNEL BEGIN */
    uint32_t total = 0;
    for (int32_t i = 0; i < N; i++) {
        uint32_t x = g_w[i];
        uint32_t p = x - ((x >> 1) & 0x55555555u);
        p = (p & 0x33333333u) + ((p >> 2) & 0x33333333u);
        p = (p + (p >> 4)) & 0x0F0F0F0Fu;
        p = (p * 0x01010101u) >> 24;
        g_pop[i] = (uint8_t)p;
        total += p;

        uint32_t y = x ^ (x >> 16);
        y ^= y >> 8;
        y ^= y >> 4;
        y ^= y >> 2;
        y ^= y >> 1;
        g_par[i] = (uint8_t)(y & 1u);

        uint32_t v = x;
        v = ((v >> 1) & 0x55555555u) | ((v & 0x55555555u) << 1);
        v = ((v >> 2) & 0x33333333u) | ((v & 0x33333333u) << 2);
        v = ((v >> 4) & 0x0F0F0F0Fu) | ((v & 0x0F0F0F0Fu) << 4);
        v = ((v >> 8) & 0x00FF00FFu) | ((v & 0x00FF00FFu) << 8);
        v = (v >> 16) | (v << 16);
        g_rev[i] = v;

        uint32_t n = 0;
        uint32_t z = x;
        if (z == 0) {
            n = 32;
        } else {
            if ((z & 0xFFFF0000u) == 0) { n += 16; z <<= 16; }
            if ((z & 0xFF000000u) == 0) { n += 8; z <<= 8; }
            if ((z & 0xF0000000u) == 0) { n += 4; z <<= 4; }
            if ((z & 0xC0000000u) == 0) { n += 2; z <<= 2; }
            if ((z & 0x80000000u) == 0) { n += 1; }
        }
        g_clz[i] = (uint8_t)n;
    }
    g_totalpop = total;
/* KERNEL END */

    /* reference: one bit at a time, words walked from the end */
    uint32_t rtotal = 0;
    int32_t i = N;
    while (i > 0) {
        i--;
        uint32_t x = g_w[i];
        uint32_t cnt = 0;
        uint32_t rv = 0;
        int32_t lead = -1;
        for (int32_t b = 31; b >= 0; b--) {
            uint32_t bit = (x >> b) & 1u;
            cnt += bit;
            rv |= bit << (31 - b);
            if (bit && lead < 0)
                lead = 31 - b;
        }
        g_rpop[i] = (uint8_t)cnt;
        g_rpar[i] = (uint8_t)(cnt % 2u);
        g_rrev[i] = rv;
        g_rclz[i] = (uint8_t)(lead < 0 ? 32 : lead);
        rtotal += cnt;
    }

    if (rtotal != g_totalpop)
        return 1;
    uint32_t cs = g_totalpop;
    for (int32_t k = 0; k < N; k++) {
        if (g_pop[k] != g_rpop[k])
            return 2;
        if (g_par[k] != g_rpar[k])
            return 3;
        if (g_rev[k] != g_rrev[k])
            return 4;
        if (g_clz[k] != g_rclz[k])
            return 5;
        cs = cs * 17u + g_rev[k] + ((uint32_t)g_clz[k] << 8) + g_pop[k] + g_par[k];
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
