/* GCD (Euclid, remainder loop) and LCM (64-bit) of uint32 pairs, plus the GCD of all second
   operands (pair count from a global). Checked against Stein's binary GCD written with while
   loops and LCM computed as a*b/gcd. */
#include <stdint.h>

#define MAXN 320

uint32_t g_a[MAXN];
uint32_t g_b[MAXN];
uint32_t g_g[MAXN];
uint64_t g_l[MAXN];
uint32_t g_gall;
int g_n;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++) {
        uint32_t f = 1u + (uint32_t)((i * 37) % 60);
        uint32_t m1 = 1u + (uint32_t)((i * 101 + 3) % 5000);
        uint32_t m2 = 1u + (uint32_t)((i * 211 + 1) % 3000);
        g_a[i] = f * m1 * (uint32_t)(1 + i % 4);
        g_b[i] = f * m2 * 6u;
    }
}

static uint32_t gcd(uint32_t a, uint32_t b)
{
    while (b != 0) {
        uint32_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static void compute(void)
{
    uint32_t ga = 0;
    for (int i = 0; i < g_n; i++) {
        uint32_t g = gcd(g_a[i], g_b[i]);
        g_g[i] = g;
        g_l[i] = (uint64_t)(g_a[i] / g) * g_b[i];
        ga = gcd(ga, g_b[i]);
    }
    g_gall = ga;
}

static uint32_t stein(uint32_t a, uint32_t b)
{
    if (a == 0)
        return b;
    if (b == 0)
        return a;
    int shift = 0;
    while (((a | b) & 1u) == 0) {
        a >>= 1;
        b >>= 1;
        shift++;
    }
    while ((a & 1u) == 0)
        a >>= 1;
    do {
        while ((b & 1u) == 0)
            b >>= 1;
        if (a > b) {
            uint32_t t = a;
            a = b;
            b = t;
        }
        b -= a;
    } while (b != 0);
    return a << shift;
}

static int check(void)
{
    uint32_t ga = 0;
    int i = 0;
    while (i < g_n) {
        uint32_t g = stein(g_a[i], g_b[i]);
        if (g != g_g[i])
            return 1;
        if ((uint64_t)g_a[i] * g_b[i] / g != g_l[i])
            return 2;
        ga = stein(ga, g_b[i]);
        i++;
    }
    return ga == g_gall ? 0 : 3;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 300;
    init();
    compute();
    uint32_t cs = g_gall;
    for (int i = 0; i < g_n; i++)
        cs = cs * 17u + g_g[i] + (uint32_t)(g_l[i] % 65521u);
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return check();
}
