/* Fully connected layer y[o] = b[o] + sum_i W[o][i]*x[i], row-major weights.
   Input and output sizes come from input scalars. */
#include <stdint.h>
#define MAXIN 64
#define MAXOUT 32
int32_t g_nin;
int32_t g_nout;
int8_t g_x[MAXIN];
int8_t g_w[MAXOUT * MAXIN];
int32_t g_b[MAXOUT];
int32_t g_y[MAXOUT];
int32_t g_ref[MAXOUT];
int32_t g_checksum;
int main(void) {
    int nin = g_nin, nout = g_nout;
    if (nin < 1 || nin > MAXIN) nin = MAXIN;
    if (nout < 1 || nout > MAXOUT) nout = MAXOUT;
    /* KERNEL BEGIN */
    for (int o = 0; o < nout; o++) {
        int32_t acc = g_b[o];
        for (int i = 0; i < nin; i++)
            acc += g_w[o * nin + i] * g_x[i];
        g_y[o] = acc;
    }
    /* KERNEL END */
    for (int o = 0; o < nout; o++) g_ref[o] = g_b[o];
    for (int i = 0; i < nin; i++)
        for (int o = 0; o < nout; o++)
            g_ref[o] += g_w[o * nin + i] * g_x[i];
    uint32_t cs = 0;
    for (int o = 0; o < nout; o++) {
        if (g_y[o] != g_ref[o]) return 1;
        cs = cs * 31u + (uint32_t)g_y[o];
    }
    g_checksum = (int32_t)cs;
    return 0;
}
