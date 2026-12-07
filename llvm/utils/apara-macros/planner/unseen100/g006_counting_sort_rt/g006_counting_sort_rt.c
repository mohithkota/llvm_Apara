/* Stable counting sort of (uint8 key, uint16 payload) records by a 6-bit key (count from a global),
   checked against a per-key scan that appends records with key k in input order. */
#include <stdint.h>

#define MAXN 1000
#define NK 64

uint8_t g_key[MAXN];
uint16_t g_pay[MAXN];
uint8_t g_okey[MAXN];
uint16_t g_opay[MAXN];
uint16_t g_rpay[MAXN];
int32_t g_cnt[NK];
int g_n;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++) {
        g_key[i] = (uint8_t)((i * 37 + 11) % 61 + (i % 7 == 0 ? 3 : 0));
        g_pay[i] = (uint16_t)(i * 13 + 5);
    }
}

static void counting_sort(void)
{
    for (int k = 0; k < NK; k++)
        g_cnt[k] = 0;
    for (int i = 0; i < g_n; i++)
        g_cnt[g_key[i]]++;
    int32_t pos = 0;
    for (int k = 0; k < NK; k++) {
        int32_t c = g_cnt[k];
        g_cnt[k] = pos;
        pos += c;
    }
    for (int i = 0; i < g_n; i++) {
        int32_t p = g_cnt[g_key[i]]++;
        g_okey[p] = g_key[i];
        g_opay[p] = g_pay[i];
    }
}

static void reference(void)
{
    int out = 0;
    int k = 0;
    while (k < NK) {
        int i = 0;
        while (i < g_n) {
            if (g_key[i] == k)
                g_rpay[out++] = g_pay[i];
            i++;
        }
        k++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 900;
    init();
    counting_sort();
    reference();
    int32_t cs = 0;
    for (int i = 0; i < g_n; i++)
        cs += (int32_t)g_opay[i] * (g_okey[i] + 1);
    g_checksum = cs;
    for (int i = 0; i < g_n; i++) {
        if (g_opay[i] != g_rpay[i])
            return 1;
        if (g_okey[i] != g_key[(g_rpay[i] - 5) / 13])
            return 2;
        if (i > 0 && g_okey[i - 1] > g_okey[i])
            return 3;
    }
        /* KERNEL END */
return 0;
}
