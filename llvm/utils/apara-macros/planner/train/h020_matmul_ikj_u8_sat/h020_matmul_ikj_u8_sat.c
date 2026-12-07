/* uint8 matmul in i-k-j order with a per-row uint32 accumulator, result shifted right 4 and saturated to uint16; N = 14. */
#include <stdint.h>
#define MAXM 12
#define MAXK 32
#define NN 14
int32_t g_m;
int32_t g_k;
uint8_t g_a[MAXM * MAXK];
uint8_t g_b[MAXK * NN];
uint16_t g_out[MAXM * NN];
uint16_t g_ref[MAXM * NN];
int32_t g_checksum;
int main(void) {
    int m = g_m, k = g_k;
    if (m < 1 || m > MAXM) m = MAXM;
    if (k < 1 || k > MAXK) k = MAXK;
    /* KERNEL BEGIN */
    for (int i = 0; i < m; i++) {
        uint32_t row[NN];
        for (int j = 0; j < NN; j++) row[j] = 0;
        for (int kk = 0; kk < k; kk++) {
            uint32_t a = g_a[i * k + kk];
            for (int j = 0; j < NN; j++)
                row[j] += a * g_b[kk * NN + j];
        }
        for (int j = 0; j < NN; j++) {
            uint32_t v = row[j] >> 4;
            g_out[i * NN + j] = (uint16_t)(v > 65535u ? 65535u : v);
        }
    }
    /* KERNEL END */
    uint32_t cs = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < NN; j++) {
            uint32_t s = 0;
            for (int kk = 0; kk < k; kk++)
                s += (uint32_t)g_a[i * k + kk] * (uint32_t)g_b[kk * NN + j];
            s /= 16u;
            if (s >= 65535u) g_ref[i * NN + j] = 65535u;
            else g_ref[i * NN + j] = (uint16_t)s;
            if (g_ref[i * NN + j] != g_out[i * NN + j]) return 21;
            cs = cs * 101u + g_out[i * NN + j];
        }
    g_checksum = (int32_t)cs;
    return 0;
}
