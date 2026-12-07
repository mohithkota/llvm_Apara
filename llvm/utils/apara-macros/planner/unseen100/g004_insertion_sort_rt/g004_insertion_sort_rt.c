/* Insertion sort of int16 values (count from a global), checked element by element against
   a selection sort of a separate copy written with while loops. */
#include <stdint.h>

#define MAXN 256

int16_t g_in[MAXN];
int16_t g_a[MAXN];
int16_t g_r[MAXN];
int g_n;
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++) {
        int16_t v = (int16_t)((i * 3571 + 911) % 2003 - 1001);
        g_in[i] = v;
        g_a[i] = v;
        g_r[i] = v;
    }
}

static void insertion_sort(void)
{
    for (int i = 1; i < g_n; i++) {
        int16_t key = g_a[i];
        int j = i - 1;
        while (j >= 0 && g_a[j] > key) {
            g_a[j + 1] = g_a[j];
            j--;
        }
        g_a[j + 1] = key;
    }
}

static void selection_sort(void)
{
    int i = 0;
    while (i < g_n - 1) {
        int m = i;
        int j = i + 1;
        while (j < g_n) {
            if (g_r[j] < g_r[m])
                m = j;
            j++;
        }
        if (m != i) {
            int16_t t = g_r[i];
            g_r[i] = g_r[m];
            g_r[m] = t;
        }
        i++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 203;
    init();
    insertion_sort();
    selection_sort();
    int32_t cs = 0;
    for (int i = 0; i < g_n; i++)
        cs += g_a[i] * (i + 1);
    g_checksum = cs;
    for (int i = 0; i < g_n; i++)
        if (g_a[i] != g_r[i])
            return 1 + i % 100;
        /* KERNEL END */
return 0;
}
