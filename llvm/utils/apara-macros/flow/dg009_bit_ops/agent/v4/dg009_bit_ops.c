#include <apara_c.h>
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
    uint64_t tot = 0;
    _Pragma("clang loop unroll_count(8)")
    for (int32_t k = 0; k < N / 2; k++) {
        uint32_t w0 = g_w[2 * k], w1 = g_w[2 * k + 1];
        uint64_t X = (uint64_t)ap_pack_64_32((ap_word)w0, (ap_word)w1);
        uint64_t p = X - ((X >> 1) & 0x5555555555555555ull);
        p = (p & 0x3333333333333333ull) + ((p >> 2) & 0x3333333333333333ull);
        p = (p + (p >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        uint32_t ph = (uint32_t)ap_dot_vu8(p, 0x0101010100000000ull);
        uint32_t pl = (uint32_t)ap_dot_vu8(p, 0x0000000001010101ull);
        tot += ph + pl;
        g_pop[2 * k] = (uint8_t)ph;
        g_pop[2 * k + 1] = (uint8_t)pl;
        g_par[2 * k] = (uint8_t)(ph & 1u);
        g_par[2 * k + 1] = (uint8_t)(pl & 1u);
    }
    g_totalpop = (uint32_t)tot;
    _Pragma("clang loop unroll_count(8)")
    for (int32_t k = 0; k < N / 2; k++) {
        uint32_t w0 = g_w[2 * k], w1 = g_w[2 * k + 1];
        uint64_t v = (uint64_t)ap_pack_64_32((ap_word)w0, (ap_word)w1);
        v = ((v >> 1) & 0x5555555555555555ull) | ((v & 0x5555555555555555ull) << 1);
        v = ((v >> 2) & 0x3333333333333333ull) | ((v & 0x3333333333333333ull) << 2);
        v = ((v >> 4) & 0x0F0F0F0F0F0F0F0Full) | ((v & 0x0F0F0F0F0F0F0F0Full) << 4);
        v = ((v >> 8) & 0x00FF00FF00FF00FFull) | ((v & 0x00FF00FF00FF00FFull) << 8);
        v = ((v >> 16) & 0x0000FFFF0000FFFFull) | ((v & 0x0000FFFF0000FFFFull) << 16);
        g_rev[2 * k] = (uint32_t)(v >> 32);
        g_rev[2 * k + 1] = (uint32_t)v;
    }
    _Pragma("clang loop unroll_count(8)")
    for (int32_t k = 0; k < N / 2; k++) {
        uint64_t ya = g_w[2 * k], yb = g_w[2 * k + 1];
        ya |= ya >> 1; yb |= yb >> 1;
        ya |= ya >> 2; yb |= yb >> 2;
        ya |= ya >> 4; yb |= yb >> 4;
        ya |= ya >> 8; yb |= yb >> 8;
        ya |= ya >> 16; yb |= yb >> 16;
        uint64_t y = (uint64_t)ap_pack_64_32((ap_word)ya, (ap_word)yb);
        uint64_t q = y - ((y >> 1) & 0x5555555555555555ull);
        q = (q & 0x3333333333333333ull) + ((q >> 2) & 0x3333333333333333ull);
        q = (q + (q >> 4)) & 0x0F0F0F0F0F0F0F0Full;
        g_clz[2 * k] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q, 0x0101010100000000ull));
        g_clz[2 * k + 1] = (uint8_t)(32u - (uint32_t)ap_dot_vu8(q, 0x0000000001010101ull));
    }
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
