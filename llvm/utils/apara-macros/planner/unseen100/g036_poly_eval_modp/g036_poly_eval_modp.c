/* Evaluate a degree-15 polynomial and its derivative modulo the prime 65521 at 512 points with
   Horner's rule. Checked by accumulating c[k] * x^k term by term, degree as the outer loop and
   points as the inner loop, with running powers per point. */
#include <stdint.h>

#define NPT 512
#define DEG 15
#define P 65521u

uint32_t g_c[DEG + 1];
uint32_t g_xs[NPT];
uint32_t g_val[NPT];
uint32_t g_der[NPT];
uint32_t g_rval[NPT];
uint32_t g_rder[NPT];
uint32_t g_pw[NPT];
int32_t g_checksum;

static void init(void)
{
    for (int k = 0; k <= DEG; k++)
        g_c[k] = (uint32_t)((k * 4093 + 17) % 65521);
    for (int i = 0; i < NPT; i++)
        g_xs[i] = (uint32_t)((i * 131 + 7) % 65521);
}

static void horner(void)
{
    for (int i = 0; i < NPT; i++) {
        uint32_t x = g_xs[i];
        uint32_t v = 0, d = 0;
        for (int k = DEG; k >= 0; k--) {
            d = (d * x + v) % P; /* derivative: d = d*x + v (before v update) */
            v = (v * x + g_c[k]) % P;
        }
        g_val[i] = v;
        g_der[i] = d;
    }
}

static void termwise(void)
{
    for (int i = 0; i < NPT; i++) {
        g_rval[i] = 0;
        g_rder[i] = 0;
        g_pw[i] = 1; /* x^(k-1) when used for the derivative */
    }
    for (int i = 0; i < NPT; i++)
        g_rval[i] = g_c[0];
    for (int k = 1; k <= DEG; k++) {
        uint32_t ck = g_c[k];
        uint32_t kck = (ck * (uint32_t)k) % P;
        for (int i = 0; i < NPT; i++) {
            uint32_t pkm1 = g_pw[i];
            g_rder[i] = (g_rder[i] + kck * pkm1) % P;
            uint32_t pk = (pkm1 * g_xs[i]) % P;
            g_rval[i] = (g_rval[i] + ck * pk) % P;
            g_pw[i] = pk;
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    horner();
    termwise();
    uint32_t cs = 0;
    for (int i = 0; i < NPT; i++)
        cs = (cs * 7u + g_val[i] + 3u * g_der[i]) % 1000000007u;
    g_checksum = (int32_t)cs;
    for (int i = 0; i < NPT; i++) {
        if (g_val[i] != g_rval[i])
            return 1;
        if (g_der[i] != g_rder[i])
            return 2;
    }
        /* KERNEL END */
return 0;
}
