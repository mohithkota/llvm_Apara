/* 1-D convolution / FIR filter over an int16 sequence with int16 taps, int32 outputs
   (valid part only); sequence length and tap count come from input scalars. */
#include <stdint.h>

#define MAXN 600
#define MAXT 31

int16_t g_x[MAXN];
int16_t g_h[MAXT];
int32_t g_n;
int32_t g_ntaps;

int32_t g_y[MAXN];
int32_t g_yref[MAXN];
int32_t g_nout;
int32_t g_checksum;

int main(void)
{
    int32_t n = g_n, nt = g_ntaps;
    if (n < 0) n = 0;
    if (n > MAXN) n = MAXN;
    if (nt < 1) nt = 1;
    if (nt > MAXT) nt = MAXT;
    int32_t nout = n >= nt ? n - nt + 1 : 0;
    g_nout = nout;

    /* KERNEL BEGIN */
    for (int32_t i = 0; i < nout; i++) {
        int32_t acc = 0;
        for (int32_t k = 0; k < nt; k++)
            acc += (int32_t)g_h[k] * (int32_t)g_x[i + nt - 1 - k];
        g_y[i] = acc;
    }
    /* KERNEL END */

    /* reference: transposed form, each input sample scattered over the taps */
    int32_t i = 0;
    while (i < nout) g_yref[i++] = 0;
    for (int32_t s = 0; s < n; s++) {
        int32_t xv = g_x[s];
        const int16_t *hp = g_h;
        int32_t k = 0;
        while (k < nt) {
            int32_t o = s + k - (nt - 1);
            if (o >= 0 && o < nout)
                g_yref[o] += xv * *hp;
            hp++;
            k++;
        }
    }

    uint32_t sum = 0;
    for (i = 0; i < nout; i++) {
        if (g_y[i] != g_yref[i]) return 10;
        sum = sum * 7u + (uint32_t)g_y[i];
    }
    g_checksum = (int32_t)sum;
    return 0;
}
