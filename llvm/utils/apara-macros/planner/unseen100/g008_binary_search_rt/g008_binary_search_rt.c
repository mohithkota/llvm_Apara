/* Lower-bound binary search of many keys in a strictly increasing int32 table (sizes from globals).
   Classic lo/hi loop checked against a power-of-two stepping search. */
#include <stdint.h>

#define MAXN 1024
#define MAXQ 512

int32_t g_tab[MAXN];
int32_t g_key[MAXQ];
int16_t g_pos[MAXQ];
uint8_t g_hit[MAXQ];
int16_t g_rpos[MAXQ];
int g_n;
int g_q;
int32_t g_checksum;

static void init(void)
{
    int32_t v = -5000;
    for (int i = 0; i < g_n; i++) {
        v += 1 + (i * 7 + 3) % 11;
        g_tab[i] = v;
    }
    for (int k = 0; k < g_q; k++)
        g_key[k] = (int32_t)((k * 7919 + 17) % 7000) - 5100;
}

static void compute(void)
{
    for (int k = 0; k < g_q; k++) {
        int32_t key = g_key[k];
        int lo = 0, hi = g_n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (g_tab[mid] < key)
                lo = mid + 1;
            else
                hi = mid;
        }
        g_pos[k] = (int16_t)lo;
        g_hit[k] = (uint8_t)(lo < g_n && g_tab[lo] == key);
    }
}

static void reference(void)
{
    int top = 1;
    while (top * 2 <= g_n)
        top *= 2;
    for (int k = 0; k < g_q; k++) {
        int32_t key = g_key[k];
        int pos = 0;
        for (int step = top; step > 0; step >>= 1) {
            if (pos + step <= g_n && g_tab[pos + step - 1] < key)
                pos += step;
        }
        g_rpos[k] = (int16_t)pos;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 1000;
    g_q = 497;
    init();
    compute();
    reference();
    int32_t cs = 0;
    for (int k = 0; k < g_q; k++)
        cs += g_pos[k] * 3 + g_hit[k];
    g_checksum = cs;
    for (int k = 0; k < g_q; k++) {
        if (g_pos[k] != g_rpos[k])
            return 1;
        int p = g_rpos[k];
        int hit = p < g_n && g_tab[p] == g_key[k];
        if (hit != g_hit[k])
            return 2;
    }
        /* KERNEL END */
return 0;
}
