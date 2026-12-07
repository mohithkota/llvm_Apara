/* Shell sort of int32 values with the Knuth gap sequence (1, 4, 13, 40, ...), checked against
   a bubble sort with early exit on a separate copy. */
#include <stdint.h>

#define N 357

int32_t g_a[N];
int32_t g_r[N];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++) {
        int32_t v = (int32_t)((i * 7919 + 104729) % 65537) - 32768;
        if (i % 13 == 0)
            v = 77; /* some duplicates */
        g_a[i] = v;
        g_r[i] = v;
    }
}

static void shell_sort(void)
{
    int gap = 1;
    while (gap < N / 3)
        gap = 3 * gap + 1;
    for (; gap >= 1; gap /= 3) {
        for (int i = gap; i < N; i++) {
            int32_t t = g_a[i];
            int j = i;
            while (j >= gap && g_a[j - gap] > t) {
                g_a[j] = g_a[j - gap];
                j -= gap;
            }
            g_a[j] = t;
        }
    }
}

static void bubble_sort(void)
{
    int limit = N - 1;
    int swapped = 1;
    while (swapped && limit > 0) {
        swapped = 0;
        int last = 0;
        for (int i = 0; i < limit; i++) {
            if (g_r[i] > g_r[i + 1]) {
                int32_t t = g_r[i];
                g_r[i] = g_r[i + 1];
                g_r[i + 1] = t;
                swapped = 1;
                last = i;
            }
        }
        limit = last;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    shell_sort();
    bubble_sort();
    int32_t cs = 0;
    for (int i = 0; i < N; i++)
        cs ^= g_a[i] + i * 3;
    g_checksum = cs;
    for (int i = 0; i < N; i++)
        if (g_a[i] != g_r[i])
            return 1 + i % 100;
        /* KERNEL END */
return 0;
}
