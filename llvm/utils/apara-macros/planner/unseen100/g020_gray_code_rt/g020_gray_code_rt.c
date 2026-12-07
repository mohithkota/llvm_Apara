/* Gray code: encode uint16 values (x ^ x>>1), decode them back with a prefix-xor loop, and count
   bit flips between consecutive Gray codes of the data (count from a global).
   Checked by shift-fold decoding and a per-bit Hamming distance loop. */
#include <stdint.h>

#define MAXN 1100

uint16_t g_x[MAXN];
uint16_t g_gray[MAXN];
uint16_t g_dec[MAXN];
uint8_t g_flips[MAXN];
int g_n;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++)
        g_x[i] = (uint16_t)((i * 40503u + 977u) & 0xFFFFu);
}

static void compute(void)
{
    for (int i = 0; i < g_n; i++) {
        uint32_t x = g_x[i];
        uint32_t g = x ^ (x >> 1);
        g_gray[i] = (uint16_t)g;
        uint32_t r = 0;
        while (g) {
            r ^= g;
            g >>= 1;
        }
        g_dec[i] = (uint16_t)r;
    }
    g_flips[0] = 0;
    for (int i = 1; i < g_n; i++) {
        uint32_t d = (uint32_t)(g_gray[i] ^ g_gray[i - 1]);
        int c = 0;
        while (d) {
            d &= d - 1;
            c++;
        }
        g_flips[i] = (uint8_t)c;
    }
}

static int check(void)
{
    int i = 0;
    while (i < g_n) {
        uint32_t g = g_gray[i];
        if (g != (uint32_t)(g_x[i] ^ (g_x[i] >> 1)))
            return 1;
        g ^= g >> 1;
        g ^= g >> 2;
        g ^= g >> 4;
        g ^= g >> 8;
        if (g != g_dec[i] || g != g_x[i])
            return 2;
        if (i > 0) {
            int c = 0;
            for (int b = 15; b >= 0; b--)
                c += ((g_gray[i] >> b) & 1) != ((g_gray[i - 1] >> b) & 1);
            if (c != g_flips[i])
                return 3;
        }
        i++;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 1000;
    init();
    compute();
    int32_t cs = 0;
    for (int i = 0; i < g_n; i++)
        cs += g_gray[i] + g_flips[i] * 65536;
    g_checksum = cs;
        /* KERNEL END */
return check();
}
