/* Levenshtein edit distance of two short sequences with a rolling two-row table; rowend of each row recorded.
   Reference fills the full table by column-major order. */
#include <stdint.h>
#define MA 40
#define MB 48
uint8_t g_a[MA];
uint8_t g_b[MB];
int32_t g_la;
int32_t g_lb;
int32_t g_prev[MB + 1];
int32_t g_cur[MB + 1];
int32_t g_tab[(MA + 1) * (MB + 1)];
int32_t g_dist;
int32_t g_checksum;

int main(void)
{
    int32_t la = g_la, lb = g_lb;
    int32_t dist = 0;
    if (la < 0) la = 0;
    if (la > MA) la = MA;
    if (lb < 0) lb = 0;
    if (lb > MB) lb = MB;
/* KERNEL BEGIN */
    for (int32_t j = 0; j <= lb; j++) g_prev[j] = j;
    for (int32_t i = 1; i <= la; i++) {
        g_cur[0] = i;
        for (int32_t j = 1; j <= lb; j++) {
            int32_t sub = g_prev[j - 1] + (g_a[i - 1] != g_b[j - 1]);
            int32_t del = g_prev[j] + 1;
            int32_t ins = g_cur[j - 1] + 1;
            int32_t m = sub < del ? sub : del;
            g_cur[j] = m < ins ? m : ins;
        }
        for (int32_t j = 0; j <= lb; j++) g_prev[j] = g_cur[j];
    }
    dist = g_prev[lb];
/* KERNEL END */
    g_dist = dist;
    {
        uint32_t cs = (uint32_t)dist;
        for (int32_t j = 0; j <= lb; j++) cs = cs * 31u + (uint32_t)g_prev[j];
        g_checksum = (int32_t)(cs & 0x7fffffffu);
    }
    {
        int32_t W = lb + 1;
        int32_t j = 0;
        while (j <= lb) {
            int32_t i = 0;
            while (i <= la) {
                int32_t v;
                if (i == 0) v = j;
                else if (j == 0) v = i;
                else {
                    int32_t x = g_tab[(i - 1) * W + j - 1] + ((g_a[i - 1] == g_b[j - 1]) ? 0 : 1);
                    int32_t y = g_tab[(i - 1) * W + j] + 1;
                    int32_t z = g_tab[i * W + j - 1] + 1;
                    v = x;
                    if (y < v) v = y;
                    if (z < v) v = z;
                }
                g_tab[i * W + j] = v;
                i++;
            }
            j++;
        }
        if (g_tab[la * W + lb] != dist) return 2;
        for (j = 0; j <= lb; j++)
            if (g_tab[la * W + j] != g_prev[j]) return 3;
    }
    return 0;
}
