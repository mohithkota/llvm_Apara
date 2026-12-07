/* int8 GEMM out[m][n] = requant(sum_k A[m][k]*B[k][n] + bias[n]) with per-channel multiplier/shift, zero point, clamp to int8. */
#include <stdint.h>
#define MAXM 16
#define KK 20
#define NN 16
#define OFF (1 << 30)
int32_t g_m;
int32_t g_zp;
int8_t g_a[MAXM * KK];
int8_t g_b[KK * NN];
int32_t g_bias[NN];
int32_t g_mult[NN];
uint8_t g_shift[NN];
int8_t g_out[MAXM * NN];
int8_t g_ref[MAXM * NN];
int32_t g_checksum;
int main(void) {
    int m = g_m;
    if (m < 1 || m > MAXM) m = MAXM;
    /* KERNEL BEGIN */
    for (int i = 0; i < m; i++)
        for (int j = 0; j < NN; j++) {
            int32_t acc = g_bias[j];
            for (int k = 0; k < KK; k++)
                acc += g_a[i * KK + k] * g_b[k * NN + j];
            int sh = g_shift[j];
            int32_t t = acc * g_mult[j] + (1 << (sh - 1)) + OFF;
            t >>= sh;
            t -= OFF >> sh;
            t += g_zp;
            if (t > 127) t = 127;
            if (t < -128) t = -128;
            g_out[i * NN + j] = (int8_t)t;
        }
    /* KERNEL END */
    for (int j = 0; j < NN; j++)
        for (int i = 0; i < m; i++) {
            int32_t acc = 0;
            int k = 0;
            while (k < KK) { acc += (int32_t)g_a[i * KK + k] * (int32_t)g_b[k * NN + j]; k++; }
            acc += g_bias[j];
            int32_t d = (int32_t)1 << g_shift[j];
            int32_t t = (acc * g_mult[j] + d / 2 + OFF) / d - OFF / d + g_zp;
            g_ref[i * NN + j] = (int8_t)(t > 127 ? 127 : (t < -128 ? -128 : t));
        }
    uint32_t cs = 0;
    for (int x = 0; x < m * NN; x++) {
        if (g_out[x] != g_ref[x]) return 11;
        cs = cs * 59u + (uint32_t)(int32_t)g_out[x];
    }
    g_checksum = (int32_t)cs;
    return 0;
}
