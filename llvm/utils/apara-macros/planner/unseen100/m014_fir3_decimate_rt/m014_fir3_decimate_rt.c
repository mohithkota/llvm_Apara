/* Decimating 3-tap int16 FIR with stride 2 and zero padding: y[m] = sum_t h[t] * x[2m + t - 1].
   Length set at run time (odd); reference splits the input into even/odd phases (polyphase form). */
#include <stdint.h>

#define MAXN 64
#define MAXOUT ((MAXN + 1) / 2)

int g_n;
int16_t x[MAXN];
int16_t h[3];
int32_t y[MAXOUT];
int16_t even[MAXOUT + 1];
int16_t odd[MAXOUT + 1];
int32_t g_checksum;

static void init(void)
{
    for (int i = 0; i < g_n; i++)
        x[i] = (int16_t)((i * 811 + 99) % 30001 - 15000);
    h[0] = -7;
    h[1] = 22;
    h[2] = 9;
}

static void decimate(int n)
{
    int nout = (n + 1) / 2;
    for (int m = 0; m < nout; m++) {
        int32_t acc = 0;
        for (int t = 0; t < 3; t++) {
            int s = 2 * m + t - 1;
            if (s >= 0 && s < n)
                acc += h[t] * x[s];
        }
        y[m] = acc;
    }
}

int main(void)
{
    /* KERNEL BEGIN */

    g_n = 61;
    init();
    decimate(g_n);

    int nout = (g_n + 1) / 2;
    /* even[m] = x[2m], odd[m+1] = x[2m+1], odd[0] = 0 (left pad), with zero past the end */
    for (int m = 0; m <= MAXOUT; m++) {
        even[m] = 0;
        odd[m] = 0;
    }
    for (int i = 0; i < g_n; i++) {
        if (i % 2 == 0)
            even[i / 2] = x[i];
        else
            odd[i / 2 + 1] = x[i];
    }
    uint32_t cs = 0;
    for (int m = 0; m < nout; m++) {
        int32_t s = (int32_t)h[1] * even[m] + (int32_t)h[0] * odd[m] + (int32_t)h[2] * odd[m + 1];
        if (s != y[m])
            return 16;
        cs = cs * 31u + (uint32_t)s;
    }
    g_checksum = (int32_t)(cs & 0x7fffffffu);
        /* KERNEL END */
return 0;
}
