/* Iterative bottom-up merge sort of uint16 values: sorted runs of width 1, 2, 4, ... are merged
   pairwise between two buffers. Checked against an insertion sort of a separate copy. */
#include <stdint.h>

#define N 600

uint16_t g_a[N];
uint16_t g_b[N];
uint16_t g_r[N];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++) {
        uint16_t v = (uint16_t)((i * 40503u + 12345u) % 50021u);
        g_a[i] = v;
        g_r[i] = v;
    }
}

/* returns 1 if the sorted result ended in g_b */
static int merge_sort(void)
{
    uint16_t *src = g_a;
    uint16_t *dst = g_b;
    int in_b = 0;
    for (int width = 1; width < N; width *= 2) {
        for (int lo = 0; lo < N; lo += 2 * width) {
            int mid = lo + width < N ? lo + width : N;
            int hi = lo + 2 * width < N ? lo + 2 * width : N;
            int i = lo, j = mid, k = lo;
            while (i < mid && j < hi) {
                if (src[i] <= src[j])
                    dst[k++] = src[i++];
                else
                    dst[k++] = src[j++];
            }
            while (i < mid)
                dst[k++] = src[i++];
            while (j < hi)
                dst[k++] = src[j++];
        }
        uint16_t *t = src;
        src = dst;
        dst = t;
        in_b = !in_b;
    }
    return in_b;
}

static void insertion_sort(void)
{
    int i = 1;
    while (i < N) {
        uint16_t key = g_r[i];
        int j = i;
        while (j > 0 && g_r[j - 1] > key) {
            g_r[j] = g_r[j - 1];
            j--;
        }
        g_r[j] = key;
        i++;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    int in_b = merge_sort();
    const uint16_t *res = in_b ? g_b : g_a;
    insertion_sort();
    int32_t cs = 0;
    for (int i = 0; i < N; i++)
        cs += (int32_t)res[i] * ((i & 7) + 1);
    g_checksum = cs;
    for (int i = 0; i < N; i++)
        if (res[i] != g_r[i])
            return 1 + i % 100;
        /* KERNEL END */
return 0;
}
