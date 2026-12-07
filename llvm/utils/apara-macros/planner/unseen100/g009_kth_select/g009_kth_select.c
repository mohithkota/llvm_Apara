/* k-th smallest selection on int16 data for several k by iterative quickselect (Lomuto partition,
   middle pivot), checked against rank counting (count of smaller and of not-larger elements). */
#include <stdint.h>

#define N 401
#define NKQ 6

int16_t g_in[N];
int16_t g_w[N];
int16_t g_less[N];
int16_t g_leq[N];
int16_t g_kq[NKQ];
int16_t g_sel[NKQ];
int16_t g_ref[NKQ];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < N; i++)
        g_in[i] = (int16_t)((i * 211 + 97) % 331 - 165);
    g_kq[0] = 0;
    g_kq[1] = 200;
    g_kq[2] = N - 1;
    g_kq[3] = 17;
    g_kq[4] = 333;
    g_kq[5] = 101;
}

static int16_t quickselect(int k)
{
    for (int i = 0; i < N; i++)
        g_w[i] = g_in[i];
    int lo = 0, hi = N - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        int16_t t = g_w[mid];
        g_w[mid] = g_w[hi];
        g_w[hi] = t;
        int16_t pv = g_w[hi];
        int s = lo;
        for (int i = lo; i < hi; i++) {
            if (g_w[i] < pv) {
                int16_t u = g_w[i];
                g_w[i] = g_w[s];
                g_w[s] = u;
                s++;
            }
        }
        t = g_w[s];
        g_w[s] = g_w[hi];
        g_w[hi] = t;
        if (k == s)
            return g_w[s];
        if (k < s)
            hi = s - 1;
        else
            lo = s + 1;
    }
    return g_w[lo];
}

static void reference(void)
{
    int i = 0;
    while (i < N) {
        int less = 0, leq = 0;
        int j = 0;
        while (j < N) {
            less += g_in[j] < g_in[i];
            leq += g_in[j] <= g_in[i];
            j++;
        }
        g_less[i] = (int16_t)less;
        g_leq[i] = (int16_t)leq;
        i++;
    }
    for (int q = 0; q < NKQ; q++) {
        int k = g_kq[q];
        g_ref[q] = 0;
        for (i = 0; i < N; i++) {
            if (g_less[i] <= k && k < g_leq[i]) {
                g_ref[q] = g_in[i];
                break;
            }
        }
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    init();
    for (int q = 0; q < NKQ; q++)
        g_sel[q] = quickselect(g_kq[q]);
    reference();
    int32_t cs = 0;
    for (int q = 0; q < NKQ; q++)
        cs = cs * 7 + g_sel[q];
    g_checksum = cs;
    for (int q = 0; q < NKQ; q++)
        if (g_sel[q] != g_ref[q])
            return 1 + q;
        /* KERNEL END */
return 0;
}
