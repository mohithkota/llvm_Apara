/* Bit reversal of uint32 words with a 32-step shift loop and parity by a bit loop, plus uint16
   bit reversal. Checked against mask-swap reversal and xor-fold parity. */
#include <stdint.h>

#define N 512

uint32_t g_x[N];
uint32_t g_rev[N];
uint16_t g_rev16[N];
uint8_t g_par[N];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++)
        g_x[i] = (uint32_t)i * 2654435761u ^ ((uint32_t)i << 20) ^ 0x5A5A0F0Fu;
}

static void compute(void)
{
    for (int i = 0; i < N; i++) {
        uint32_t v = g_x[i], r = 0;
        int p = 0;
        for (int k = 0; k < 32; k++) {
            r = (r << 1) | (v & 1u);
            p ^= (int)(v & 1u);
            v >>= 1;
        }
        g_rev[i] = r;
        g_par[i] = (uint8_t)p;
        uint32_t h = g_x[i] & 0xFFFFu, r16 = 0;
        for (int k = 0; k < 16; k++) {
            r16 = (r16 << 1) | (h & 1u);
            h >>= 1;
        }
        g_rev16[i] = (uint16_t)r16;
    }
}

static uint32_t swap_rev(uint32_t v)
{
    v = ((v >> 1) & 0x55555555u) | ((v & 0x55555555u) << 1);
    v = ((v >> 2) & 0x33333333u) | ((v & 0x33333333u) << 2);
    v = ((v >> 4) & 0x0F0F0F0Fu) | ((v & 0x0F0F0F0Fu) << 4);
    v = ((v >> 8) & 0x00FF00FFu) | ((v & 0x00FF00FFu) << 8);
    v = (v >> 16) | (v << 16);
    return v;
}

static int check(void)
{
    int i = N - 1;
    while (i >= 0) {
        uint32_t v = g_x[i];
        if (swap_rev(v) != g_rev[i])
            return 1;
        /* 16-bit reverse = top half of the 32-bit reverse of the low half */
        if ((swap_rev(v & 0xFFFFu) >> 16) != g_rev16[i])
            return 2;
        uint32_t f = v ^ (v >> 16);
        f ^= f >> 8;
        f ^= f >> 4;
        f ^= f >> 2;
        f ^= f >> 1;
        if ((f & 1u) != g_par[i])
            return 3;
        i--;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    compute();
    uint32_t cs = 0;
    for (int i = 0; i < N; i++)
        cs += g_rev[i] ^ ((uint32_t)g_rev16[i] << g_par[i]);
    g_checksum = (int32_t)(cs >> 1);
        /* KERNEL END */
return check();
}
