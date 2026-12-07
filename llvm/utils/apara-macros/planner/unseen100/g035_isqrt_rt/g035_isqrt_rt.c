/* Integer square roots of uint32 values over the full range by the digit-by-digit (bit pair)
   method, plus Q8.8 fixed-point square roots of uint16 values (count from a global).
   Checked against Newton iteration in 64-bit and the bracket r*r <= x < (r+1)*(r+1). */
#include <stdint.h>

#define MAXN 640

uint32_t g_x[MAXN];
uint16_t g_r[MAXN];
uint16_t g_q[MAXN];
int g_n;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++) {
        uint32_t v = (uint32_t)i * 7158278u + (uint32_t)(i * i) * 31u;
        if (i % 4 == 1)
            v >>= (i % 29);
        g_x[i] = v;
    }
    g_x[0] = 0;
    g_x[1] = 1;
    g_x[2] = 0xFFFFFFFFu;
    g_x[3] = 0xFFFE0001u; /* 65535^2 */
    g_x[4] = 0xFFFE0000u;
}

static uint32_t isqrt(uint32_t x)
{
    uint32_t op = x, res = 0, one = 1u << 30;
    while (one > op)
        one >>= 2;
    while (one != 0) {
        if (op >= res + one) {
            op -= res + one;
            res = (res >> 1) + one;
        } else {
            res >>= 1;
        }
        one >>= 2;
    }
    return res;
}

static void compute(void)
{
    for (int i = 0; i < g_n; i++) {
        g_r[i] = (uint16_t)isqrt(g_x[i]);
        uint32_t v = g_x[i] & 0xFFFFu; /* Q8.8 value */
        g_q[i] = (uint16_t)isqrt(v << 8); /* sqrt in Q8.8 = isqrt(v * 256) */
    }
}

static uint32_t newton(uint64_t x)
{
    if (x < 2)
        return (uint32_t)x;
    uint64_t r = x;
    uint64_t y = (r + 1) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return (uint32_t)r;
}

static int check(void)
{
    int i = g_n - 1;
    while (i >= 0) {
        uint64_t x = g_x[i];
        uint64_t r = g_r[i];
        if (newton(x) != r)
            return 1;
        if (r * r > x || (r + 1) * (r + 1) <= x)
            return 2;
        uint64_t q = (uint64_t)(g_x[i] & 0xFFFFu) * 256u;
        if (newton(q) != g_q[i])
            return 3;
        i--;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 600;
    init();
    compute();
    uint32_t cs = 0;
    for (int i = 0; i < g_n; i++)
        cs += (uint32_t)g_r[i] * 3u + g_q[i];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return check();
}
