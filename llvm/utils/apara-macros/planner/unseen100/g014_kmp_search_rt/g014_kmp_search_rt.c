/* Find all occurrences of a byte pattern in a uint8 text over a small alphabet with
   Knuth-Morris-Pratt (text and pattern lengths from globals). Checked against naive matching. */
#include <stdint.h>

#define MAXT 1600
#define MAXP 16

uint8_t g_text[MAXT];
uint8_t g_pat[MAXP];
int16_t g_fail[MAXP];
int16_t g_pos[MAXT];
uint8_t g_mark[MAXT];
int32_t g_count;
int g_tn;
int g_pn;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_tn; i++)
        g_text[i] = (uint8_t)('a' + (i * 7 + (i >> 4)) % 4 % 3);
    for (int j = 0; j < g_pn; j++)
        g_pat[j] = g_text[29 + j];
}

static void kmp(void)
{
    g_fail[0] = 0;
    int k = 0;
    for (int j = 1; j < g_pn; j++) {
        while (k > 0 && g_pat[j] != g_pat[k])
            k = g_fail[k - 1];
        if (g_pat[j] == g_pat[k])
            k++;
        g_fail[j] = (int16_t)k;
    }
    g_count = 0;
    int q = 0;
    for (int i = 0; i < g_tn; i++) {
        while (q > 0 && g_text[i] != g_pat[q])
            q = g_fail[q - 1];
        if (g_text[i] == g_pat[q])
            q++;
        if (q == g_pn) {
            g_pos[g_count++] = (int16_t)(i - g_pn + 1);
            q = g_fail[q - 1];
        }
    }
}

static int check(void)
{
    int found = 0;
    for (int s = 0; s + g_pn <= g_tn; s++) {
        int j = 0;
        while (j < g_pn && g_text[s + j] == g_pat[j])
            j++;
        g_mark[s] = (uint8_t)(j == g_pn);
        found += g_mark[s];
    }
    if (found != g_count)
        return 1;
    for (int c = 0; c < g_count; c++) {
        if (!g_mark[g_pos[c]])
            return 2;
        if (c > 0 && g_pos[c] <= g_pos[c - 1])
            return 3;
    }
    return 0;
}

int main(void)
{
    /* KERNEL BEGIN */

    g_tn = 1500;
    g_pn = 5;
    init();
    kmp();
    uint32_t cs = (uint32_t)g_count;
    for (int c = 0; c < g_count; c++)
        cs = cs * 5u + (uint32_t)g_pos[c];
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return check();
}
