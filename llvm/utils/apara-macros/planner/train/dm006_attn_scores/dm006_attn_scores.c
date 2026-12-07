/* Softmax-free attention scores: S = Q * K^T over int16 query/key rows (int32 dot
   products), divided by 8, then each row offset by its
   maximum. Sequence length and head dimension come from input scalars. */
#include <stdint.h>

#define MAXL 25
#define MAXD 16

int16_t g_q[MAXL * MAXD];
int16_t g_k[MAXL * MAXD];
int32_t g_len;
int32_t g_dim;

int32_t g_s[MAXL * MAXL];
int32_t g_sref[MAXL][MAXL];
int32_t g_checksum;

int main(void)
{
    int32_t L = g_len, D = g_dim;
    if (L < 1) L = 1;
    if (L > MAXL) L = MAXL;
    if (D < 1) D = 1;
    if (D > MAXD) D = MAXD;

    /* KERNEL BEGIN */
    for (int32_t i = 0; i < L; i++) {
        int32_t rowmax = INT32_MIN;
        for (int32_t j = 0; j < L; j++) {
            int32_t dot = 0;
            for (int32_t d = 0; d < D; d++)
                dot += (int32_t)g_q[i * MAXD + d] * (int32_t)g_k[j * MAXD + d];
            dot /= 8;
            g_s[i * MAXL + j] = dot;
            if (dot > rowmax) rowmax = dot;
        }
        for (int32_t j = 0; j < L; j++)
            g_s[i * MAXL + j] -= rowmax;
    }
    /* KERNEL END */

    /* reference: d-outer accumulation into the full matrix, max found afterwards */
    for (int32_t i = 0; i < L; i++)
        for (int32_t j = 0; j < L; j++)
            g_sref[i][j] = 0;
    int32_t d = 0;
    while (d < D) {
        int32_t j = L;
        while (j-- > 0) {
            int32_t kv = g_k[j * MAXD + d];
            for (int32_t i = 0; i < L; i++)
                g_sref[i][j] += kv * g_q[i * MAXD + d];
        }
        d++;
    }
    for (int32_t i = 0; i < L; i++) {
        for (int32_t j = 0; j < L; j++)
            g_sref[i][j] = g_sref[i][j] / 8;
        int32_t m = g_sref[i][0];
        for (int32_t j = 1; j < L; j++)
            if (g_sref[i][j] > m) m = g_sref[i][j];
        for (int32_t j = 0; j < L; j++)
            g_sref[i][j] = g_sref[i][j] - m;
    }

    uint32_t sum = 0;
    for (int32_t i = 0; i < L; i++)
        for (int32_t j = 0; j < L; j++) {
            if (g_s[i * MAXL + j] != g_sref[i][j]) return 8;
            sum = (sum << 5) + sum + (uint32_t)g_sref[i][j];
        }
    g_checksum = (int32_t)sum;
    return 0;
}
