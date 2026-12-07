/* Bit-set operations on uint32 word arrays: a sieve of Eratosthenes over NB bits, a set of
   multiples of 3, and their union / intersection / difference / symmetric difference with popcounts.
   Checked by trial division per number and bit-by-bit set logic. */
#include <stdint.h>

#define NB 3000
#define NW ((NB + 31) / 32)

uint32_t g_prime[NW];
uint32_t g_m3[NW];
uint32_t g_or[NW];
uint32_t g_and[NW];
uint32_t g_diff[NW];
uint32_t g_xor[NW];
int32_t g_cnt[5];
int32_t g_checksum;

static int pop(uint32_t v)
{
    int c = 0;
    while (v) {
        c += (int)(v & 1u);
        v >>= 1;
    }
    return c;
}

static void compute(void)
{
    for (int w = 0; w < NW; w++) {
        g_prime[w] = 0xFFFFFFFFu;
        g_m3[w] = 0;
    }
    g_prime[0] &= ~3u; /* 0 and 1 are not prime */
    for (int b = NB; b < NW * 32; b++)
        g_prime[b >> 5] &= ~(1u << (b & 31));
    for (int p = 2; p * p < NB; p++) {
        if (g_prime[p >> 5] & (1u << (p & 31))) {
            for (int q = p * p; q < NB; q += p)
                g_prime[q >> 5] &= ~(1u << (q & 31));
        }
    }
    for (int q = 0; q < NB; q += 3)
        g_m3[q >> 5] |= 1u << (q & 31);
    for (int k = 0; k < 5; k++)
        g_cnt[k] = 0;
    for (int w = 0; w < NW; w++) {
        g_or[w] = g_prime[w] | g_m3[w];
        g_and[w] = g_prime[w] & g_m3[w];
        g_diff[w] = g_prime[w] & ~g_m3[w];
        g_xor[w] = g_prime[w] ^ g_m3[w];
        g_cnt[0] += pop(g_prime[w]);
        g_cnt[1] += pop(g_or[w]);
        g_cnt[2] += pop(g_and[w]);
        g_cnt[3] += pop(g_diff[w]);
        g_cnt[4] += pop(g_xor[w]);
    }
}

static int bit(const uint32_t *s, int n)
{
    return (int)((s[n / 32] >> (n % 32)) & 1u);
}

static int check(void)
{
    int32_t c[5] = {0, 0, 0, 0, 0};
    int n = 0;
    while (n < NB) {
        int isp = n >= 2;
        for (int d = 2; d * d <= n && isp; d++)
            if (n % d == 0)
                isp = 0;
        int ism = (n % 3) == 0;
        if (bit(g_prime, n) != isp)
            return 1;
        if (bit(g_or, n) != (isp || ism))
            return 2;
        if (bit(g_and, n) != (isp && ism))
            return 3;
        if (bit(g_diff, n) != (isp && !ism))
            return 4;
        if (bit(g_xor, n) != (isp != ism))
            return 5;
        c[0] += isp;
        c[1] += isp || ism;
        c[2] += isp && ism;
        c[3] += isp && !ism;
        c[4] += isp != ism;
        n++;
    }
    for (int k = 0; k < 5; k++)
        if (c[k] != g_cnt[k])
            return 10 + k;
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    compute();
    int32_t cs = 0;
    for (int k = 0; k < 5; k++)
        cs = (cs * 31 + g_cnt[k]) % 1000003;
    g_checksum = cs;
        /* KERNEL END */
return check();
}
