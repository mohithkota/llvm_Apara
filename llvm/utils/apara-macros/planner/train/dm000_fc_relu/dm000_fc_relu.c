/* Fully-connected layer: int8 activations x int8 weights -> int32 accumulators,
   plus int32 bias, then ReLU. Layer sizes come from input scalars. */
#include <stdint.h>

#define MAX_IN 64
#define MAX_OUT 32

int8_t g_x[MAX_IN];
int8_t g_w[MAX_OUT * MAX_IN];
int32_t g_bias[MAX_OUT];
int32_t g_nin;
int32_t g_nout;

int32_t g_y[MAX_OUT];
int32_t g_yref[MAX_OUT];
int32_t g_checksum;

int main(void)
{
    int32_t nin = g_nin;
    int32_t nout = g_nout;
    if (nin < 0) nin = 0;
    if (nin > MAX_IN) nin = MAX_IN;
    if (nout < 0) nout = 0;
    if (nout > MAX_OUT) nout = MAX_OUT;

    /* KERNEL BEGIN */
    for (int32_t o = 0; o < nout; o++) {
        int32_t acc = g_bias[o];
        const int8_t *row = &g_w[o * MAX_IN];
        for (int32_t i = 0; i < nin; i++)
            acc += (int32_t)row[i] * (int32_t)g_x[i];
        g_y[o] = acc > 0 ? acc : 0;
    }
    /* KERNEL END */

    /* reference: input-major accumulation, while loops */
    int32_t o = 0;
    while (o < nout) {
        g_yref[o] = g_bias[o];
        o++;
    }
    int32_t i = nin - 1;
    while (i >= 0) {
        int32_t xv = g_x[i];
        int32_t k = 0;
        while (k < nout) {
            g_yref[k] = g_yref[k] + xv * g_w[k * MAX_IN + i];
            k++;
        }
        i--;
    }
    for (o = 0; o < nout; o++)
        if (g_yref[o] < 0) g_yref[o] = 0;

    int32_t sum = 0;
    for (o = 0; o < nout; o++) {
        if (g_y[o] != g_yref[o]) return 1 + (o % 50);
        sum = (int32_t)((uint32_t)sum * 31u + (uint32_t)g_y[o]);
    }
    g_checksum = sum;
    return 0;
}
