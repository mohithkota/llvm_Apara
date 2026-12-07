/* Shell sort (fixed gap sequence) of g_n input int16 values into g_sorted,
   checked against an insertion sort that searches the insert position from the front. */
#include <stdint.h>

#define MAXN 200

int16_t g_a[MAXN];
int32_t g_n;

int16_t g_sorted[MAXN];
int16_t g_ref[MAXN];
int32_t g_checksum;

static const int32_t k_gaps[6] = {132, 57, 23, 10, 4, 1};

int main(void)
{
    int32_t n = g_n;
    if (n < 0)
        n = 0;
    if (n > MAXN)
        n = MAXN;

/* KERNEL BEGIN */
    for (int32_t i = 0; i < n; i++)
        g_sorted[i] = g_a[i];
    for (int32_t g = 0; g < 6; g++) {
        int32_t gap = k_gaps[g];
        for (int32_t i = gap; i < n; i++) {
            int16_t t = g_sorted[i];
            int32_t j = i;
            while (j >= gap && g_sorted[j - gap] > t) {
                g_sorted[j] = g_sorted[j - gap];
                j -= gap;
            }
            g_sorted[j] = t;
        }
    }
/* KERNEL END */

    /* reference: insertion sort, position found by forward scan */
    int32_t len = 0;
    while (len < n) {
        int16_t v = g_a[len];
        int32_t p = 0;
        while (p < len && g_ref[p] <= v)
            p++;
        int32_t q = len;
        while (q > p) {
            g_ref[q] = g_ref[q - 1];
            q--;
        }
        g_ref[p] = v;
        len++;
    }

    uint32_t cs = 0;
    for (int32_t i = 0; i < n; i++) {
        if (g_sorted[i] != g_ref[i])
            return 1;
        if (i > 0 && g_sorted[i - 1] > g_sorted[i])
            return 2;
        cs = cs * 31u + (uint32_t)(uint16_t)g_sorted[i] + (uint32_t)i;
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
    return 0;
}
